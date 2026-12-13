#include "ben_common.hpp"

PageRect page_view__image_rect(const PageInfo& p, bool sidebar_shown, int64_t toolbar_h, int64_t sidebar_w, int64_t win_w, int64_t win_h, int64_t tray_h) {
  BEN_TRACE_FN("page_view__image_rect", "src/page_view.ben", 13);
  BEN_TRACE_LINE(14);
  int64_t sx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(15);
  if (sidebar_shown) {
    sx = sidebar_w;
  }
  BEN_TRACE_LINE(17);
  auto center_w = (win_w - sx);
  BEN_TRACE_LINE(18);
  auto body_h = (((win_h - toolbar_h) - tray_h) - static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(19);
  auto max_w = (center_w - static_cast<int64_t>(40LL));
  BEN_TRACE_LINE(20);
  auto max_h = (body_h - static_cast<int64_t>(94LL));
  BEN_TRACE_LINE(21);
  if ((max_w < static_cast<int64_t>(120LL))) {
    max_w = static_cast<int64_t>(120LL);
  }
  BEN_TRACE_LINE(23);
  if ((max_h < static_cast<int64_t>(160LL))) {
    max_h = static_cast<int64_t>(160LL);
  }
  BEN_TRACE_LINE(25);
  auto img_h = max_h;
  BEN_TRACE_LINE(26);
  auto img_w = ((max_h * static_cast<int64_t>(77LL)) / static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(27);
  if (((p.height > static_cast<int64_t>(0LL)) && (p.width > static_cast<int64_t>(0LL)))) {
    img_w = ((max_h * p.width) / p.height);
    if ((img_w > max_w)) {
      img_w = max_w;
      img_h = ((max_w * p.height) / p.width);
    }
  }
  BEN_TRACE_LINE(32);
  auto ix = (sx + ((center_w - img_w) / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(33);
  auto iy = (((toolbar_h + static_cast<int64_t>(1LL)) + static_cast<int64_t>(52LL)) + ((max_h - img_h) / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(34);
  return PageRect{ben::move(ix), ben::move(iy), ben::move(img_w), ben::move(img_h)};
}

El page_view___flat_icon_btn(const SheafTheme& th, const ben::String& icon_name, const ben::String& act, bool en) {
  BEN_TRACE_FN("page_view___flat_icon_btn", "src/page_view.ben", 36);
  BEN_TRACE_LINE(37);
  auto fg_c = th.fg;
  BEN_TRACE_LINE(38);
  if ((!en)) {
    fg_c = th.fg_muted;
  }
  BEN_TRACE_LINE(40);
  auto use_act = act;
  BEN_TRACE_LINE(41);
  if ((!en)) {
    use_act = ben::String("");
  }
  BEN_TRACE_LINE(43);
  return ui__Card(static_cast<int64_t>(5LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), use_act, [&]() { auto _v0 = ui__Icon(icon_name, static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), fg_c, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El page_view___flat_btn(const SheafTheme& th, const ben::String& txt, const ben::String& act, bool en, bool checked, int64_t w) {
  BEN_TRACE_FN("page_view___flat_btn", "src/page_view.ben", 47);
  BEN_TRACE_LINE(48);
  auto bg_c = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(49);
  auto fg_c = th.fg;
  BEN_TRACE_LINE(50);
  if (checked) {
    bg_c = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(36LL));
  }
  BEN_TRACE_LINE(52);
  if ((!en)) {
    fg_c = th.fg_muted;
  }
  BEN_TRACE_LINE(54);
  return ui__Button(txt, w, static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), true, false, en, true, bg_c, true, fg_c, act);
}

El page_view__render(const SheafTheme& th, const ben::Array<PageInfo>& page_list, int64_t current_idx, bool cropping, double crop_x0, double crop_y0, double crop_x1, double crop_y1, int64_t body_h, int64_t center_w) {
  BEN_TRACE_FN("page_view__render", "src/page_view.ben", 56);
  BEN_TRACE_LINE(57);
  auto info = ben::String("");
  BEN_TRACE_LINE(58);
  auto img_path = ben::String("");
  BEN_TRACE_LINE(59);
  int64_t img_w = static_cast<int64_t>(400LL);
  BEN_TRACE_LINE(60);
  int64_t img_h = static_cast<int64_t>(520LL);
  BEN_TRACE_LINE(61);
  auto has_page = ((current_idx >= static_cast<int64_t>(0LL)) && (current_idx < __ben_field_or_len(page_list)));
  BEN_TRACE_LINE(62);
  if (has_page) {
    auto p = page_list[current_idx];
    img_path = pages__page_display_path(p);
    if (img_path.empty()) {
      img_path = p.path;
    }
    info = (ben::to_str(p.width) + ben::String(" × ") + ben::to_str(p.height) + ben::String(" pixels · ") + ben::to_str(p.dpi) + ben::String(" dpi"));
    auto max_w = (center_w - static_cast<int64_t>(40LL));
    auto max_h = (body_h - static_cast<int64_t>(94LL));
    if ((max_w < static_cast<int64_t>(120LL))) {
      max_w = static_cast<int64_t>(120LL);
    }
    if ((max_h < static_cast<int64_t>(160LL))) {
      max_h = static_cast<int64_t>(160LL);
    }
    img_h = max_h;
    img_w = ((max_h * static_cast<int64_t>(77LL)) / static_cast<int64_t>(100LL));
    if (((p.height > static_cast<int64_t>(0LL)) && (p.width > static_cast<int64_t>(0LL)))) {
      img_w = ((max_h * p.width) / p.height);
      if ((img_w > max_w)) {
        img_w = max_w;
        img_h = ((max_w * p.height) / p.width);
      }
    }
  }
  BEN_TRACE_LINE(82);
  auto page_lbl = ben::String("");
  BEN_TRACE_LINE(83);
  if (has_page) {
    page_lbl = (ben::String("Page ") + ben::to_str((current_idx + static_cast<int64_t>(1LL))) + ben::String(" of ") + ben::to_str(__ben_field_or_len(page_list)));
  }
  BEN_TRACE_LINE(86);
  ben::Array<El> bar_ch = ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), page_view___flat_icon_btn(th, ben::String("go-previous"), ben::String("page:prev"), (current_idx > static_cast<int64_t>(0LL))), ui__Label(page_lbl, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(96LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.fg, ben::String("")), page_view___flat_icon_btn(th, ben::String("go-next"), ben::String("page:next"), (has_page && ((current_idx + static_cast<int64_t>(1LL)) < __ben_field_or_len(page_list)))), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.separator, ben::String(""), {}), page_view___flat_icon_btn(th, ben::String("object-rotate-left"), ben::String("page:rotleft"), has_page), page_view___flat_icon_btn(th, ben::String("object-rotate-right"), ben::String("page:rotright"), has_page), page_view___flat_btn(th, ben::String("Straighten"), ben::String("page:straighten"), has_page, false, static_cast<int64_t>(88LL)), page_view___flat_btn(th, ben::String("Crop to Content"), ben::String("page:autocrop"), has_page, false, static_cast<int64_t>(126LL)));
  BEN_TRACE_LINE(97);
  if (cropping) {
    bar_ch.push_back(page_view___flat_btn(th, ben::String("Crop"), ben::String("page:crop_apply"), has_page, true, static_cast<int64_t>(62LL)));
    bar_ch.push_back(page_view___flat_btn(th, ben::String("Cancel"), ben::String("page:crop_cancel"), true, false, static_cast<int64_t>(68LL)));
  } else {
    bar_ch.push_back(page_view___flat_btn(th, ben::String("Crop…"), ben::String("page:crop_toggle"), has_page, false, static_cast<int64_t>(68LL)));
  }
  BEN_TRACE_LINE(102);
  bar_ch.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.separator, ben::String(""), {}));
  BEN_TRACE_LINE(103);
  bar_ch.push_back(page_view___flat_icon_btn(th, ben::String("edit-delete"), ben::String("page:delete"), has_page));
  BEN_TRACE_LINE(104);
  bar_ch.push_back(page_view___flat_btn(th, ben::String("Back to Scanner"), ben::String("tab:scanner"), true, false, static_cast<int64_t>(126LL)));
  BEN_TRACE_LINE(105);
  bar_ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(107);
  ben::Array<El> col_ch;
  BEN_TRACE_LINE(108);
  col_ch.push_back(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), bar_ch));
  BEN_TRACE_LINE(109);
  col_ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(110);
  if ((!img_path.empty())) {
    col_ch.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), (img_h + static_cast<int64_t>(2LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Card(static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), (img_w + static_cast<int64_t>(2LL)), (img_h + static_cast<int64_t>(2LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), th.separator, ben::String(""), [&]() { auto _v0 = ui__Image(img_path, img_w, img_h, static_cast<int64_t>(0LL), ben::String("page:crop_canvas")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__Spacer(static_cast<int64_t>(1LL)))));
  }
  BEN_TRACE_LINE(118);
  col_ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(119);
  if ((!info.empty())) {
    col_ch.push_back(ui__Label(info, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.fg_secondary, ben::String("")));
  }
  BEN_TRACE_LINE(121);
  return ui__Column(static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.center_bg, col_ch);
}

