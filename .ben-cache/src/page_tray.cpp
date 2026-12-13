#include "ben_common.hpp"

int64_t page_tray___thumb_w(const PageInfo& p, int64_t card_h) {
  BEN_TRACE_FN("page_tray___thumb_w", "src/page_tray.ben", 7);
  BEN_TRACE_LINE(8);
  int64_t tw = ((card_h * static_cast<int64_t>(77LL)) / static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(9);
  if (((p.height > static_cast<int64_t>(0LL)) && (p.width > static_cast<int64_t>(0LL)))) {
    tw = ((card_h * p.width) / p.height);
    if ((tw < static_cast<int64_t>(44LL))) {
      tw = static_cast<int64_t>(44LL);
    }
    if ((tw > static_cast<int64_t>(180LL))) {
      tw = static_cast<int64_t>(180LL);
    }
  }
  BEN_TRACE_LINE(15);
  return tw;
}

El page_tray__render(const SheafTheme& th, const ben::Array<PageInfo>& pages, int64_t current_idx) {
  BEN_TRACE_FN("page_tray__render", "src/page_tray.ben", 17);
  BEN_TRACE_LINE(18);
  ben::Array<El> ch;
  BEN_TRACE_LINE(19);
  if (pages.empty()) {
    ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
    ch.push_back(ui__Label(ben::String("Scanned pages appear here. Drag them to put them in order."), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.fg_secondary, ben::String("")));
    ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  } else {
    ben::Array<El> row_ch;
    int64_t i = static_cast<int64_t>(0LL);
    auto card_h = (th.tray_height - static_cast<int64_t>(46LL));
    { auto __ben_iter = pages;
    for (const auto& p : __ben_iter) {
      auto is_sel = (p.selected || (i == current_idx));
      auto frame_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
      auto frame_border = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
      auto lbl_fg = th.fg_secondary;
      if (is_sel) {
        frame_bg = ui__rgba(static_cast<int64_t>(10LL), static_cast<int64_t>(132LL), static_cast<int64_t>(255LL), static_cast<int64_t>(56LL));
        frame_border = th.accent;
        lbl_fg = th.accent;
      }
      auto tw = page_tray___thumb_w(p, card_h);
      auto img_el = ui__Image(p.thumb, tw, card_h, static_cast<int64_t>(0LL), (ben::String("page:select:") + ben::to_str(i)));
      auto inner_card = ui__Card(static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), (tw + static_cast<int64_t>(2LL)), (card_h + static_cast<int64_t>(2LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), th.separator, (ben::String("page:select:") + ben::to_str(i)), [&]() { auto _v0 = img_el; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
      auto outer_card = ui__Card(static_cast<int64_t>(3LL), static_cast<int64_t>(0LL), (tw + static_cast<int64_t>(8LL)), (card_h + static_cast<int64_t>(8LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), frame_bg, frame_border, (ben::String("page:select:") + ben::to_str(i)), [&]() { auto _v0 = inner_card; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
      row_ch.push_back(ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), (tw + static_cast<int64_t>(8LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(outer_card, ui__Label(ben::to_str((i + static_cast<int64_t>(1LL))), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), lbl_fg, ben::String("")))));
      i += static_cast<int64_t>(1LL);
    } }
    row_ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
    ch.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), (th.tray_height - static_cast<int64_t>(18LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), row_ch));
  }
  BEN_TRACE_LINE(47);
  return ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), th.tray_height, static_cast<int64_t>(0LL), true, th.window, ch);
}

ben::Array<El> page_tray__hover_popups(const SheafTheme& th, const ben::Array<PageInfo>& pages, const ben::String& hover_act, int64_t win_h) {
  BEN_TRACE_FN("page_tray__hover_popups", "src/page_tray.ben", 50);
  BEN_TRACE_LINE(51);
  ben::Array<El> out;
  BEN_TRACE_LINE(52);
  if ((pages.empty() || hover_act.empty())) {
    return out;
  }
  BEN_TRACE_LINE(54);
  int64_t hov_idx = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(55);
  if (ben::str_starts_with(hover_act, ben::String("page:select:"))) {
    hov_idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(hover_act, static_cast<int64_t>(12LL), static_cast<int64_t>(hover_act.size())))), (-static_cast<int64_t>(1LL)));
  } else {
    if (ben::str_starts_with(hover_act, ben::String("page:rotleft_at:"))) {
      hov_idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(hover_act, static_cast<int64_t>(16LL), static_cast<int64_t>(hover_act.size())))), (-static_cast<int64_t>(1LL)));
    } else {
      if (ben::str_starts_with(hover_act, ben::String("page:rotright_at:"))) {
        hov_idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(hover_act, static_cast<int64_t>(17LL), static_cast<int64_t>(hover_act.size())))), (-static_cast<int64_t>(1LL)));
      } else {
        if (ben::str_starts_with(hover_act, ben::String("page:delete_at:"))) {
          hov_idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(hover_act, static_cast<int64_t>(15LL), static_cast<int64_t>(hover_act.size())))), (-static_cast<int64_t>(1LL)));
        }
      }
    }
  }
  BEN_TRACE_LINE(63);
  if (((hov_idx < static_cast<int64_t>(0LL)) || (hov_idx >= __ben_field_or_len(pages)))) {
    return out;
  }
  BEN_TRACE_LINE(65);
  auto card_h = (th.tray_height - static_cast<int64_t>(46LL));
  BEN_TRACE_LINE(66);
  int64_t cx = static_cast<int64_t>(10LL);
  BEN_TRACE_LINE(67);
  int64_t k = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(68);
  while ((k < hov_idx)) {
    cx += ((page_tray___thumb_w(pages[k], card_h) + static_cast<int64_t>(8LL)) + static_cast<int64_t>(14LL));
    k += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(71);
  auto tw = page_tray___thumb_w(pages[hov_idx], card_h);
  BEN_TRACE_LINE(72);
  int64_t bar_w = static_cast<int64_t>(88LL);
  BEN_TRACE_LINE(73);
  auto bar_x = (cx + (((tw + static_cast<int64_t>(8LL)) - bar_w) / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(74);
  auto bar_y = ((((win_h - th.tray_height) + static_cast<int64_t>(10LL)) + card_h) - static_cast<int64_t>(24LL));
  BEN_TRACE_LINE(75);
  out.push_back(ui__Popup(bar_x, bar_y, bar_w, ben::String(""), [&]() { auto _v0 = ui__Card(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), bar_w, static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(7LL), th.glass_menu, th.separator, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Icon(ben::String("object-rotate-left"), static_cast<int64_t>(24LL), static_cast<int64_t>(24LL), th.fg, (ben::String("page:rotleft_at:") + ben::to_str(hov_idx))), ui__Icon(ben::String("object-rotate-right"), static_cast<int64_t>(24LL), static_cast<int64_t>(24LL), th.fg, (ben::String("page:rotright_at:") + ben::to_str(hov_idx))), ui__Icon(ben::String("edit-delete"), static_cast<int64_t>(24LL), static_cast<int64_t>(24LL), th.fg, (ben::String("page:delete_at:") + ben::to_str(hov_idx))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  BEN_TRACE_LINE(84);
  return out;
}

