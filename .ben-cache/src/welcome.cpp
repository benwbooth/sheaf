#include "ben_common.hpp"

El welcome__render(const SheafTheme& th, int64_t step) {
  BEN_TRACE_FN("welcome__render", "src/welcome.ben", 6);
  BEN_TRACE_LINE(7);
  auto icon_name = ben::String("scanner|printer");
  BEN_TRACE_LINE(8);
  auto title_s = ben::String("Welcome to Sheaf");
  BEN_TRACE_LINE(9);
  auto body_s = ben::String("Sheaf scans documents and photos from your scanner, USB or network, and saves them as PDFs or pictures.");
  BEN_TRACE_LINE(10);
  if ((step == static_cast<int64_t>(1LL))) {
    icon_name = ben::String("zoom-fit-best|view-preview");
    title_s = ben::String("1. Look, then choose");
    body_s = ben::String("Pick your scanner on the left. Put a page on the glass and click Overview for a quick look, then drag a box around what you want.");
  } else {
    if ((step == static_cast<int64_t>(2LL))) {
      icon_name = ben::String("document-scan|scanner|printer");
      title_s = ben::String("2. Scan");
      body_s = ben::String("Choose the kind of picture and the resolution on the right and click Scan. Scan as many pages as you like; with a document feeder, Scan does them all.");
    } else {
      if ((step == static_cast<int64_t>(3LL))) {
        icon_name = ben::String("document-save");
        title_s = ben::String("3. Fix and save");
        body_s = ben::String("Drag pages in the tray to reorder them; hover for rotate and delete. Then Save… makes one PDF (searchable if you like) or a picture per page.");
      }
    }
  }
  BEN_TRACE_LINE(23);
  ben::Array<El> btn_ch;
  BEN_TRACE_LINE(24);
  if ((step < static_cast<int64_t>(3LL))) {
    btn_ch.push_back(ui__Button(ben::String("Skip"), static_cast<int64_t>(76LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.field, true, th.fg, ben::String("welcome:skip")));
  }
  BEN_TRACE_LINE(26);
  btn_ch.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(27);
  if ((step > static_cast<int64_t>(0LL))) {
    btn_ch.push_back(ui__Button(ben::String("Back"), static_cast<int64_t>(76LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, false, true, true, th.field, true, th.fg, ben::String("welcome:back")));
  }
  BEN_TRACE_LINE(29);
  auto next_lbl = ben::String("Next");
  BEN_TRACE_LINE(30);
  int64_t next_w = static_cast<int64_t>(78LL);
  BEN_TRACE_LINE(31);
  if ((step >= static_cast<int64_t>(3LL))) {
    next_lbl = ben::String("Start Scanning");
    next_w = static_cast<int64_t>(122LL);
  }
  BEN_TRACE_LINE(34);
  btn_ch.push_back(ui__Button(next_lbl, next_w, static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("welcome:next")));
  BEN_TRACE_LINE(36);
  return ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(14LL), static_cast<int64_t>(440LL), static_cast<int64_t>(256LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), th.glass_menu, th.separator, ben::String(""), ben::make_arr_or_tup(ui__Label(title_s, static_cast<int64_t>(17LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(74LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Icon(icon_name, static_cast<int64_t>(56LL), static_cast<int64_t>(56LL), th.accent, ben::String("")), ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__WrapLabel(body_s, static_cast<int64_t>(13LL), false, th.fg), ui__Spacer(static_cast<int64_t>(1LL)))))), ui__WrapLabel(ben::String("Help is always in the Help menu (F1); hover over anything to see what it does."), static_cast<int64_t>(11LL), false, th.fg_secondary), ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), btn_ch)));
}

