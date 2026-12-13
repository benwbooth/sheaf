#include "ben_common.hpp"

El toast__render(const SheafTheme& th, const ben::String& msg, bool is_err, const ben::String& file_path) {
  BEN_TRACE_FN("toast__render", "src/toast.ben", 5);
  BEN_TRACE_LINE(6);
  auto border_c = th.separator;
  BEN_TRACE_LINE(7);
  auto ic_name = ben::String("dialog-information|emblem-default");
  BEN_TRACE_LINE(8);
  auto ic_fg = th.accent;
  BEN_TRACE_LINE(9);
  if (is_err) {
    border_c = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(69LL), static_cast<int64_t>(58LL));
    ic_name = ben::String("dialog-error|dialog-warning");
    ic_fg = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(69LL), static_cast<int64_t>(58LL));
  }
  BEN_TRACE_LINE(13);
  ben::Array<El> row_ch = ben::make_arr_or_tup(ui__Icon(ic_name, static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), ic_fg, ben::String("")), ui__Label(msg, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")));
  BEN_TRACE_LINE(17);
  if ((!file_path.empty())) {
    row_ch.push_back(ui__Button(ben::String("Open"), static_cast<int64_t>(64LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(13LL), static_cast<int64_t>(0LL), true, false, true, true, th.field, true, th.fg, ben::String("toast:open")));
    row_ch.push_back(ui__Button(ben::String("Show in Grove"), static_cast<int64_t>(116LL), static_cast<int64_t>(26LL), static_cast<int64_t>(8LL), static_cast<int64_t>(13LL), static_cast<int64_t>(0LL), true, false, true, true, th.field, true, th.fg, ben::String("toast:grove")));
  }
  BEN_TRACE_LINE(20);
  row_ch.push_back(ui__Button(ben::String("✕"), static_cast<int64_t>(24LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), true, false, true, true, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), true, th.fg_secondary, ben::String("toast:dismiss")));
  BEN_TRACE_LINE(21);
  return ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), th.glass_menu, border_c, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), row_ch); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

