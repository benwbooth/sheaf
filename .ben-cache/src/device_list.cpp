#include "ben_common.hpp"

El device_list__render(const SheafTheme& th, const ben::Array<DeviceInfo>& devices, const ben::String& current_dev, bool searching) {
  BEN_TRACE_FN("device_list__render", "src/device_list.ben", 7);
  BEN_TRACE_LINE(8);
  ben::Array<El> ch;
  BEN_TRACE_LINE(9);
  ch.push_back(ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Scanners"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg_secondary, ben::String("")), ui__Icon(ben::String("refresh"), static_cast<int64_t>(20LL), static_cast<int64_t>(20LL), th.fg_secondary, ben::String("refresh:scanners")))));
  BEN_TRACE_LINE(13);
  if (devices.empty()) {
    if (searching) {
      ch.push_back(ui__Column(static_cast<int64_t>(6LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, [&]() { auto _v0 = ui__Label(ben::String("Looking for scanners…"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
    } else {
      ch.push_back(ui__Column(static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("No scanners found."), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel(ben::String("Check that the scanner is turned on and connected (USB cable, or the same network as this computer), then click ↻."), static_cast<int64_t>(12LL), false, th.fg_secondary), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), {}), ui__WrapLabel(ben::String("See Help › My scanner isn't in the list."), static_cast<int64_t>(12LL), false, th.fg_secondary))));
    }
  } else {
    auto di = static_cast<int64_t>(0LL);
    { auto __ben_iter = devices;
    for (const auto& dev : __ben_iter) {
      auto is_cur = (dev.name == current_dev);
      auto row_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
      auto row_border = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
      auto title_fg = th.fg;
      auto sub_fg = th.fg_secondary;
      if (is_cur) {
        row_bg = th.accent;
        row_border = th.accent;
        title_fg = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
        sub_fg = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(210LL));
      }
      auto conn_lbl = ben::String("Scanner");
      if ((dev.connection == ben::String("network"))) {
        conn_lbl = ben::String("Network");
      } else {
        if ((dev.connection == ben::String("usb"))) {
          conn_lbl = ben::String("USB");
        }
      }
      auto sub_txt = conn_lbl;
      if ((!dev.kind.empty())) {
        sub_txt = (ben::to_str(conn_lbl) + ben::String(" · ") + ben::to_str(dev.kind));
      }
      auto icon_name = ben::String("scanner|printer");
      if ((dev.connection == ben::String("network"))) {
        icon_name = ben::String("printer-network|scanner|printer");
      }
      ch.push_back(ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(45LL), static_cast<int64_t>(0LL), static_cast<int64_t>(7LL), row_bg, row_border, (ben::String("device:") + ben::to_str(di)), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(33LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Icon(icon_name, static_cast<int64_t>(24LL), static_cast<int64_t>(24LL), title_fg, ben::String("")), ui__Column(static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(dev.label, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(17LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), title_fg, ben::String("")), ui__Label(sub_txt, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), sub_fg, ben::String("")))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
      di += static_cast<int64_t>(1LL);
    } }
  }
  BEN_TRACE_LINE(59);
  ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(60);
  return ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(10LL), th.sidebar_width, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.sidebar, ch);
}

