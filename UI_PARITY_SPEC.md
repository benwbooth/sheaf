# Sheaf UI & Behavioral Parity Spec (`sheaf` Qt/QML → `sheaf-ben` BenUI)

Reference source: `/home/ben/src/sheaf/qml/*.qml`, `/home/ben/src/sheaf/src/{main,bridge,controller,scanner,desktop}.rs`
Reference screenshot: `sheaf_ref_qt.png` (compared via `scripts/compare_ui.py`)

---

## 1. Exact Visual Design Tokens (`Theme.qml`)

Scale factor: `pt = 1.125` (1 pt = 1.125 logical px).

| Token | Dark Mode (`#1e1e20`) | Light Mode (`#ffffff`) |
|---|---|---|
| `accent` | `#0a84ff` `(10, 132, 255)` | `#007aff` `(0, 122, 255)` |
| `accentText` | `#ffffff` | `#ffffff` |
| `window` / `toolbar` | `#1e1e20` `(30, 30, 32)` | `#ffffff` `(255, 255, 255)` |
| `sidebar` | `rgba(51, 52, 56, 0.97)` `(51, 52, 56)` | `(244, 244, 246)` |
| `center_bg` (`ScanView`) | `#161618` `(22, 22, 24)` | `#ececee` `(236, 236, 240)` |
| `glass_box` (`ScanView`) | `#2a2a2d` `(42, 42, 45)` | `#ffffff` `(255, 255, 255)` |
| `glassMenu` | `(43, 45, 48)` | `(249, 249, 250)` |
| `separator` | `rgba(255, 255, 255, 0.10)` `(54, 54, 58)` | `rgba(0, 0, 0, 0.09)` |
| `fg` | `#f5f5f7` `(245, 245, 247)` | `#1d1d1f` `(29, 29, 31)` |
| `fgSecondary` | `rgba(255, 255, 255, 0.55)` `(156, 156, 162)` | `rgba(0, 0, 0, 0.50)` |
| `fgMuted` / `fgDisabled` | `rgba(255, 255, 255, 0.32)` `(108, 108, 114)` | `rgba(0, 0, 0, 0.28)` |
| `field` | `rgba(255, 255, 255, 0.08)` `(48, 48, 52)` | `rgba(0, 0, 0, 0.05)` |
| `danger` / `good` | `#ff453a` / `#30d158` | `#ff453a` / `#30d158` |

### Exact Layout Metrics
- Default window: `1180 × 820`, min `760 × 560`
- `toolbarHeight`: `59px` (`52 * 1.125`)
- `controlHeight`: `32px` (`28 * 1.125`)
- `sidebarWidth` (`DeviceList`): `248px` (`220 * 1.125`)
- `deviceRowHeight`: `45px` (`40 * 1.125`), `radius: 7px`, 24px icon + 2-line title/caption
- `settingsWidth` (`ScanSettings`): `304px` (`270 * 1.125`)
- `trayHeight` (`PageTray`): `169px` (`150 * 1.125`)
- `radius`: `7px`, `glassRadius`: `14px`, `segmentedRadius`: `16px`
- Font sizes: `large=22`, `title=16`, `body=14`, `small=12`, `caption=11`

---

## 2. 1-to-1 Component & Layout Parity

| Original QML | BenUI File | Exact Visual & Layout Spec |
|---|---|---|
| `Main.qml` Toolbar | `ui/main_window.ben` | 59px bar, 1px bottom separator. Left: sidebar toggle icon btn (checked state), bold device title + caption status. Center: pill `Segmented` (`Scanner` \| `Pages (N)`). Right: flat `Overview`, primary blue `Scan`, `Save…`, `☰` `AppMenu` popup button, `?` Help button. |
| `DeviceList.qml` | `ui/device_list.ben` | 248px sidebar (`#333438`), 1px right separator. Header `"Scanners"` + flat `↻` button. Rows: 45px tall, 7px radius, transparent/hover/accent bg, 24px scanner/network icon + 2 lines (label + `"USB · kind"` / `"Network · kind"`). Empty state with bold heading + wrapped troubleshooting text. |
| `ScanView.qml` | `ui/scan_view.ben` | `#161618` canvas. Dynamically sized glass rect (`availH = bodyH - 48`, aspect `8.5/11.7`, `#2a2a2d`, 1px border). When no overview: centered 64px scanner icon + wrapped instructions + `Overview` button. When overview/live scan exists: renders actual RGB preview/scan image (`ui.Image`) + `SelectionBox` crop overlay + bottom progress bar & `Stop` button while busy. |
| `ScanSettings.qml` | `ui/scan_settings.ben` | 304px right pane (`#333438`), 1px left separator. `"Scan settings"` header, `Source` combo, `Both sides of each sheet` switch (when duplex), `Kind` combo (`Colour`/`Gray`/`Text`), `Resolution` combo (`75`–`600 dpi`), `Size` combo (`Whole glass`, `My selection`, `A4`, `US Letter`, `US Legal`, `A5`, `Photo 4×6 in`, `Photo 5×7 in`, `Business card`) + pixel/mm readout, separator, `"Each new page"`, `Straighten` checkbox, `Crop to the document` checkbox, full-width `More Options…` button. |
| `PageTray.qml` | `ui/page_tray.ben` | 169px bottom bar (`#1e1e20`), 1px top separator. Empty centered hint or horizontal row of scanned page thumbnail cards (white paper frame, accent selection border, page index below, rotate/delete actions). |
| `PageView.qml` | `ui/page_view.ben` | Top action bar (`Rotate Left`, `Rotate Right`, `Straighten`, `Crop`, `Delete`, `Move Earlier`, `Move Later`, `Back to Scanner`), full-size rendered page image (`ui.Image`), page metadata caption. |
| `AppMenu.qml` | `ui/main_window.ben` | Popup menu below `☰` with all 7 sections (`Sheaf`, `File`, `Edit`, `Scanner`, `Page`, `View`, `Help`) and all 28 actions with enabled/disabled states. |
| Sheets (`SaveSheet`, `OptionsSheet`, `SettingsSheet`, `HelpWindow`, `Welcome`, `AboutSheet`, `CloseSheet`, `StartOverSheet`) | `ui/*_sheet.ben`, `ui/help.ben`, `ui/welcome.ben` | Centered modal glass cards (`radius: 14`) over dimmed backdrop, Esc or `Cancel`/`Done`/`✕` closes. |

---

## 3. Complete Behavioral Action Matrix (28 Actions + Shortcuts)

Every action below MUST be wired in `bridge.ben` / `controller.ben` and tested in `--audit-ui`:
1. `toggle:sidebar` — show/hide `DeviceList`
2. `tab:scanner` / `tab:pages` — switch between Scanner glass and Page inspector
3. `device:<idx>` — open SANE device, load real options (`Source`, `Kind`, `Resolution`, `br-x`/`br-y`), persist `last_device`
4. `refresh:scanners` — re-query `libsane.so.1` devices in background
5. `action:overview` — run low-res (75 dpi) SANE preview into `/tmp/sheaf_preview.ppm` and display on glass
6. `action:scan` — run SANE scan at chosen Source/Kind/Resolution/Area (with optional auto-straighten & auto-crop), append to `PageStore`, push Undo entry, switch/highlight in `PageTray`
7. `action:stop` — cancel active SANE scan
8. `combo:source` / `set:source:<val>` — select SANE source (Flatbed / ADF / Duplex)
9. `combo:mode` / `set:mode:<val>` — select SANE color mode (Colour / Gray / Text)
10. `combo:resolution` / `set:resolution:<val>` — select SANE DPI (75/150/300/600)
11. `combo:size` / `set:size:<preset>` — select glass crop preset (`Whole glass`, `A4`, `US Letter`, etc.) + update pixel/mm readout
12. `toggle:straighten` / `toggle:crop` — toggle & persist `auto_straighten` / `auto_crop`
13. `action:detect` / `action:wholearea` — auto-detect document bounds on preview / reset to whole glass
14. `page:select:<idx>` / `page:open:<idx>` — select page in tray / open in `PageView`
15. `page:rotleft` / `page:rotright` / `page:straighten` / `page:autocrop` — run `core/imgproc.ben` transform on selected page + push Undo
16. `page:delete` / `page:moveup` / `page:movedown` / `action:selectall` / `action:undo` — full page list & undo stack operations
17. `action:save` / `save:confirm` — open `SaveSheet`, export real PDF/PPM/PNG, show Toast
18. `action:startover` / `startover:confirm` — clear all pages (undoable)
19. `menu:toggle_app` — open/close `AppMenu` popup
20. `action:more` / `action:settings` / `action:help` / `action:about` / `action:welcome` / `sheet:close` — open/close all sheets
21. Keyboard shortcuts: `Esc` (close sheet/menu or cancel scan or return to scanner), `Delete`/`Backspace` (delete page), `Left`/`Right` (prev/next page), `Return` (open page).

---

## 4. Missing BenUI / BenLang Primitives to Implement First

1. **BenUI `ui.Image` widget (`ben_ui.hpp` + `ben_ui_wayland.hpp` + `stdlib/ui.ben`):**
   - Load & cache PPM/PGM images from disk (`ui_draw_image canvas path x y w h`) with aspect-fit/stretch scaling so `ScanView`, `PageView`, and `PageTray` render real scanned pages and previews!
2. **BenUI Vector Icons (`ben_ui.hpp` + `stdlib/ui.ben`):**
   - Clean crisp vector-drawn icons for `"sidebar"`, `"refresh"`, `"scanner"`, `"network_scanner"`, `"overview"`, `"menu"`, `"help"`, `"rotate_left"`, `"rotate_right"`, `"delete"` (zero missing-glyph tofu boxes!).
3. **BenUI Exact Pill `Segmented` & 2-Line `ListRow` support (`stdlib/ui.ben`):**
   - `ui.Card` / `ui.Row` / `ui.Column` support `height=` and `width=` cleanly, `ui.Button` supports `radius=16` (pill) vs `radius=7` (macOS/Tahoe control), and `ui.DeviceRow` / `ui.ListRow` renders icon + 2-line title/subtitle with hover & accent selection!
4. **Real `libsane.so.1` Options, Preview & Scan FFI (`sheaf-ben/src/sane_ffi.hpp`):**
   - Add `sane_open_options_tsv(dev)` (reads real Source/Mode/Resolution/br-x/br-y from `libsane.so.1` via `dlopen`), `sane_scan_to_ppm(dev, mode, dpi, x0, y0, x1, y1, out_path)`, and `sane_cancel_active()`.
