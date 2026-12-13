#include "ben_common.hpp"

GlassRect scan_view__platen_rect(const ScannerSession& sc, bool sidebar_shown, int64_t toolbar_h, int64_t sidebar_w, int64_t settings_w, int64_t win_w, int64_t win_h, int64_t tray_h) {
  BEN_TRACE_FN("scan_view__platen_rect", "src/scan_view.ben", 14);
  BEN_TRACE_LINE(15);
  int64_t sx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(16);
  if (sidebar_shown) {
    sx = sidebar_w;
  }
  BEN_TRACE_LINE(18);
  auto center_w = ((win_w - sx) - settings_w);
  BEN_TRACE_LINE(19);
  auto body_h = (((win_h - toolbar_h) - tray_h) - static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(20);
  auto avail_w = (center_w - static_cast<int64_t>(48LL));
  BEN_TRACE_LINE(21);
  auto avail_h = (body_h - static_cast<int64_t>(48LL));
  BEN_TRACE_LINE(22);
  if (sc.busy) {
    avail_h -= static_cast<int64_t>(38LL);
  }
  BEN_TRACE_LINE(24);
  if ((avail_w < static_cast<int64_t>(120LL))) {
    avail_w = static_cast<int64_t>(120LL);
  }
  BEN_TRACE_LINE(26);
  if ((avail_h < static_cast<int64_t>(200LL))) {
    avail_h = static_cast<int64_t>(200LL);
  }
  BEN_TRACE_LINE(28);
  auto gw_mm = sc.glass_w_mm;
  BEN_TRACE_LINE(29);
  auto gh_mm = sc.glass_h_mm;
  BEN_TRACE_LINE(30);
  if (((gw_mm <= static_cast<int64_t>(0LL)) || (gh_mm <= static_cast<int64_t>(0LL)))) {
    gw_mm = static_cast<int64_t>(216LL);
    gh_mm = static_cast<int64_t>(297LL);
  }
  BEN_TRACE_LINE(33);
  auto glass_h = avail_h;
  BEN_TRACE_LINE(34);
  auto glass_w = ((avail_h * gw_mm) / gh_mm);
  BEN_TRACE_LINE(35);
  if ((glass_w > avail_w)) {
    glass_w = avail_w;
    glass_h = ((avail_w * gh_mm) / gw_mm);
  }
  BEN_TRACE_LINE(38);
  auto gx = (sx + ((center_w - glass_w) / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(39);
  auto gy = ((toolbar_h + static_cast<int64_t>(1LL)) + ((body_h - glass_h) / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(40);
  return GlassRect{ben::move(gx), ben::move(gy), ben::move(glass_w), ben::move(glass_h)};
}

El scan_view__render(const SheafTheme& th, const ScannerSession& sc, bool has_device, bool can_preview, int64_t body_h, int64_t center_w) {
  BEN_TRACE_FN("scan_view__render", "src/scan_view.ben", 42);
  BEN_TRACE_LINE(43);
  auto avail_w = (center_w - static_cast<int64_t>(48LL));
  BEN_TRACE_LINE(44);
  auto avail_h = (body_h - static_cast<int64_t>(48LL));
  BEN_TRACE_LINE(45);
  if (sc.busy) {
    avail_h -= static_cast<int64_t>(38LL);
  }
  BEN_TRACE_LINE(47);
  if ((avail_w < static_cast<int64_t>(120LL))) {
    avail_w = static_cast<int64_t>(120LL);
  }
  BEN_TRACE_LINE(49);
  if ((avail_h < static_cast<int64_t>(200LL))) {
    avail_h = static_cast<int64_t>(200LL);
  }
  BEN_TRACE_LINE(51);
  auto gw_mm = sc.glass_w_mm;
  BEN_TRACE_LINE(52);
  auto gh_mm = sc.glass_h_mm;
  BEN_TRACE_LINE(53);
  if (((gw_mm <= static_cast<int64_t>(0LL)) || (gh_mm <= static_cast<int64_t>(0LL)))) {
    gw_mm = static_cast<int64_t>(216LL);
    gh_mm = static_cast<int64_t>(297LL);
  }
  BEN_TRACE_LINE(56);
  auto glass_h = avail_h;
  BEN_TRACE_LINE(57);
  auto glass_w = ((avail_h * gw_mm) / gh_mm);
  BEN_TRACE_LINE(58);
  if ((glass_w > avail_w)) {
    glass_w = avail_w;
    glass_h = ((avail_w * gh_mm) / gw_mm);
  }
  BEN_TRACE_LINE(62);
  auto msg = ben::String("Choose a scanner on the left.");
  BEN_TRACE_LINE(63);
  if (has_device) {
    if (can_preview) {
      msg = ben::String("Put a page face down on the glass and click Overview to see it here. Then drag a box around what you want, or just click Scan.");
    } else {
      msg = ben::String("Put your pages in the document feeder and click Scan.");
    }
  }
  BEN_TRACE_LINE(69);
  auto preview_path = sc.preview_path;
  BEN_TRACE_LINE(70);
  ben::Array<El> glass_ch;
  BEN_TRACE_LINE(71);
  if ((!preview_path.empty())) {
    glass_ch.push_back(ui__Image(preview_path, glass_w, glass_h, static_cast<int64_t>(0LL), ben::String("selbox:canvas")));
  } else {
    ben::Array<El> idle_ch;
    idle_ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
    idle_ch.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(64LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Icon(ben::String("scanner|printer"), static_cast<int64_t>(64LL), static_cast<int64_t>(64LL), th.fg_secondary, ben::String("")), ui__Spacer(static_cast<int64_t>(1LL)))));
    if ((!has_device)) {
      idle_ch.push_back(ui__Label(msg, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.fg_secondary, ben::String("")));
    } else {
      idle_ch.push_back(ui__WrapLabel(msg, static_cast<int64_t>(13LL), false, th.fg_secondary));
    }
    if ((has_device && can_preview)) {
      idle_ch.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Overview"), static_cast<int64_t>(98LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.field, true, th.fg, ben::String("action:overview")), ui__Spacer(static_cast<int64_t>(1LL)))));
    }
    idle_ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
    glass_ch.push_back(ui__Column(static_cast<int64_t>(12LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, idle_ch));
  }
  BEN_TRACE_LINE(95);
  ben::Array<El> col_ch;
  BEN_TRACE_LINE(96);
  col_ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(97);
  col_ch.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), glass_h, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), glass_w, glass_h, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.glass_bg, th.separator, ben::String(""), glass_ch), ui__Spacer(static_cast<int64_t>(1LL)))));
  BEN_TRACE_LINE(102);
  if (sc.busy) {
    col_ch.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Label(ben::RsValue::field_or_status(sc), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(180LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Progress(sc.progress, static_cast<int64_t>(6LL)), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Button(ben::String("Stop"), static_cast<int64_t>(72LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.field, true, th.fg, ben::String("action:stop")), ui__Spacer(static_cast<int64_t>(1LL)))));
  }
  BEN_TRACE_LINE(114);
  col_ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(116);
  if ((preview_path.empty() && sc.area_set)) {
    auto _unused = selection_box__render(th, glass_w, glass_h, sc.area_x0, sc.area_y0, sc.area_x1, sc.area_y1);
  }
  BEN_TRACE_LINE(118);
  return ui__Column(static_cast<int64_t>(8LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.center_bg, col_ch);
}

