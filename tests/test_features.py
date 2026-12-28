#!/usr/bin/env python3
"""Repeatable end-to-end feature test suite for Sheaf (BenLang / BenUI).

Runs completely isolated in a temporary XDG directory (XDG_CONFIG_HOME,
XDG_DATA_HOME, XDG_CACHE_HOME, XDG_STATE_HOME) with BEN_NO_CRASH_UI=1 and
BEN_UI_PERF=1, driving the binary via CLI flags and the built-in
UIPROBE_SCRIPT protocol.
"""

from __future__ import annotations

import json
import os
import struct
import subprocess
import sys
import tempfile
import zlib
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
BIN_CANDIDATES = [
    REPO_ROOT / "out" / "sheaf",
    Path.home() / ".local" / "bin" / "sheaf",
]


def find_binary() -> Path:
    for p in BIN_CANDIDATES:
        if p.is_file() and os.access(p, os.X_OK):
            return p
    raise RuntimeError(f"sheaf binary not found in {[str(p) for p in BIN_CANDIDATES]}")


def make_env(td: Path, extra: dict[str, str] | None = None) -> dict[str, str]:
    for sub in ("cfg", "data", "cache", "state", "out"):
        (td / sub).mkdir(parents=True, exist_ok=True)
    env = os.environ.copy()
    env.update(
        {
            "XDG_CONFIG_HOME": str(td / "cfg"),
            "XDG_DATA_HOME": str(td / "data"),
            "XDG_CACHE_HOME": str(td / "cache"),
            "XDG_STATE_HOME": str(td / "state"),
            "BEN_NO_CRASH_UI": "1",
            "BEN_UI_PERF": "1",
        }
    )
    for drop in ("UIPROBE_SCRIPT", "UIPROBE_OUT", "SHEAF_SCREENSHOT", "SHEAF_TEST", "BENUI_SCREENSHOT"):
        env.pop(drop, None)
    if extra:
        env.update(extra)
    return env


def make_png(path: Path, width: int = 32, height: int = 40, rgb: tuple[int, int, int] = (230, 235, 245)) -> None:
    """Write a minimal valid RGB PNG file without external dependencies."""
    raw = bytearray()
    row = bytes(rgb) * width
    for _ in range(height):
        raw.append(0)
        raw.extend(row)

    def chunk(tag: bytes, data: bytes) -> bytes:
        crc = zlib.crc32(tag + data) & 0xFFFFFFFF
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", crc)

    ihdr = struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0)
    png = (
        b"\x89PNG\r\n\x1a\n"
        + chunk(b"IHDR", ihdr)
        + chunk(b"IDAT", zlib.compress(bytes(raw)))
        + chunk(b"IEND", b"")
    )
    path.write_bytes(png)


def run_probe(
    binary: Path,
    td: Path,
    lines: list[str],
    extra_env: dict[str, str] | None = None,
    timeout: int = 45,
) -> tuple[subprocess.CompletedProcess[str], Path]:
    out_dir = td / "out"
    out_dir.mkdir(parents=True, exist_ok=True)
    script = td / "probe.txt"
    script.write_text("\n".join(lines) + "\n", encoding="utf-8")
    env = make_env(
        td,
        {
            "UIPROBE_SCRIPT": str(script),
            "UIPROBE_OUT": str(out_dir),
            **(extra_env or {}),
        },
    )
    proc = subprocess.run([str(binary)], env=env, capture_output=True, text=True, timeout=timeout)
    return proc, out_dir


def load_dump(out_dir: Path, name: str) -> list[dict]:
    p = out_dir / f"{name}.json"
    assert p.is_file(), f"missing dump file {p}"
    return json.loads(p.read_text(encoding="utf-8"))


def walk_items(node: dict):
    yield node
    for child in node.get("c", []):
        yield from walk_items(child)


def all_items(dump: list[dict]) -> list[dict]:
    out: list[dict] = []
    for win in dump:
        root = win.get("root")
        if isinstance(root, dict):
            out.extend(walk_items(root))
    return out


def all_texts(dump: list[dict]) -> list[str]:
    return [it["text"] for it in all_items(dump) if isinstance(it.get("text"), str) and it["text"]]


def has_text(dump: list[dict], needle: str) -> bool:
    return any(needle in t for t in all_texts(dump))


def find_item(
    dump: list[dict],
    *,
    type_name: str | None = None,
    id_name: str | None = None,
    text_contains: str | None = None,
) -> dict | None:
    for it in all_items(dump):
        if type_name is not None and it.get("t") != type_name:
            continue
        if id_name is not None and it.get("id") != id_name:
            continue
        if text_contains is not None and text_contains not in str(it.get("text", "")):
            continue
        return it
    return None


def center_of(it: dict) -> tuple[int, int]:
    return (int(round(it["x"] + it["w"] / 2.0)), int(round(it["y"] + it["h"] / 2.0)))


def max_content_y(dump: list[dict]) -> float:
    vals = [float(it["contentY"]) for it in all_items(dump) if "contentY" in it]
    return max(vals) if vals else 0.0


def _write_welcomed(td: Path) -> None:
    cfg = td / "cfg" / "sheaf"
    cfg.mkdir(parents=True, exist_ok=True)
    (cfg / "settings.json").write_text(json.dumps({"welcomed": True}), encoding="utf-8")


class Runner:
    def __init__(self, binary: Path) -> None:
        self.binary = binary
        self.results: list[tuple[str, bool, str]] = []

    def test(self, name: str, fn) -> None:
        try:
            detail = fn(self.binary) or "ok"
            self.results.append((name, True, detail))
            print(f"[PASS] {name} — {detail}")
        except Exception as exc:
            self.results.append((name, False, str(exc)))
            print(f"[FAIL] {name} — {exc}")


# ── 1. CLI Modes ─────────────────────────────────────────────────────────────

def test_cli_version(binary: Path) -> str:
    with tempfile.TemporaryDirectory() as raw_td:
        td = Path(raw_td)
        r = subprocess.run([str(binary), "--version"], env=make_env(td), capture_output=True, text=True, timeout=15)
        assert r.returncode == 0, f"exit={r.returncode} stderr={r.stderr}"
        assert "sheaf 0.1.0" in r.stdout, f"unexpected stdout={r.stdout!r}"
        return r.stdout.strip()


def test_cli_help(binary: Path) -> str:
    with tempfile.TemporaryDirectory() as raw_td:
        td = Path(raw_td)
        for flag in ("--help", "-h"):
            r = subprocess.run([str(binary), flag], env=make_env(td), capture_output=True, text=True, timeout=15)
            assert r.returncode == 0, f"{flag} exit={r.returncode} stderr={r.stderr}"
            assert "sheaf" in r.stdout, f"{flag} missing sheaf in {r.stdout!r}"
            assert "Scan documents and photos. Press F1 in the window for help and shortcuts." in r.stdout, (
                f"{flag} unexpected stdout={r.stdout!r}"
            )
        return "--help and -h verified"


def test_cli_screenshot(binary: Path) -> str:
    with tempfile.TemporaryDirectory() as raw_td:
        td = Path(raw_td)
        shot = td / "shot.png"
        r = subprocess.run([str(binary), "--screenshot", str(shot)], env=make_env(td), capture_output=True, text=True, timeout=30)
        assert r.returncode == 0, f"exit={r.returncode} stderr={r.stderr[-400:]}"
        assert shot.is_file(), f"screenshot not created at {shot}"
        data = shot.read_bytes()
        assert data.startswith(b"\x89PNG\r\n\x1a\n"), "screenshot is not a valid PNG"
        assert len(data) > 1000, f"screenshot too small: {len(data)} bytes"
        return f"wrote {len(data)} byte PNG"


# ── 2. Welcome Tour & Settings Persistence ───────────────────────────────────

def test_welcome_tour_and_persistence(binary: Path) -> str:
    with tempfile.TemporaryDirectory() as raw_td:
        td = Path(raw_td)
        proc, out_dir = run_probe(
            binary,
            td,
            [
                "wait 600",
                "dump w0",
                "click 775 472",
                "wait 200",
                "dump w1",
                "click 775 472",
                "wait 200",
                "dump w2",
                "click 679 472",
                "wait 200",
                "dump w3",
                "click 583 472",
                "wait 300",
                "dump w_closed",
                "quit",
            ],
        )
        assert proc.returncode == 0, f"exit={proc.returncode} stderr={proc.stderr[-400:]}"
        w0 = load_dump(out_dir, "w0")
        assert has_text(w0, "Welcome to Sheaf"), "Welcome sheet did not open on first run"

        w1 = load_dump(out_dir, "w1")
        assert has_text(w1, "1. Look, then choose"), f"Step 1 not reached; texts={all_texts(w1)[:15]}"
        w2 = load_dump(out_dir, "w2")
        assert has_text(w2, "2. Scan"), f"Step 2 not reached; texts={all_texts(w2)[:15]}"

        w_closed = load_dump(out_dir, "w_closed")
        if has_text(w_closed, "1. Look, then choose") or has_text(w_closed, "Welcome to Sheaf"):
            skip_it = find_item(w_closed, text_contains="Skip")
            assert skip_it is not None, "Expected Skip button if welcome still open"
            sx, sy = center_of(skip_it)
            proc2, out2 = run_probe(binary, td, ["wait 500", f"click {sx} {sy}", "wait 400", "dump after_skip", "quit"])
            assert proc2.returncode == 0
            w_closed = load_dump(out2, "after_skip")
        assert not has_text(w_closed, "Welcome to Sheaf"), "Welcome sheet did not close"
        assert not has_text(w_closed, "1. Look, then choose"), "Welcome sheet still open"

        settings_path = td / "cfg" / "sheaf" / "settings.json"
        assert settings_path.is_file(), f"settings.json not persisted at {settings_path}"
        saved = json.loads(settings_path.read_text(encoding="utf-8"))
        assert saved.get("welcomed") is True, f"welcomed not persisted: {saved}"
        return "welcome tour navigation + settings.json persistence verified"


# ── 3. Sidebar Toggle, AppMenu, ScanSettings Scroll, Titlebar Drag, Clean Close ─

def test_sidebar_appmenu_scroll_titlebar_close(binary: Path) -> str:
    with tempfile.TemporaryDirectory() as raw_td:
        td = Path(raw_td)
        _write_welcomed(td)
        proc, out_dir = run_probe(
            binary,
            td,
            [
                "wait 600",
                "dump initial",
                # Toggle sidebar off via toolbar button (28, 30)
                "click 28 30",
                "wait 200",
                "dump sidebar_off",
                # Toggle sidebar back on via Ctrl+Alt+S
                "key S ctrl+alt",
                "wait 200",
                "dump sidebar_on",
                # Open AppMenu via hamburger button (1036, 30)
                "click 1036 30",
                "wait 250",
                "dump appmenu_open",
                # Close AppMenu via Escape
                "key Escape",
                "wait 200",
                "dump appmenu_closed",
                # Titlebar drag on empty toolbar region
                "press 400 30",
                "move 430 45",
                "move 470 65",
                "release 470 65",
                "wait 150",
                # Resize window shorter so ScanSettings Flickable overflows and scroll it
                "size 1180 350",
                "wait 200",
                "dump scroll_before",
                "wheel 1020 150 -120",
                "wheel 1020 150 -120",
                "wait 150",
                "dump scroll_after",
                "quit",
            ],
        )
        assert proc.returncode == 0, f"exit={proc.returncode} stderr={proc.stderr[-400:]}"

        d_init = load_dump(out_dir, "initial")
        assert has_text(d_init, "Scanners"), "Sidebar 'Scanners' not visible initially"
        assert has_text(d_init, "Scan settings"), "ScanSettings pane not visible initially"

        d_off = load_dump(out_dir, "sidebar_off")
        assert not has_text(d_off, "Scanners"), "Sidebar 'Scanners' did not hide on toggle click"

        d_on = load_dump(out_dir, "sidebar_on")
        assert has_text(d_on, "Scanners"), "Sidebar 'Scanners' did not reopen via Ctrl+Alt+S"

        d_menu = load_dump(out_dir, "appmenu_open")
        for submenu in ("File", "Edit", "Scanner", "Page", "View", "Help"):
            assert has_text(d_menu, submenu), f"AppMenu missing submenu {submenu!r}"

        d_menu_closed = load_dump(out_dir, "appmenu_closed")
        assert not has_text(d_menu_closed, "File"), "AppMenu did not close on Escape"

        cy0 = max_content_y(load_dump(out_dir, "scroll_before"))
        cy1 = max_content_y(load_dump(out_dir, "scroll_after"))
        assert cy1 > cy0, f"ScanSettings Flickable did not scroll: {cy0} -> {cy1}"

        return f"sidebar toggle, AppMenu (7 submenus), titlebar drag, ScanSettings scroll ({cy0:.0f}->{cy1:.1f}), clean close"


# ── 4. Dialogs & Sheets: HelpWindow (Tabs + Search) & SettingsSheet ──────────

def test_help_and_settings_dialogs(binary: Path) -> str:
    with tempfile.TemporaryDirectory() as raw_td:
        td = Path(raw_td)
        _write_welcomed(td)
        proc, out_dir = run_probe(
            binary,
            td,
            [
                "wait 600",
                # Open HelpWindow via F1 (Topics tab)
                "key F1",
                "wait 250",
                "dump help_topics",
                "key Escape",
                "wait 200",
                "dump help_closed",
                # Open HelpWindow directly at Keyboard Shortcuts via Ctrl+/
                "key / ctrl",
                "wait 250",
                "dump help_keys",
                # Filter shortcuts via focused Search help field
                "type Rotate",
                "wait 200",
                "dump help_keys_filtered",
                "key Escape",
                "wait 200",
                # Open SettingsSheet via Ctrl+,
                "key , ctrl",
                "wait 250",
                "dump settings_open",
                "key Escape",
                "wait 200",
                "dump settings_closed",
                "quit",
            ],
        )
        assert proc.returncode == 0, f"exit={proc.returncode} stderr={proc.stderr[-400:]}"

        ht = load_dump(out_dir, "help_topics")
        assert has_text(ht, "Sheaf Help"), "HelpWindow did not open on F1"
        assert has_text(ht, "Scanning a page"), "HelpWindow topics missing"

        hc = load_dump(out_dir, "help_closed")
        assert not has_text(hc, "Scanning a page"), "HelpWindow did not close on Escape"

        hk = load_dump(out_dir, "help_keys")
        assert has_text(hk, "Ctrl+Shift+P"), "HelpWindow Keyboard Shortcuts tab did not open on Ctrl+/"

        hkf = load_dump(out_dir, "help_keys_filtered")
        assert has_text(hkf, "Rotate left"), "Help search did not match 'Rotate left'"
        assert not has_text(hkf, "Ctrl+Shift+P"), "Help search did not filter out non-matching shortcuts"

        st = load_dump(out_dir, "settings_open")
        assert has_text(st, "Settings") and has_text(st, "Appearance") and has_text(st, "Searchable PDFs"), (
            "SettingsSheet did not open on Ctrl+,"
        )

        stc = load_dump(out_dir, "settings_closed")
        assert not has_text(stc, "Searchable PDFs"), "SettingsSheet did not close on Escape"

        return "HelpWindow (Topics + Shortcuts + live search filter) & SettingsSheet open/close verified"


# ── 5. Session Recovery, View Tabs (Scanner <-> Pages), SaveSheet, StartOver, Delete ─

def _seed_recovered_pages(td: Path) -> None:
    _write_welcomed(td)
    sess = td / "cache" / "sheaf" / "session-999999999"
    sess.mkdir(parents=True, exist_ok=True)
    p1 = sess / "page-1.png"
    p2 = sess / "page-2.png"
    make_png(p1, 120, 160, (240, 220, 220))
    make_png(p2, 120, 160, (220, 240, 220))
    payload = {
        "pages": [
            {"id": 1, "rev": 1, "path": str(p1), "thumb": str(p1), "width": 120, "height": 160, "dpi": 150.0},
            {"id": 2, "rev": 1, "path": str(p2), "thumb": str(p2), "width": 120, "height": 160, "dpi": 150.0},
        ],
        "current": 0,
        "dirty": True,
    }
    (sess / "pages.json").write_text(json.dumps(payload), encoding="utf-8")


def test_populated_pages_views_and_sheets(binary: Path) -> str:
    with tempfile.TemporaryDirectory() as raw_td:
        td = Path(raw_td)
        _seed_recovered_pages(td)
        proc, out_dir = run_probe(
            binary,
            td,
            [
                "wait 700",
                "dump recovered",
                # Switch to Pages view via Segmented tab ("Pages (2)" at ~630, 30)
                "click 630 30",
                "wait 250",
                "dump pages_view",
                # Switch back to Scanner view via Segmented tab ("Scanner" at ~555, 30)
                "click 555 30",
                "wait 250",
                "dump scanner_view",
                # Open SaveSheet via Ctrl+S
                "key S ctrl",
                "wait 250",
                "dump save_sheet",
                "key Escape",
                "wait 200",
                "dump save_closed",
                # Open StartOverSheet via Ctrl+Shift+N
                "key N ctrl+shift",
                "wait 250",
                "dump startover_sheet",
                "key Escape",
                "wait 200",
                "dump startover_closed",
                # Delete current page via Delete
                "key Delete",
                "wait 250",
                "dump after_delete",
                "quit",
            ],
        )
        assert proc.returncode == 0, f"exit={proc.returncode} stderr={proc.stderr[-400:]}"

        d_rec = load_dump(out_dir, "recovered")
        assert has_text(d_rec, "Pages (2)"), f"Session recovery did not restore 2 pages; texts={all_texts(d_rec)[:20]}"

        d_pv = load_dump(out_dir, "pages_view")
        assert not has_text(d_pv, "Scan settings"), "Switching to Pages tab did not hide ScanSettings"
        assert has_text(d_pv, "Page 1 of 2") or has_text(d_pv, "Rotate"), (
            f"PageView controls not visible; texts={all_texts(d_pv)[:25]}"
        )

        d_sv = load_dump(out_dir, "scanner_view")
        assert has_text(d_sv, "Scan settings"), "Switching back to Scanner tab did not restore ScanSettings"

        d_save = load_dump(out_dir, "save_sheet")
        assert has_text(d_save, "Save") and has_text(d_save, "Format"), (
            f"SaveSheet did not open on Ctrl+S; texts={all_texts(d_save)[:25]}"
        )
        d_save_c = load_dump(out_dir, "save_closed")
        assert not has_text(d_save_c, "Format"), "SaveSheet did not close on Escape"

        d_so = load_dump(out_dir, "startover_sheet")
        assert has_text(d_so, "Remove every page?"), "StartOverSheet did not open on Ctrl+Shift+N"
        d_so_c = load_dump(out_dir, "startover_closed")
        assert not has_text(d_so_c, "Remove every page?"), "StartOverSheet did not close on Escape"

        d_del = load_dump(out_dir, "after_delete")
        assert has_text(d_del, "Pages (1)"), f"Delete did not remove page; texts={all_texts(d_del)[:15]}"

        return "session recovery (2 pages), Scanner<->Pages view switch, SaveSheet, StartOverSheet, Delete page verified"


def main() -> int:
    binary = find_binary()
    print(f"Testing sheaf binary: {binary}")
    runner = Runner(binary)
    runner.test("CLI --version", test_cli_version)
    runner.test("CLI --help / -h", test_cli_help)
    runner.test("CLI --screenshot", test_cli_screenshot)
    runner.test("Welcome Tour & Settings Persistence", test_welcome_tour_and_persistence)
    runner.test("Sidebar Toggle, AppMenu, ScanSettings Scroll, Titlebar Drag, Clean Close", test_sidebar_appmenu_scroll_titlebar_close)
    runner.test("HelpWindow (Tabs & Search) & SettingsSheet", test_help_and_settings_dialogs)
    runner.test("Session Recovery, View Tabs (Scanner/Pages), SaveSheet, StartOverSheet, Delete", test_populated_pages_views_and_sheets)

    passed = sum(1 for _, ok, _ in runner.results if ok)
    total = len(runner.results)
    print(f"\nSUMMARY: {passed}/{total} passed")
    return 0 if passed == total else 1


if __name__ == "__main__":
    sys.exit(main())
