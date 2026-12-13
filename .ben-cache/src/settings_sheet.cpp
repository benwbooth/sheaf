#include "ben_common.hpp"

El settings_sheet___setting_row(const SheafTheme& th, const ben::String& label_txt, const ben::String& help_txt, const El& ctrl) {
  BEN_TRACE_FN("settings_sheet___setting_row", "src/settings_sheet.ben", 8);
  BEN_TRACE_LINE(9);
  return ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(label_txt, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(196LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ctrl)), ui__WrapLabel(help_txt, static_cast<int64_t>(11LL), false, th.fg_secondary)));
}

El settings_sheet___pill_choice(const SheafTheme& th, const ben::Array<ben::String>& labels, const ben::Array<ben::String>& acts, int64_t active_i) {
  BEN_TRACE_FN("settings_sheet___pill_choice", "src/settings_sheet.ben", 17);
  BEN_TRACE_LINE(18);
  ben::Array<El> r_ch;
  BEN_TRACE_LINE(19);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(20);
  while ((i < __ben_field_or_len(labels))) {
    auto is_on = (i == active_i);
    auto bg_c = th.field;
    auto fg_c = th.fg;
    if (is_on) {
      bg_c = th.accent;
      fg_c = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
    }
    r_ch.push_back(ui__Button(labels[i], static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, is_on, true, (!is_on), bg_c, (!is_on), fg_c, acts[i]));
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(29);
  r_ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(30);
  return ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), r_ch);
}

El settings_sheet__render(const SheafTheme& th, const Settings& cfg, int64_t scroll_y, int64_t max_h, const ben::String& focused_field) {
  BEN_TRACE_FN("settings_sheet__render", "src/settings_sheet.ben", 32);
  BEN_TRACE_LINE(33);
  auto langs = export__ocr_languages();
  BEN_TRACE_LINE(34);
  auto has_ocr = (!langs.empty());
  BEN_TRACE_LINE(35);
  int64_t ap_idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(36);
  if ((cfg.appearance == ben::String("light"))) {
    ap_idx = static_cast<int64_t>(1LL);
  } else {
    if ((cfg.appearance == ben::String("dark"))) {
      ap_idx = static_cast<int64_t>(2LL);
    }
  }
  BEN_TRACE_LINE(40);
  int64_t fmt_idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(41);
  if ((cfg.format == ben::String("png"))) {
    fmt_idx = static_cast<int64_t>(1LL);
  } else {
    if ((cfg.format == ben::String("jpeg"))) {
      fmt_idx = static_cast<int64_t>(2LL);
    }
  }
  BEN_TRACE_LINE(45);
  int64_t aft_idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(46);
  if ((cfg.after_save == ben::String("open"))) {
    aft_idx = static_cast<int64_t>(1LL);
  } else {
    if ((cfg.after_save == ben::String("nothing"))) {
      aft_idx = static_cast<int64_t>(2LL);
    }
  }
  BEN_TRACE_LINE(51);
  auto q_fill = (((cfg.jpeg_quality - static_cast<int64_t>(30LL)) * static_cast<int64_t>(190LL)) / static_cast<int64_t>(70LL));
  BEN_TRACE_LINE(52);
  auto q_w = ben::move(q_fill);
  BEN_TRACE_LINE(53);
  if ((q_w < static_cast<int64_t>(6LL))) {
    q_w = static_cast<int64_t>(6LL);
  }
  BEN_TRACE_LINE(55);
  if ((q_w > static_cast<int64_t>(190LL))) {
    q_w = static_cast<int64_t>(190LL);
  }
  BEN_TRACE_LINE(58);
  auto lang_lbl = ben::String("None installed");
  BEN_TRACE_LINE(59);
  if (has_ocr) {
    lang_lbl = (ben::to_str(cfg.ocr_language) + ben::String(" ⌄"));
  }
  BEN_TRACE_LINE(61);
  auto lang_help = ben::String("Text recognition isn't installed.");
  BEN_TRACE_LINE(62);
  if (has_ocr) {
    lang_help = ben::String("The language text recognition reads.");
  }
  BEN_TRACE_LINE(65);
  ben::Array<El> list_ch = ben::make_arr_or_tup(settings_sheet___setting_row(th, ben::String("Appearance"), ben::String("Automatic follows the desktop's light or dark mode (hearth's setting)."), settings_sheet___pill_choice(th, ben::make_arr_or_tup(ben::String("Automatic"), ben::String("Light"), ben::String("Dark")), ben::make_arr_or_tup(ben::String("settings:appearance:auto"), ben::String("settings:appearance:light"), ben::String("settings:appearance:dark")), ap_idx)), settings_sheet___setting_row(th, ben::String("Save as"), ben::String("The format Save… suggests. PDF puts every page in one document."), settings_sheet___pill_choice(th, ben::make_arr_or_tup(ben::String("PDF"), ben::String("PNG"), ben::String("JPEG")), ben::make_arr_or_tup(ben::String("save:format:pdf"), ben::String("save:format:png"), ben::String("save:format:jpeg")), fmt_idx)), settings_sheet___setting_row(th, ben::String("Name"), ben::String("The name Save… suggests. {date} becomes today's date, {time} the time."), ui__TextField(cfg.name_pattern, ben::String("Scan {date} at {time}"), (focused_field == ben::String("settings_pattern")), static_cast<int64_t>(320LL), ben::String("field:settings_pattern"), ben::String(""), static_cast<int64_t>(0LL))), settings_sheet___setting_row(th, ben::String("Save in"), ben::String("The folder Save… suggests. Save… can always choose another."), ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(320LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), th.field, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ben::String("settings:browse"), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(10LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(cfg.save_folder, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::String("⌃⌄"), static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(20LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.fg_secondary, ben::String("")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }())), settings_sheet___setting_row(th, ben::String("After saving"), ben::String("What happens once the file is saved."), settings_sheet___pill_choice(th, ben::make_arr_or_tup(ben::String("Show in Grove"), ben::String("Open"), ben::String("Nothing")), ben::make_arr_or_tup(ben::String("settings:after:grove"), ben::String("settings:after:open"), ben::String("settings:after:nothing")), aft_idx)), settings_sheet___setting_row(th, ben::String("Picture quality"), ben::String("For JPEG files and the pictures inside PDFs. Higher keeps more detail; lower makes smaller files."), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(320LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(11LL), th.field, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ben::String("settings:quality_down"), [&]() { auto _v0 = ui__Label(ben::String("−"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(22LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(190LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), static_cast<int64_t>(190LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), true, th.field, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), q_w, static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), true, th.accent, ben::String(""), {}), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(11LL), th.field, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ben::String("settings:quality_up"), [&]() { auto _v0 = ui__Label(ben::String("+"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(22LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__Label((ben::to_str(cfg.jpeg_quality) + ben::String("%")), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(42LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.fg, ben::String(""))))), settings_sheet___setting_row(th, ben::String("Searchable PDFs"), ben::String("Recognise the words on each page when saving a PDF, so it can be searched and its text copied."), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(320LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Switch(ben::String(""), cfg.ocr, static_cast<int64_t>(36LL), ben::String("settings:ocr"))))), settings_sheet___setting_row(th, ben::String("Text language"), lang_help, ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(320LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), th.field, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ben::String("settings:lang_next"), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(10LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), [&]() { auto _v0 = ui__Label(lang_lbl, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }())), settings_sheet___setting_row(th, ben::String("Straighten new pages"), ben::String("Level every page as it's scanned (also on the scan panel)."), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(320LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Switch(ben::String(""), cfg.auto_straighten, static_cast<int64_t>(36LL), ben::String("toggle:straighten"))))), settings_sheet___setting_row(th, ben::String("Crop new pages"), ben::String("Trim the empty glass around each page as it's scanned (also on the scan panel)."), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(320LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Switch(ben::String(""), cfg.auto_crop, static_cast<int64_t>(36LL), ben::String("toggle:crop"))))), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Show the Welcome Tour"), static_cast<int64_t>(204LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.field, true, th.fg, ben::String("action:welcome")), ui__Spacer(static_cast<int64_t>(1LL)))));
  BEN_TRACE_LINE(116);
  int64_t card_h = static_cast<int64_t>(620LL);
  BEN_TRACE_LINE(117);
  if ((max_h < card_h)) {
    card_h = max_h;
  }
  BEN_TRACE_LINE(119);
  return ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(12LL), static_cast<int64_t>(600LL), card_h, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), th.glass_menu, th.separator, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Settings"), static_cast<int64_t>(17LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Scroll(scroll_y, static_cast<int64_t>(2LL), static_cast<int64_t>(14LL), static_cast<int64_t>(1LL), list_ch), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Done"), static_cast<int64_t>(88LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("sheet:close"))))));
}

