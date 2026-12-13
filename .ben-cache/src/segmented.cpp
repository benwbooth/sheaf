#include "ben_common.hpp"

El segmented__render(const SheafTheme& th, const ben::String& left_lbl, const ben::String& right_lbl, int64_t active_idx, const ben::String& left_act, const ben::String& right_act) {
  BEN_TRACE_FN("segmented__render", "src/segmented.ben", 6);
  BEN_TRACE_LINE(7);
  auto track_bg = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(20LL));
  BEN_TRACE_LINE(8);
  auto track_border = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(18LL));
  BEN_TRACE_LINE(9);
  auto active_bg = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(48LL));
  BEN_TRACE_LINE(10);
  auto inactive_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(11);
  if ((!th.dark)) {
    track_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
    track_border = th.separator;
    active_bg = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
  }
  BEN_TRACE_LINE(15);
  auto bg0 = inactive_bg;
  BEN_TRACE_LINE(16);
  auto fg0 = th.fg_secondary;
  BEN_TRACE_LINE(17);
  auto b0 = false;
  BEN_TRACE_LINE(18);
  auto bg1 = ben::move(inactive_bg);
  BEN_TRACE_LINE(19);
  auto fg1 = th.fg_secondary;
  BEN_TRACE_LINE(20);
  auto b1 = false;
  BEN_TRACE_LINE(21);
  if ((active_idx == static_cast<int64_t>(0LL))) {
    bg0 = ben::move(active_bg);
    fg0 = th.fg;
    b0 = true;
  } else {
    bg1 = ben::move(active_bg);
    fg1 = th.fg;
    b1 = true;
  }
  BEN_TRACE_LINE(29);
  return ui__Card(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), track_bg, track_border, ben::String(""), [&]() { ben::Array<El> __ui_ch; __ui_ch.push_back(ui__Row(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), [&]() { ben::Array<El> __ui_ch; __ui_ch.push_back(ui__Button(left_lbl, static_cast<int64_t>(82LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), b0, false, true, true, bg0, true, fg0, left_act)); __ui_ch.push_back(ui__Button(right_lbl, static_cast<int64_t>(94LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), b1, false, true, true, bg1, true, fg1, right_act)); return __ui_ch; }())); return __ui_ch; }());
}

