#include "ben_common.hpp"

El main_window__GTip(const SheafTheme& th, const ben::String& text) {
  BEN_TRACE_FN("main_window__GTip", "src/main_window.ben", 22);
  BEN_TRACE_LINE(23);
  return ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), th.glass_menu, th.separator, ben::String(""), [&]() { auto _v0 = ui__Label(text, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El main_window___about_sheet(const SheafTheme& th) {
  BEN_TRACE_FN("main_window___about_sheet", "src/main_window.ben", 27);
  BEN_TRACE_LINE(28);
  return ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(12LL), static_cast<int64_t>(440LL), static_cast<int64_t>(204LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), th.glass_menu, th.separator, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Sheaf"), static_cast<int64_t>(17LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel(ben::String("Version 0.1.0\nScan documents and photos: USB and network scanners (SANE), searchable PDFs (tesseract)."), static_cast<int64_t>(13LL), false, th.fg_secondary), ui__Label(ben::String("github.com/benwbooth/sheaf"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_secondary, ben::String("")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("OK"), static_cast<int64_t>(82LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("sheet:close"))))));
}

El main_window___close_sheet(const SheafTheme& th, int64_t page_count) {
  BEN_TRACE_FN("main_window___close_sheet", "src/main_window.ben", 39);
  BEN_TRACE_LINE(40);
  auto msg = (ben::to_str(page_count) + ben::String(" pages haven't been saved. If you don't save, they're lost."));
  BEN_TRACE_LINE(41);
  if ((page_count == static_cast<int64_t>(1LL))) {
    msg = ben::String("1 page hasn't been saved. If you don't save, it's lost.");
  }
  BEN_TRACE_LINE(43);
  return ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(12LL), static_cast<int64_t>(460LL), static_cast<int64_t>(176LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), th.glass_menu, th.separator, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Save the scanned pages before closing?"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel(msg, static_cast<int64_t>(13LL), false, th.fg_secondary), ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Don't Save"), static_cast<int64_t>(108LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.field, true, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(69LL), static_cast<int64_t>(58LL)), ben::String("close:confirm")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Cancel"), static_cast<int64_t>(82LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.field, true, th.fg, ben::String("sheet:close")), ui__Button(ben::String("Save…"), static_cast<int64_t>(82LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("save:from_close"))))));
}

El main_window___startover_sheet(const SheafTheme& th, int64_t page_count) {
  BEN_TRACE_FN("main_window___startover_sheet", "src/main_window.ben", 55);
  BEN_TRACE_LINE(56);
  auto msg = (ben::String("The ") + ben::to_str(page_count) + ben::String(" scanned pages go away (Undo brings them back)."));
  BEN_TRACE_LINE(57);
  if ((page_count == static_cast<int64_t>(1LL))) {
    msg = ben::String("The 1 scanned page goes away (Undo brings them back).");
  }
  BEN_TRACE_LINE(59);
  return ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(12LL), static_cast<int64_t>(440LL), static_cast<int64_t>(168LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), th.glass_menu, th.separator, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Remove every page?"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel(msg, static_cast<int64_t>(13LL), false, th.fg_secondary), ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Cancel"), static_cast<int64_t>(82LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.field, true, th.fg, ben::String("sheet:close")), ui__Button(ben::String("Remove All"), static_cast<int64_t>(108LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("startover:confirm"))))));
}

El main_window___build_body(const SheafTheme& th, const SheafController& ctl, bool has_dev, bool can_preview, int64_t body_h, int64_t win_w) {
  BEN_TRACE_FN("main_window___build_body", "src/main_window.ben", 70);
  BEN_TRACE_LINE(71);
  ben::Array<El> row_ch;
  BEN_TRACE_LINE(72);
  int64_t sx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(73);
  if (ctl.sidebar_shown) {
    sx = th.sidebar_width;
    row_ch.push_back(device_list__render(th, ctl.scanner.devices, ctl.scanner.device, ctl.scanner.searching));
    row_ch.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), body_h, static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.separator, ben::String(""), {}));
  }
  BEN_TRACE_LINE(77);
  if ((ctl.view_tab == static_cast<int64_t>(0LL))) {
    auto center_w = (((win_w - sx) - th.settings_width) - static_cast<int64_t>(2LL));
    row_ch.push_back(scan_view__render(th, ctl.scanner, has_dev, can_preview, body_h, center_w));
    row_ch.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), body_h, static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.separator, ben::String(""), {}));
    row_ch.push_back(scan_settings__render(th, ctl.scanner, ctl.settings.auto_straighten, ctl.settings.auto_crop, has_dev));
  } else {
    auto center_w = (win_w - sx);
    if (ctl.sidebar_shown) {
      center_w -= static_cast<int64_t>(1LL);
    }
    row_ch.push_back(page_view__render(th, ctl.store.pages, ctl.store.current, ctl.cropping, ctl.crop_x0, ctl.crop_y0, ctl.crop_x1, ctl.crop_y1, body_h, center_w));
  }
  BEN_TRACE_LINE(87);
  return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), true, th.center_bg, ben::String(""), row_ch);
}

El main_window___build_sheet(const SheafTheme& th, const SheafController& ctl, int64_t win_h) {
  BEN_TRACE_FN("main_window___build_sheet", "src/main_window.ben", 89);
  BEN_TRACE_LINE(90);
  auto max_h = (win_h - static_cast<int64_t>(84LL));
  BEN_TRACE_LINE(91);
  if ((max_h < static_cast<int64_t>(220LL))) {
    max_h = static_cast<int64_t>(220LL);
  }
  BEN_TRACE_LINE(93);
  if ((ctl.active_sheet == ben::String("help"))) {
    return help__render(th, static_cast<int64_t>(0LL), ctl.help_search, ctl.sheet_scroll, max_h, ctl.focused_field);
  }
  BEN_TRACE_LINE(95);
  if ((ctl.active_sheet == ben::String("shortcuts"))) {
    return help__render(th, static_cast<int64_t>(1LL), ctl.help_search, ctl.sheet_scroll, max_h, ctl.focused_field);
  }
  BEN_TRACE_LINE(97);
  if ((ctl.active_sheet == ben::String("options"))) {
    return options_sheet__render(th, ctl.scanner.options, ctl.settings.show_advanced, ctl.sheet_scroll, max_h);
  }
  BEN_TRACE_LINE(99);
  if ((ctl.active_sheet == ben::String("save"))) {
    return save_sheet__render(th, ctl.settings, __ben_field_or_len(ctl.store.pages), ctl.save_name, ctl.save_format, ctl.save_ocr, ctl.save_quality, ctl.save_folder, ctl.focused_field);
  }
  BEN_TRACE_LINE(101);
  if ((ctl.active_sheet == ben::String("settings"))) {
    return settings_sheet__render(th, ctl.settings, ctl.sheet_scroll, max_h, ctl.focused_field);
  }
  BEN_TRACE_LINE(103);
  if ((ctl.active_sheet == ben::String("welcome"))) {
    return welcome__render(th, ctl.welcome_step);
  }
  BEN_TRACE_LINE(105);
  if ((ctl.active_sheet == ben::String("about"))) {
    return main_window___about_sheet(th);
  }
  BEN_TRACE_LINE(107);
  if ((ctl.active_sheet == ben::String("close"))) {
    return main_window___close_sheet(th, __ben_field_or_len(ctl.store.pages));
  }
  BEN_TRACE_LINE(109);
  return main_window___startover_sheet(th, __ben_field_or_len(ctl.store.pages));
}

ben::String main_window___dpi_label(int64_t r) {
  BEN_TRACE_FN("main_window___dpi_label", "src/main_window.ben", 111);
  BEN_TRACE_LINE(112);
  if ((r == static_cast<int64_t>(150LL))) {
    return ben::String("150 dpi — screen, email");
  }
  BEN_TRACE_LINE(114);
  if ((r == static_cast<int64_t>(300LL))) {
    return ben::String("300 dpi — documents");
  }
  BEN_TRACE_LINE(116);
  if ((r == static_cast<int64_t>(600LL))) {
    return ben::String("600 dpi — photos, small print");
  }
  BEN_TRACE_LINE(118);
  return (ben::to_str(r) + ben::String(" dpi"));
}

ben::Array<El> main_window___submenu_items(const SheafController& ctl, const ben::String& cat) {
  BEN_TRACE_FN("main_window___submenu_items", "src/main_window.ben", 120);
  BEN_TRACE_LINE(121);
  if ((cat == ben::String("Sheaf"))) {
    return ben::make_arr_or_tup(ui__MenuItem(ben::String("About Sheaf"), ben::String("action:about"), false), ui__MenuSeparator(), ui__MenuItem(ben::String("Settings…  (Ctrl+,)"), ben::String("action:settings"), false), ui__MenuSeparator(), ui__MenuItem(ben::String("Quit Sheaf  (Ctrl+Q)"), ben::String("quit"), false));
  }
  BEN_TRACE_LINE(129);
  if ((cat == ben::String("File"))) {
    return ben::make_arr_or_tup(ui__MenuItem(ben::String("Save…  (Ctrl+S)"), ben::String("action:save"), false), ui__MenuSeparator(), ui__MenuItem(ben::String("Start Over…  (Ctrl+Shift+N)"), ben::String("action:startover"), false), ui__MenuSeparator(), ui__MenuItem(ben::String("Close Window  (Ctrl+W)"), ben::String("action:close"), false));
  }
  BEN_TRACE_LINE(137);
  if ((cat == ben::String("Edit"))) {
    return ben::make_arr_or_tup(ui__MenuItem(ben::String("Undo  (Ctrl+Z)"), ben::String("action:undo"), false), ui__MenuSeparator(), ui__MenuItem(ben::String("Select All Pages  (Ctrl+A)"), ben::String("action:selectall"), false), ui__MenuItem(ben::String("Delete Pages  (Delete)"), ben::String("page:delete"), false));
  }
  BEN_TRACE_LINE(144);
  if ((cat == ben::String("Scanner"))) {
    return ben::make_arr_or_tup(ui__MenuItem(ben::String("Overview"), ben::String("action:overview"), false), ui__MenuItem(ben::String("Scan  (Ctrl+Return)"), ben::String("action:scan"), false), ui__MenuItem(ben::String("Stop  (Esc)"), ben::String("action:stop"), false), ui__MenuSeparator(), ui__MenuItem(ben::String("Select the Document  (Ctrl+D)"), ben::String("action:detect"), false), ui__MenuItem(ben::String("Whole Glass  (Ctrl+Shift+A)"), ben::String("action:wholearea"), false), ui__MenuSeparator(), ui__MenuItem(ben::String("More Options…  (Ctrl+Shift+O)"), ben::String("action:more"), false), ui__MenuItem(ben::String("Look for Scanners Again  (F5)"), ben::String("refresh:scanners"), false));
  }
  BEN_TRACE_LINE(156);
  if ((cat == ben::String("Page"))) {
    return ben::make_arr_or_tup(ui__MenuItem(ben::String("Rotate Left  (Ctrl+L)"), ben::String("page:rotleft"), false), ui__MenuItem(ben::String("Rotate Right  (Ctrl+R)"), ben::String("page:rotright"), false), ui__MenuItem(ben::String("Straighten  (Ctrl+T)"), ben::String("page:straighten"), false), ui__MenuItem(ben::String("Crop to Content  (Ctrl+K)"), ben::String("page:autocrop"), false), ui__MenuSeparator(), ui__MenuItem(ben::String("Move Earlier  (Ctrl+Left)"), ben::String("page:moveup"), false), ui__MenuItem(ben::String("Move Later  (Ctrl+Right)"), ben::String("page:movedown"), false), ui__MenuSeparator(), ui__MenuItem(ben::String("Look at the Page  (Ctrl+2)"), ben::String("tab:pages"), false), ui__MenuItem(ben::String("Back to the Scanner  (Ctrl+1)"), ben::String("tab:scanner"), false));
  }
  BEN_TRACE_LINE(169);
  if ((cat == ben::String("View"))) {
    return [&]() { auto _v0 = ui__MenuItem(ben::String("Scanner List  (Ctrl+Alt+S)"), ben::String("toggle:sidebar"), ctl.sidebar_shown); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  }
  BEN_TRACE_LINE(173);
  if ((cat == ben::String("Help"))) {
    return ben::make_arr_or_tup(ui__MenuItem(ben::String("Sheaf Help  (F1)"), ben::String("action:help"), false), ui__MenuItem(ben::String("Keyboard Shortcuts  (Ctrl+/)"), ben::String("action:shortcutlist"), false), ui__MenuItem(ben::String("Welcome Tour"), ben::String("action:welcome"), false));
  }
  BEN_TRACE_LINE(179);
  return {};
}

int64_t main_window___submenu_y_off(const ben::String& cat) {
  BEN_TRACE_FN("main_window___submenu_y_off", "src/main_window.ben", 181);
  BEN_TRACE_LINE(182);
  if ((cat == ben::String("File"))) {
    return static_cast<int64_t>(32LL);
  }
  BEN_TRACE_LINE(184);
  if ((cat == ben::String("Edit"))) {
    return static_cast<int64_t>(62LL);
  }
  BEN_TRACE_LINE(186);
  if ((cat == ben::String("Scanner"))) {
    return static_cast<int64_t>(92LL);
  }
  BEN_TRACE_LINE(188);
  if ((cat == ben::String("Page"))) {
    return static_cast<int64_t>(122LL);
  }
  BEN_TRACE_LINE(190);
  if ((cat == ben::String("View"))) {
    return static_cast<int64_t>(152LL);
  }
  BEN_TRACE_LINE(192);
  if ((cat == ben::String("Help"))) {
    return static_cast<int64_t>(182LL);
  }
  BEN_TRACE_LINE(194);
  return static_cast<int64_t>(0LL);
}

ben::Array<El> main_window___build_menu(const SheafTheme& th, const SheafController& ctl, int64_t win_w, int64_t win_h) {
  BEN_TRACE_FN("main_window___build_menu", "src/main_window.ben", 196);
  BEN_TRACE_LINE(197);
  if ((ctl.open_menu == ben::String("app"))) {
    ben::Array<El> menus = [&]() { auto _v0 = ui__Menu((win_w - static_cast<int64_t>(300LL)), (th.toolbar_height + static_cast<int64_t>(4LL)), static_cast<int64_t>(180LL), ben::String("menu:close"), ben::make_arr_or_tup(ui__MenuItem(ben::String("Sheaf   ▸"), ben::String("menu:cat:Sheaf"), false), ui__MenuItem(ben::String("File   ▸"), ben::String("menu:cat:File"), false), ui__MenuItem(ben::String("Edit   ▸"), ben::String("menu:cat:Edit"), false), ui__MenuItem(ben::String("Scanner   ▸"), ben::String("menu:cat:Scanner"), false), ui__MenuItem(ben::String("Page   ▸"), ben::String("menu:cat:Page"), false), ui__MenuItem(ben::String("View   ▸"), ben::String("menu:cat:View"), false), ui__MenuItem(ben::String("Help   ▸"), ben::String("menu:cat:Help"), false))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
    if ((!ctl.open_submenu.empty())) {
      auto sub_items = main_window___submenu_items(ctl, ctl.open_submenu);
      if ((!sub_items.empty())) {
        auto sy = ((th.toolbar_height + static_cast<int64_t>(4LL)) + main_window___submenu_y_off(ctl.open_submenu));
        menus.push_back(ui__Menu((win_w - static_cast<int64_t>(554LL)), sy, static_cast<int64_t>(248LL), ben::String("menu:close"), sub_items));
      }
    }
    return menus;
  }
  BEN_TRACE_LINE(216);
  if ((ctl.open_menu == ben::String("source"))) {
    ben::Array<El> ch;
    { auto __ben_iter = ScannerSession__avail_sources(ctl.scanner);
    for (const auto& s : __ben_iter) {
      ch.push_back(ui__MenuItem(s, (ben::String("set:source:") + ben::to_str(s)), (ctl.scanner.source_val == s)));
    } }
    if (ch.empty()) {
      ch.push_back(ui__MenuItem(ben::String("Flatbed (glass)"), ben::String("set:source:Flatbed (glass)"), (ctl.scanner.source_val == ben::String("Flatbed (glass)"))));
    }
    return [&]() { auto _v0 = ui__Menu((win_w - static_cast<int64_t>(290LL)), (th.toolbar_height + static_cast<int64_t>(76LL)), static_cast<int64_t>(276LL), ben::String("menu:close"), ch); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  }
  BEN_TRACE_LINE(224);
  if ((ctl.open_menu == ben::String("mode"))) {
    ben::Array<El> ch;
    { auto __ben_iter = ScannerSession__avail_modes(ctl.scanner);
    for (const auto& m : __ben_iter) {
      ch.push_back(ui__MenuItem(m, (ben::String("set:mode:") + ben::to_str(m)), (ctl.scanner.mode_val == m)));
    } }
    if (ch.empty()) {
      ch.push_back(ui__MenuItem(ben::String("Colour"), ben::String("set:mode:Colour"), (ctl.scanner.mode_val == ben::String("Colour"))));
    }
    return [&]() { auto _v0 = ui__Menu((win_w - static_cast<int64_t>(290LL)), (th.toolbar_height + static_cast<int64_t>(132LL)), static_cast<int64_t>(276LL), ben::String("menu:close"), ch); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  }
  BEN_TRACE_LINE(232);
  if ((ctl.open_menu == ben::String("resolution"))) {
    ben::Array<El> ch;
    { auto __ben_iter = ScannerSession__avail_resolutions(ctl.scanner);
    for (const auto& r : __ben_iter) {
      auto lbl = main_window___dpi_label(r);
      ch.push_back(ui__MenuItem(lbl, (ben::String("set:resolution:") + ben::to_str(r) + ben::String(" dpi")), (ctl.scanner.dpi_val == r)));
    } }
    return [&]() { auto _v0 = ui__Menu((win_w - static_cast<int64_t>(290LL)), (th.toolbar_height + static_cast<int64_t>(188LL)), static_cast<int64_t>(276LL), ben::String("menu:close"), ch); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  }
  BEN_TRACE_LINE(239);
  if ((ctl.open_menu == ben::String("size"))) {
    ben::Array<El> sch;
    { auto __ben_iter = ScannerSession__avail_sizes(ctl.scanner);
    for (const auto& sz : __ben_iter) {
      sch.push_back(ui__MenuItem(sz, (ben::String("set:size:") + ben::to_str(sz)), (ctl.scanner.size_val == sz)));
    } }
    return [&]() { auto _v0 = ui__Menu((win_w - static_cast<int64_t>(290LL)), (th.toolbar_height + static_cast<int64_t>(244LL)), static_cast<int64_t>(276LL), ben::String("menu:close"), sch); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  }
  BEN_TRACE_LINE(245);
  if (ben::str_starts_with(ctl.open_menu, ben::String("opt:"))) {
    auto oname = ben::ben_slice(ctl.open_menu, static_cast<int64_t>(4LL), static_cast<int64_t>(ctl.open_menu.size()));
    ben::Array<El> ch;
    { auto __ben_iter = ctl.scanner.options;
    for (const auto& o : __ben_iter) {
      if ((o.name == oname)) {
        { auto __ben_iter = o.choices;
        for (const auto& c : __ben_iter) {
          ch.push_back(ui__MenuItem(c, (ben::String("opt:set:") + ben::to_str(o.name) + ben::String(":") + ben::to_str(c)), (o.value == c)));
        } }
      }
    } }
    if ((!ch.empty())) {
      auto mx = ((win_w / static_cast<int64_t>(2LL)) - static_cast<int64_t>(10LL));
      auto my = ((win_h / static_cast<int64_t>(2LL)) - static_cast<int64_t>(80LL));
      return [&]() { auto _v0 = ui__Menu(mx, my, static_cast<int64_t>(260LL), ben::String("menu:close"), ch); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
    }
  }
  BEN_TRACE_LINE(256);
  return {};
}

UiTree main_window__render(const SheafController& ctl, int64_t win_w, int64_t win_h) {
  BEN_TRACE_FN("main_window__render", "src/main_window.ben", 258);
  BEN_TRACE_LINE(259);
  auto mode = ctl.settings.appearance;
  BEN_TRACE_LINE(260);
  if ((mode.empty() || (mode == ben::String("auto")))) {
    mode = desktop__hearth_mode();
  }
  BEN_TRACE_LINE(262);
  auto th = theme__for_mode(mode);
  BEN_TRACE_LINE(263);
  auto title_txt = ben::String("Sheaf");
  BEN_TRACE_LINE(264);
  if ((!ctl.scanner.device_label.empty())) {
    title_txt = ctl.scanner.device_label;
  }
  BEN_TRACE_LINE(266);
  auto p_lbl = ben::String("Pages");
  BEN_TRACE_LINE(267);
  if ((!ctl.store.pages.empty())) {
    p_lbl = (ben::String("Pages (") + ben::to_str(__ben_field_or_len(ctl.store.pages)) + ben::String(")"));
  }
  BEN_TRACE_LINE(269);
  auto has_dev = (!ctl.scanner.device.empty());
  BEN_TRACE_LINE(270);
  auto has_pages = (!ctl.store.pages.empty());
  BEN_TRACE_LINE(271);
  auto can_preview = (!ScannerSession__is_feeder(ctl.scanner));
  BEN_TRACE_LINE(272);
  auto body_h = (((win_h - th.toolbar_height) - th.tray_height) - static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(274);
  auto sb_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(275);
  if (ctl.sidebar_shown) {
    sb_bg = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(32LL));
    if ((!th.dark)) {
      sb_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL));
    }
  }
  BEN_TRACE_LINE(280);
  auto ov_act = ben::String("action:overview");
  BEN_TRACE_LINE(281);
  auto ov_fg = th.fg;
  BEN_TRACE_LINE(282);
  if ((!(has_dev && can_preview))) {
    ov_act = ben::String("");
    ov_fg = th.fg_muted;
  }
  BEN_TRACE_LINE(285);
  auto overview_el = ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(98LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(7LL), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ov_act, [&]() { auto _v0 = ui__Row(static_cast<int64_t>(5LL), static_cast<int64_t>(5LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Icon(ben::String("zoom-fit-best|view-preview"), static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), ov_fg, ben::String("")), ui__Label(ben::String("Overview"), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ov_fg, ben::String("")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(292);
  auto toolbar_el = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(10LL), th.toolbar_height, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.window, ben::String("window:drag"), ben::make_arr_or_tup(ui__Button(ben::String("@icon:sidebar"), static_cast<int64_t>(32LL), static_cast<int64_t>(30LL), static_cast<int64_t>(7LL), static_cast<int64_t>(7LL), static_cast<int64_t>(0LL), true, false, true, true, sb_bg, true, th.fg, ben::String("toggle:sidebar")), ui__Column(static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(220LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(title_txt, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(ben::RsValue::field_or_status(ctl.scanner), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_secondary, ben::String("")))), ui__Spacer(static_cast<int64_t>(1LL)), segmented__render(th, ben::String("Scanner"), p_lbl, ctl.view_tab, ben::String("tab:scanner"), ben::String("tab:pages")), ui__Spacer(static_cast<int64_t>(1LL)), ben::move(overview_el), ui__Button(ben::String("Scan"), static_cast<int64_t>(72LL), static_cast<int64_t>(30LL), static_cast<int64_t>(12LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), true, true, has_dev, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("action:scan")), ui__Button(ben::String("Save…"), static_cast<int64_t>(76LL), static_cast<int64_t>(30LL), static_cast<int64_t>(12LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), true, false, has_pages, true, th.field, true, th.fg, ben::String("action:save")), ui__Button(ben::String("@icon:application-menu|open-menu"), static_cast<int64_t>(28LL), static_cast<int64_t>(30LL), static_cast<int64_t>(6LL), static_cast<int64_t>(7LL), static_cast<int64_t>(0LL), true, false, true, true, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), true, th.fg, ben::String("menu:toggle_app")), ui__Button(ben::String("@icon:help-contents|help-about"), static_cast<int64_t>(30LL), static_cast<int64_t>(30LL), static_cast<int64_t>(6LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), true, false, true, true, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), true, th.fg, ben::String("action:help")), ui__ChromeButtons()));
  BEN_TRACE_LINE(309);
  ben::Array<El> root_ch = ben::make_arr_or_tup(ben::move(toolbar_el), ui__Divider(), main_window___build_body(th, ctl, has_dev, can_preview, body_h, win_w), ui__Divider(), page_tray__render(th, ctl.store.pages, ctl.store.current));
  BEN_TRACE_LINE(317);
  if (ctl.active_sheet.empty()) {
    if ((((ctl.view_tab == static_cast<int64_t>(0LL)) && (!ctl.scanner.preview_path.empty())) && ctl.scanner.area_set)) {
      auto gr = scan_view__platen_rect(ctl.scanner, ctl.sidebar_shown, th.toolbar_height, th.sidebar_width, th.settings_width, win_w, win_h, th.tray_height);
      { auto __ben_iter = selection_box__overlay_popups(th, gr.x, gr.y, gr.w, gr.h, ctl.scanner.area_x0, ctl.scanner.area_y0, ctl.scanner.area_x1, ctl.scanner.area_y1, ben::String("selbox"));
      for (const auto& sp : __ben_iter) {
        root_ch.push_back(sp);
      } }
    } else {
      if (((((ctl.view_tab == static_cast<int64_t>(1LL)) && ctl.cropping) && (ctl.store.current >= static_cast<int64_t>(0LL))) && (ctl.store.current < __ben_field_or_len(ctl.store.pages)))) {
        auto pr = page_view__image_rect(ctl.store.pages[ctl.store.current], ctl.sidebar_shown, th.toolbar_height, th.sidebar_width, win_w, win_h, th.tray_height);
        { auto __ben_iter = selection_box__overlay_popups(th, pr.x, pr.y, pr.w, pr.h, ctl.crop_x0, ctl.crop_y0, ctl.crop_x1, ctl.crop_y1, ben::String("pagecrop"));
        for (const auto& sp : __ben_iter) {
          root_ch.push_back(sp);
        } }
      }
    }
    { auto __ben_iter = page_tray__hover_popups(th, ctl.store.pages, ctl.hover_action, win_h);
    for (const auto& hp : __ben_iter) {
      root_ch.push_back(hp);
    } }
  }
  BEN_TRACE_LINE(329);
  if (((!ctl.tooltip_text.empty()) && ctl.active_sheet.empty())) {
    int64_t tip_w = static_cast<int64_t>(340LL);
    root_ch.push_back(ui__Popup(((win_w - tip_w) / static_cast<int64_t>(2LL)), (th.toolbar_height + static_cast<int64_t>(6LL)), tip_w, ben::String(""), [&]() { auto _v0 = main_window__GTip(th, ctl.tooltip_text); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(335);
  if ((!ctl.toast_msg.empty())) {
    int64_t tw = static_cast<int64_t>(420LL);
    if ((!ctl.toast_file.empty())) {
      tw = static_cast<int64_t>(540LL);
    }
    root_ch.push_back(ui__Popup(((win_w - tw) / static_cast<int64_t>(2LL)), ((win_h - th.tray_height) - static_cast<int64_t>(58LL)), tw, ben::String(""), [&]() { auto _v0 = toast__render(th, ctl.toast_msg, ctl.toast_error, ctl.toast_file); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(343);
  if ((!ctl.active_sheet.empty())) {
    auto sheet_card = main_window___build_sheet(th, ctl, win_h);
    root_ch.push_back(ui__Popup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), win_w, ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), win_h, win_w, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(140LL)), ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ben::move(sheet_card), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Spacer(static_cast<int64_t>(1LL)))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(358);
  { auto __ben_iter = main_window___build_menu(th, ctl, win_w, win_h);
  for (const auto& m_el : __ben_iter) {
    root_ch.push_back(m_el);
  } }
  BEN_TRACE_LINE(363);
  auto root = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.window, root_ch);
  BEN_TRACE_LINE(364);
  auto ui_th = ui__hearth_dark();
  BEN_TRACE_LINE(365);
  if ((!th.dark)) {
    ui_th = ui__hearth_light();
  }
  BEN_TRACE_LINE(367);
  return ui__build_themed(root, ui_th, win_w, win_h);
}

