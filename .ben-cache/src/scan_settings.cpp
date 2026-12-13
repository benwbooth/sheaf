#include "ben_common.hpp"

El scan_settings___combo(const SheafTheme& th, const ben::String& text_val, const ben::String& act, int64_t width_v) {
  BEN_TRACE_FN("scan_settings___combo", "src/scan_settings.ben", 7);
  BEN_TRACE_LINE(8);
  return ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), width_v, static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), th.field, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), act, [&]() { auto _v0 = ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(8LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(text_val, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("⌃⌄"), static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(22LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.fg_secondary, ben::String("")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El scan_settings__render(const SheafTheme& th, const ScannerSession& sc, bool auto_straighten, bool auto_crop, bool has_device) {
  BEN_TRACE_FN("scan_settings__render", "src/scan_settings.ben", 15);
  BEN_TRACE_LINE(16);
  auto w_ctrl = (th.settings_width - static_cast<int64_t>(28LL));
  BEN_TRACE_LINE(17);
  ben::Array<El> ch;
  BEN_TRACE_LINE(18);
  ch.push_back(ui__Label(ben::String("Scan settings"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_secondary, ben::String("")));
  BEN_TRACE_LINE(20);
  if (has_device) {
    if (((!ScannerSession__avail_sources(sc).empty()) || ScannerSession__has_usable_opt(sc, ben::String("source")))) {
      ch.push_back(ui__Label(ben::String("Source"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
      ch.push_back(scan_settings___combo(th, sc.source_val, ben::String("combo:source"), w_ctrl));
    }
    if (sc.has_duplex) {
      ch.push_back(ui__Switch(ben::String("Both sides of each sheet"), sc.duplex_val, w_ctrl, ben::String("toggle:duplex")));
    }
    if (((!ScannerSession__avail_modes(sc).empty()) || ScannerSession__has_usable_opt(sc, ben::String("mode")))) {
      ch.push_back(ui__Label(ben::String("Kind"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
      ch.push_back(scan_settings___combo(th, sc.mode_val, ben::String("combo:mode"), w_ctrl));
    }
    if ((ScannerSession__has_usable_opt(sc, ben::String("resolution")) || (!ScannerSession__avail_resolutions(sc).empty()))) {
      ch.push_back(ui__Label(ben::String("Resolution"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
      ch.push_back(scan_settings___combo(th, (ben::to_str(sc.dpi_val) + ben::String(" dpi")), ben::String("combo:resolution"), w_ctrl));
    }
    if (ScannerSession__has_glass(sc)) {
      ch.push_back(ui__Label(ben::String("Size"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
      ch.push_back(scan_settings___combo(th, sc.size_val, ben::String("combo:size"), w_ctrl));
      ch.push_back(ui__Label(ScannerSession__pixels_text(sc), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_secondary, ben::String("")));
    }
    if (((sc.preview_bounds_set || sc.area_set) || (!sc.preview_path.empty()))) {
      ch.push_back(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Select Document"), static_cast<int64_t>(148LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(13LL), static_cast<int64_t>(0LL), true, false, (sc.preview_bounds_set || (!sc.preview_path.empty())), true, th.field, true, th.fg, ben::String("action:detect")), ui__Button(ben::String("Whole Glass"), static_cast<int64_t>(122LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(13LL), static_cast<int64_t>(0LL), true, false, sc.area_set, true, th.field, true, th.fg, ben::String("action:wholearea")))));
    }
  }
  BEN_TRACE_LINE(47);
  ch.push_back(ui__Divider());
  BEN_TRACE_LINE(48);
  ch.push_back(ui__Label(ben::String("Each new page"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_secondary, ben::String("")));
  BEN_TRACE_LINE(49);
  ch.push_back(ui__Checkbox(ben::String("Straighten"), auto_straighten, static_cast<int64_t>(0LL), ben::String("toggle:straighten")));
  BEN_TRACE_LINE(50);
  ch.push_back(ui__Checkbox(ben::String("Crop to the document"), auto_crop, static_cast<int64_t>(0LL), ben::String("toggle:crop")));
  BEN_TRACE_LINE(51);
  ch.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), {}));
  BEN_TRACE_LINE(52);
  auto opts_fg = th.fg;
  BEN_TRACE_LINE(53);
  if ((!has_device)) {
    opts_fg = th.fg_muted;
  }
  BEN_TRACE_LINE(55);
  ch.push_back(ui__Button(ben::String("More Options…"), w_ctrl, static_cast<int64_t>(30LL), static_cast<int64_t>(12LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), true, false, has_device, true, th.field, true, opts_fg, ben::String("action:more")));
  BEN_TRACE_LINE(56);
  ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(57);
  return ui__Column(static_cast<int64_t>(6LL), static_cast<int64_t>(14LL), th.settings_width, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.sidebar, ch);
}

