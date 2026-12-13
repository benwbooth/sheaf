#include "ben_common.hpp"

bool options_sheet___skip_opt(const ben::String& name) {
  BEN_TRACE_FN("options_sheet___skip_opt", "src/options_sheet.ben", 7);
  BEN_TRACE_LINE(8);
  return ((((((((name == ben::String("source")) || (name == ben::String("mode"))) || (name == ben::String("resolution"))) || (name == ben::String("tl-x"))) || (name == ben::String("tl-y"))) || (name == ben::String("br-x"))) || (name == ben::String("br-y"))) || (name == ben::String("preview")));
}

El options_sheet___option_row(const SheafTheme& th, const SaneOpt& o) {
  BEN_TRACE_FN("options_sheet___option_row", "src/options_sheet.ben", 10);
  BEN_TRACE_LINE(11);
  auto lbl = o.title;
  BEN_TRACE_LINE(12);
  if (lbl.empty()) {
    lbl = o.name;
  }
  BEN_TRACE_LINE(14);
  if ((!o.unit.empty())) {
    lbl = (ben::to_str(lbl) + ben::String(" (") + ben::to_str(o.unit) + ben::String(")"));
  }
  BEN_TRACE_LINE(16);
  auto label_fg = th.fg;
  BEN_TRACE_LINE(17);
  if ((!o.active)) {
    label_fg = th.fg_muted;
  }
  BEN_TRACE_LINE(20);
  auto ctrl_el = ui__Label(o.value, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(280LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_secondary, ben::String(""));
  BEN_TRACE_LINE(21);
  if ((!o.active)) {
    if ((o.kind == ben::String("bool"))) {
      ctrl_el = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(280LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Switch(ben::String(""), (o.value == ben::String("true")), static_cast<int64_t>(36LL), ben::String(""))));
    } else {
      if ((!o.choices.empty())) {
        ctrl_el = ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(280LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(12LL)), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(10LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(o.value, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String("")), ui__Label(ben::String("⌃⌄"), static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(20LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.fg_muted, ben::String("")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
      } else {
        if (o.has_range) {
          ctrl_el = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(280LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(190LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), static_cast<int64_t>(190LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), true, th.field, ben::String(""), {}), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Label(o.value, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(76LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_muted, ben::String(""))));
        }
      }
    }
  } else {
    if ((o.kind == ben::String("bool"))) {
      ctrl_el = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(280LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Switch(ben::String(""), (o.value == ben::String("true")), static_cast<int64_t>(36LL), (ben::String("opt:toggle:") + ben::to_str(o.name)))));
    } else {
      if ((o.kind == ben::String("button"))) {
        ctrl_el = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(280LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(lbl, static_cast<int64_t>(160LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.field, true, th.fg, (ben::String("opt:btn:") + ben::to_str(o.name))), ui__Spacer(static_cast<int64_t>(1LL))));
      } else {
        if ((!o.choices.empty())) {
          ctrl_el = ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(280LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), th.field, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), (ben::String("opt:menu:") + ben::to_str(o.name)), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(10LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(o.value, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("⌃⌄"), static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(20LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.fg_secondary, ben::String("")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
        } else {
          if (o.has_range) {
            auto span = (o.max_val - o.min_val);
            auto cur = sane__parse_f64_simple(o.value, o.min_val);
            int64_t fill_w = static_cast<int64_t>(4LL);
            if ((span > 0.0)) {
              auto ratio = ((cur - o.min_val) / span);
              if ((ratio < 0.0)) {
                ratio = 0.0;
              }
              if ((ratio > 1.0)) {
                ratio = 1.0;
              }
              fill_w = sane__to_i64((ratio * 140.0));
              if ((fill_w < static_cast<int64_t>(4LL))) {
                fill_w = static_cast<int64_t>(4LL);
              }
            }
            ctrl_el = ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(280LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(11LL), th.field, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), (ben::String("opt:dec:") + ben::to_str(o.name)), [&]() { auto _v0 = ui__Label(ben::String("−"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(22LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(140LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), static_cast<int64_t>(140LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), true, th.field, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), fill_w, static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), true, th.accent, ben::String(""), {}), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(11LL), th.field, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), (ben::String("opt:inc:") + ben::to_str(o.name)), [&]() { auto _v0 = ui__Label(ben::String("+"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(22LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__Label(o.value, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(58LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.fg, ben::String(""))));
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(90);
  return ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(lbl, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), label_fg, ben::String("")), ben::move(ctrl_el)));
}

El options_sheet__render(const SheafTheme& th, const ben::Array<SaneOpt>& opts, bool show_adv, int64_t scroll_y, int64_t max_h) {
  BEN_TRACE_FN("options_sheet__render", "src/options_sheet.ben", 95);
  BEN_TRACE_LINE(96);
  ben::Array<El> list_ch;
  BEN_TRACE_LINE(97);
  auto pending_group = ben::String("");
  BEN_TRACE_LINE(98);
  int64_t shown_cnt = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(99);
  { auto __ben_iter = opts;
  for (const auto& o : __ben_iter) {
    if ((o.kind == ben::String("group"))) {
      pending_group = o.title;
      continue;
    }
    if ((options_sheet___skip_opt(o.name) || (!o.settable))) {
      continue;
    }
    if ((o.advanced && (!show_adv))) {
      continue;
    }
    if ((!pending_group.empty())) {
      list_ch.push_back(ui__Label(pending_group, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_secondary, ben::String("")));
      pending_group = ben::String("");
    }
    list_ch.push_back(options_sheet___option_row(th, o));
    shown_cnt += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(112);
  if ((shown_cnt == static_cast<int64_t>(0LL))) {
    list_ch.push_back(ui__Label(ben::String("No extra settable options exposed by this scanner."), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_secondary, ben::String("")));
  }
  BEN_TRACE_LINE(115);
  int64_t card_h = static_cast<int64_t>(580LL);
  BEN_TRACE_LINE(116);
  if ((max_h < card_h)) {
    card_h = max_h;
  }
  BEN_TRACE_LINE(118);
  return ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(10LL), static_cast<int64_t>(620LL), card_h, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), th.glass_menu, th.separator, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("More Scanner Options"), static_cast<int64_t>(17LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("These depend on your scanner. Sheaf remembers your choices for it."), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_secondary, ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Show advanced options"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Switch(ben::String(""), show_adv, static_cast<int64_t>(36LL), ben::String("toggle:advanced")))), ui__Scroll(scroll_y, static_cast<int64_t>(4LL), static_cast<int64_t>(8LL), static_cast<int64_t>(1LL), list_ch), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Done"), static_cast<int64_t>(88LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("sheet:close"))))));
}

