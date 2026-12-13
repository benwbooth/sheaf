#include "ben_common.hpp"

El save_sheet___slider_row(const SheafTheme& th, int64_t pct, const ben::String& dec_act, const ben::String& inc_act) {
  BEN_TRACE_FN("save_sheet___slider_row", "src/save_sheet.ben", 8);
  BEN_TRACE_LINE(10);
  auto frac = (((pct - static_cast<int64_t>(30LL)) * static_cast<int64_t>(280LL)) / static_cast<int64_t>(70LL));
  BEN_TRACE_LINE(11);
  if ((frac < static_cast<int64_t>(8LL))) {
    frac = static_cast<int64_t>(8LL);
  }
  BEN_TRACE_LINE(13);
  if ((frac > static_cast<int64_t>(272LL))) {
    frac = static_cast<int64_t>(272LL);
  }
  BEN_TRACE_LINE(15);
  return ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Quality"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(54LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), th.field, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), dec_act, [&]() { auto _v0 = ui__Label(ben::String("−"), static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(24LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(250LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(11LL), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), static_cast<int64_t>(250LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), true, th.field, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), ((frac * static_cast<int64_t>(250LL)) / static_cast<int64_t>(280LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), true, th.accent, ben::String(""), {}), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), th.field, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), inc_act, [&]() { auto _v0 = ui__Label(ben::String("+"), static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(24LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__Label((ben::to_str(pct) + ben::String("%")), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(42LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String(""))));
}

El save_sheet__render(const SheafTheme& th, const Settings& cfg, int64_t page_count, const ben::String& save_name, const ben::String& save_fmt, bool save_ocr, int64_t save_qual, const ben::String& save_dir, const ben::String& focused_field) {
  BEN_TRACE_FN("save_sheet__render", "src/save_sheet.ben", 34);
  BEN_TRACE_LINE(35);
  auto docs_dir = settings__user_dir(ben::String("DOCUMENTS"));
  BEN_TRACE_LINE(36);
  auto pics_dir = settings__user_dir(ben::String("PICTURES"));
  BEN_TRACE_LINE(37);
  auto langs = export__ocr_languages();
  BEN_TRACE_LINE(38);
  auto has_ocr = (!langs.empty());
  BEN_TRACE_LINE(39);
  int64_t card_h = static_cast<int64_t>(382LL);
  BEN_TRACE_LINE(40);
  if ((save_fmt == ben::String("pdf"))) {
    card_h += static_cast<int64_t>(32LL);
  }
  BEN_TRACE_LINE(42);
  if ((save_fmt != ben::String("png"))) {
    card_h += static_cast<int64_t>(36LL);
  }
  BEN_TRACE_LINE(45);
  ben::Array<El> ch = ben::make_arr_or_tup(ui__Label(ben::String("Save Scans"), static_cast<int64_t>(17LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("Name"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__TextField(save_name, ben::String("Scan name…"), (focused_field == ben::String("save_name")), static_cast<int64_t>(460LL), ben::String("field:save_name"), ben::String(""), static_cast<int64_t>(0LL)), ui__Label(ben::String("Where"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(460LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), th.field, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ben::String("save:browse"), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(10LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(save_dir, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("Browse…"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(64LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.fg_secondary, ben::String("")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Documents"), static_cast<int64_t>(104LL), static_cast<int64_t>(26LL), static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), static_cast<int64_t>(0LL), true, (save_dir == docs_dir), true, (save_dir != docs_dir), th.field, (save_dir != docs_dir), th.fg, (ben::String("save:folder:") + ben::to_str(docs_dir))), ui__Button(ben::String("Pictures"), static_cast<int64_t>(94LL), static_cast<int64_t>(26LL), static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), static_cast<int64_t>(0LL), true, (save_dir == pics_dir), true, (save_dir != pics_dir), th.field, (save_dir != pics_dir), th.fg, (ben::String("save:folder:") + ben::to_str(pics_dir))), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Label(ben::String("Format"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("PDF — one document"), static_cast<int64_t>(164LL), static_cast<int64_t>(30LL), static_cast<int64_t>(10LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), true, (save_fmt == ben::String("pdf")), true, (save_fmt != ben::String("pdf")), th.field, (save_fmt != ben::String("pdf")), th.fg, ben::String("save:format:pdf")), ui__Button(ben::String("PNG — full quality"), static_cast<int64_t>(142LL), static_cast<int64_t>(30LL), static_cast<int64_t>(10LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), true, (save_fmt == ben::String("png")), true, (save_fmt != ben::String("png")), th.field, (save_fmt != ben::String("png")), th.fg, ben::String("save:format:png")), ui__Button(ben::String("JPEG — smaller"), static_cast<int64_t>(134LL), static_cast<int64_t>(30LL), static_cast<int64_t>(10LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), true, (save_fmt == ben::String("jpeg")), true, (save_fmt != ben::String("jpeg")), th.field, (save_fmt != ben::String("jpeg")), th.fg, ben::String("save:format:jpeg")))));
  BEN_TRACE_LINE(68);
  if ((save_fmt == ben::String("pdf"))) {
    auto ocr_lbl = ben::String("Searchable text (recognise the words on the pages)");
    if ((!has_ocr)) {
      ocr_lbl = ben::String("Searchable text (text recognition isn't installed)");
    }
    ch.push_back(ui__Checkbox(ocr_lbl, save_ocr, static_cast<int64_t>(460LL), ben::String("save:ocr")));
  }
  BEN_TRACE_LINE(73);
  if ((save_fmt != ben::String("png"))) {
    ch.push_back(save_sheet___slider_row(th, save_qual, ben::String("save:quality:down"), ben::String("save:quality:up")));
  }
  BEN_TRACE_LINE(75);
  ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(76);
  ch.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Cancel"), static_cast<int64_t>(86LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.field, true, th.fg, ben::String("sheet:close")), ui__Button(ben::String("Save"), static_cast<int64_t>(86LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, true, (page_count > static_cast<int64_t>(0LL)), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("save:confirm")))));
  BEN_TRACE_LINE(81);
  return ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(10LL), static_cast<int64_t>(500LL), card_h, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), th.glass_menu, th.separator, ben::String(""), ch);
}

