#include "ben_common.hpp"

int64_t selection_box___f_to_i(double v) {
  BEN_TRACE_FN("selection_box___f_to_i", "src/selection_box.ben", 6);
  BEN_TRACE_LINE(7);
  if ((v < 0.0)) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(9);
  int64_t hi = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(10);
  while (((static_cast<double>(hi) <= v) && (hi < static_cast<int64_t>(65536LL)))) {
    hi = (hi * static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(12);
  int64_t lo = (hi / static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(13);
  int64_t ans = lo;
  BEN_TRACE_LINE(14);
  while ((lo <= hi)) {
    auto mid = (lo + ((hi - lo) / static_cast<int64_t>(2LL)));
    if ((static_cast<double>(mid) <= v)) {
      ans = mid;
      lo = (mid + static_cast<int64_t>(1LL));
    } else {
      hi = (mid - static_cast<int64_t>(1LL));
    }
  }
  BEN_TRACE_LINE(21);
  return ans;
}

El selection_box___handle(const SheafTheme& th, int64_t hx, int64_t hy, const ben::String& act) {
  BEN_TRACE_FN("selection_box___handle", "src/selection_box.ben", 23);
  BEN_TRACE_LINE(24);
  return ui__Popup(hx, hy, static_cast<int64_t>(12LL), ben::String(""), [&]() { auto _v0 = ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), th.accent, act, {}); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

ben::Array<El> selection_box__overlay_popups(const SheafTheme& th, int64_t gx, int64_t gy, int64_t gw, int64_t gh, double x0, double y0, double x1, double y1, const ben::String& prefix) {
  BEN_TRACE_FN("selection_box__overlay_popups", "src/selection_box.ben", 29);
  BEN_TRACE_LINE(30);
  ben::Array<El> out;
  BEN_TRACE_LINE(31);
  if (((gw < static_cast<int64_t>(20LL)) || (gh < static_cast<int64_t>(20LL)))) {
    return out;
  }
  BEN_TRACE_LINE(33);
  auto bx0 = selection_box___f_to_i((x0 * static_cast<double>(gw)));
  BEN_TRACE_LINE(34);
  auto by0 = selection_box___f_to_i((y0 * static_cast<double>(gh)));
  BEN_TRACE_LINE(35);
  auto bx1 = selection_box___f_to_i((x1 * static_cast<double>(gw)));
  BEN_TRACE_LINE(36);
  auto by1 = selection_box___f_to_i((y1 * static_cast<double>(gh)));
  BEN_TRACE_LINE(37);
  if ((bx0 < static_cast<int64_t>(0LL))) {
    bx0 = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(39);
  if ((by0 < static_cast<int64_t>(0LL))) {
    by0 = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(41);
  if ((bx1 > gw)) {
    bx1 = gw;
  }
  BEN_TRACE_LINE(43);
  if ((by1 > gh)) {
    by1 = gh;
  }
  BEN_TRACE_LINE(45);
  if (((bx1 - bx0) < static_cast<int64_t>(16LL))) {
    bx1 = (bx0 + static_cast<int64_t>(16LL));
    if ((bx1 > gw)) {
      bx0 = (gw - static_cast<int64_t>(16LL));
      bx1 = gw;
    }
  }
  BEN_TRACE_LINE(50);
  if (((by1 - by0) < static_cast<int64_t>(16LL))) {
    by1 = (by0 + static_cast<int64_t>(16LL));
    if ((by1 > gh)) {
      by0 = (gh - static_cast<int64_t>(16LL));
      by1 = gh;
    }
  }
  BEN_TRACE_LINE(55);
  auto bw = (bx1 - bx0);
  BEN_TRACE_LINE(56);
  auto bh = (by1 - by0);
  BEN_TRACE_LINE(57);
  auto dim = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(92LL));
  BEN_TRACE_LINE(60);
  if ((by0 > static_cast<int64_t>(0LL))) {
    out.push_back(ui__Popup(gx, gy, gw, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), by0, gw, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, dim, (ben::to_str(prefix) + ben::String(":canvas")), {}); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(64);
  if (((gh - by1) > static_cast<int64_t>(0LL))) {
    out.push_back(ui__Popup(gx, (gy + by1), gw, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), (gh - by1), gw, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, dim, (ben::to_str(prefix) + ben::String(":canvas")), {}); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(68);
  if (((bx0 > static_cast<int64_t>(0LL)) && (bh > static_cast<int64_t>(0LL)))) {
    out.push_back(ui__Popup(gx, (gy + by0), bx0, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), bh, bx0, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, dim, (ben::to_str(prefix) + ben::String(":canvas")), {}); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(72);
  if ((((gw - bx1) > static_cast<int64_t>(0LL)) && (bh > static_cast<int64_t>(0LL)))) {
    out.push_back(ui__Popup((gx + bx1), (gy + by0), (gw - bx1), ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), bh, (gw - bx1), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, dim, (ben::to_str(prefix) + ben::String(":canvas")), {}); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(78);
  if (((bw > static_cast<int64_t>(16LL)) && (bh > static_cast<int64_t>(16LL)))) {
    out.push_back(ui__Popup(((gx + bx0) + static_cast<int64_t>(8LL)), ((gy + by0) + static_cast<int64_t>(8LL)), (bw - static_cast<int64_t>(16LL)), ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), (bh - static_cast<int64_t>(16LL)), (bw - static_cast<int64_t>(16LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, (ben::to_str(prefix) + ben::String(":move")), {}); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(84);
  out.push_back(ui__Popup((gx + bx0), (gy + by0), bw, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), bw, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.accent, ben::String(""), {}); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  BEN_TRACE_LINE(87);
  out.push_back(ui__Popup((gx + bx0), ((gy + by1) - static_cast<int64_t>(2LL)), bw, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), bw, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.accent, ben::String(""), {}); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  BEN_TRACE_LINE(90);
  out.push_back(ui__Popup((gx + bx0), (gy + by0), static_cast<int64_t>(2LL), ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), bh, static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.accent, ben::String(""), {}); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  BEN_TRACE_LINE(93);
  out.push_back(ui__Popup(((gx + bx1) - static_cast<int64_t>(2LL)), (gy + by0), static_cast<int64_t>(2LL), ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), bh, static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.accent, ben::String(""), {}); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  BEN_TRACE_LINE(98);
  if (((bw > static_cast<int64_t>(95LL)) && (bh > static_cast<int64_t>(30LL)))) {
    out.push_back(ui__Popup(((gx + bx1) - static_cast<int64_t>(82LL)), ((gy + by1) - static_cast<int64_t>(22LL)), static_cast<int64_t>(76LL), ben::String(""), [&]() { auto _v0 = ui__Label(ben::String("Drag to move"), static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(76LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(104);
  auto hx0 = ((gx + bx0) - static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(105);
  auto hxm = (((gx + bx0) + (bw / static_cast<int64_t>(2LL))) - static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(106);
  auto hx1 = ((gx + bx1) - static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(107);
  auto hy0 = ((gy + by0) - static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(108);
  auto hym = (((gy + by0) + (bh / static_cast<int64_t>(2LL))) - static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(109);
  auto hy1 = ((gy + by1) - static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(110);
  out.push_back(selection_box___handle(th, hx0, hy0, (ben::to_str(prefix) + ben::String(":h:nw"))));
  BEN_TRACE_LINE(111);
  out.push_back(selection_box___handle(th, hxm, hy0, (ben::to_str(prefix) + ben::String(":h:n"))));
  BEN_TRACE_LINE(112);
  out.push_back(selection_box___handle(th, hx1, hy0, (ben::to_str(prefix) + ben::String(":h:ne"))));
  BEN_TRACE_LINE(113);
  out.push_back(selection_box___handle(th, hx1, hym, (ben::to_str(prefix) + ben::String(":h:e"))));
  BEN_TRACE_LINE(114);
  out.push_back(selection_box___handle(th, hx1, hy1, (ben::to_str(prefix) + ben::String(":h:se"))));
  BEN_TRACE_LINE(115);
  out.push_back(selection_box___handle(th, hxm, hy1, (ben::to_str(prefix) + ben::String(":h:s"))));
  BEN_TRACE_LINE(116);
  out.push_back(selection_box___handle(th, hx0, hy1, (ben::to_str(prefix) + ben::String(":h:sw"))));
  BEN_TRACE_LINE(117);
  out.push_back(selection_box___handle(th, hx0, hym, (ben::to_str(prefix) + ben::String(":h:w"))));
  BEN_TRACE_LINE(118);
  return out;
}

El selection_box__render(const SheafTheme& th, int64_t box_w, int64_t box_h, double x0, double y0, double x1, double y1) {
  BEN_TRACE_FN("selection_box__render", "src/selection_box.ben", 121);
  BEN_TRACE_LINE(122);
  auto bw = selection_box___f_to_i(((x1 - x0) * static_cast<double>(box_w)));
  BEN_TRACE_LINE(123);
  auto bh = selection_box___f_to_i(((y1 - y0) * static_cast<double>(box_h)));
  BEN_TRACE_LINE(124);
  if ((bw < static_cast<int64_t>(60LL))) {
    bw = static_cast<int64_t>(60LL);
  }
  BEN_TRACE_LINE(126);
  if ((bh < static_cast<int64_t>(48LL))) {
    bh = static_cast<int64_t>(48LL);
  }
  BEN_TRACE_LINE(128);
  return ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), bw, bh, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), th.accent, ben::String("selbox:clear"), {});
}

