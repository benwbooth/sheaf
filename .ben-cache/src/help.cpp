#include "ben_common.hpp"

El help___topic_row(const SheafTheme& th, const ben::String& title, const ben::String& body) {
  BEN_TRACE_FN("help___topic_row", "src/help.ben", 7);
  BEN_TRACE_LINE(8);
  return ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(title, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__WrapLabel(body, static_cast<int64_t>(12LL), false, th.fg_secondary)));
}

El help___key_row(const SheafTheme& th, const ben::String& act_txt, const ben::String& keys_txt) {
  BEN_TRACE_FN("help___key_row", "src/help.ben", 13);
  BEN_TRACE_LINE(14);
  return ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(act_txt, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Label(keys_txt, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(164LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.fg_secondary, ben::String("")), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), {})));
}

bool help___matches(const ben::String& query, const ben::String& text) {
  BEN_TRACE_FN("help___matches", "src/help.ben", 20);
  BEN_TRACE_LINE(21);
  auto q = query.trim().to_lower();
  BEN_TRACE_LINE(22);
  if (q.empty()) {
    return true;
  }
  BEN_TRACE_LINE(24);
  return ben::contains_any(text.to_lower(), q);
}

El help__render(const SheafTheme& th, int64_t tab_idx, const ben::String& search_q, int64_t scroll_y, int64_t max_h, const ben::String& focused_field) {
  BEN_TRACE_FN("help__render", "src/help.ben", 26);
  BEN_TRACE_LINE(27);
  ben::Array<El> list_ch;
  BEN_TRACE_LINE(28);
  if ((tab_idx == static_cast<int64_t>(1LL))) {
    auto shortcuts = ben::make_arr_or_tup(ben::make_arr_or_tup(ben::String("Overview (a quick look at what's on the glass)"), ben::String("Ctrl+Shift+P")), ben::make_arr_or_tup(ben::String("Scan"), ben::String("Ctrl+Return")), ben::make_arr_or_tup(ben::String("Stop scanning"), ben::String("Esc")), ben::make_arr_or_tup(ben::String("Scan the whole glass (clear the selection)"), ben::String("Ctrl+Shift+A")), ben::make_arr_or_tup(ben::String("Select the document found on the overview"), ben::String("Ctrl+D")), ben::make_arr_or_tup(ben::String("More scanner options"), ben::String("Ctrl+Shift+O")), ben::make_arr_or_tup(ben::String("Look for scanners again"), ben::String("F5")), ben::make_arr_or_tup(ben::String("Rotate left"), ben::String("Ctrl+L")), ben::make_arr_or_tup(ben::String("Rotate right"), ben::String("Ctrl+R")), ben::make_arr_or_tup(ben::String("Straighten (fix a tilted page)"), ben::String("Ctrl+T")), ben::make_arr_or_tup(ben::String("Crop to the content"), ben::String("Ctrl+K")), ben::make_arr_or_tup(ben::String("Crop by hand (drag a box, then Crop)"), ben::String("Ctrl+Shift+K")), ben::make_arr_or_tup(ben::String("Move page earlier"), ben::String("Ctrl+Left")), ben::make_arr_or_tup(ben::String("Move page later"), ben::String("Ctrl+Right")), ben::make_arr_or_tup(ben::String("Delete the selected pages"), ben::String("Delete  or  Backspace")), ben::make_arr_or_tup(ben::String("Select all pages"), ben::String("Ctrl+A")), ben::make_arr_or_tup(ben::String("Look at a page up close"), ben::String("Return")), ben::make_arr_or_tup(ben::String("Previous / next page"), ben::String("Left  or  Right")), ben::make_arr_or_tup(ben::String("Back to the scanner"), ben::String("Ctrl+1")), ben::make_arr_or_tup(ben::String("Show the selected page"), ben::String("Ctrl+2")), ben::make_arr_or_tup(ben::String("Undo"), ben::String("Ctrl+Z")), ben::make_arr_or_tup(ben::String("Save…"), ben::String("Ctrl+S")), ben::make_arr_or_tup(ben::String("Start over (remove every page)"), ben::String("Ctrl+Shift+N")), ben::make_arr_or_tup(ben::String("Settings"), ben::String("Ctrl+,")), ben::make_arr_or_tup(ben::String("Show or hide the scanner list"), ben::String("Ctrl+Alt+S")), ben::make_arr_or_tup(ben::String("Close the window"), ben::String("Ctrl+W")), ben::make_arr_or_tup(ben::String("Quit"), ben::String("Ctrl+Q")), ben::make_arr_or_tup(ben::String("Sheaf Help"), ben::String("F1")), ben::make_arr_or_tup(ben::String("Keyboard shortcuts"), ben::String("Ctrl+/")));
    { auto __ben_iter = shortcuts;
    for (const auto& s : __ben_iter) {
      if ((help___matches(search_q, ben::get_idx<0>(s)) || help___matches(search_q, ben::get_idx<1>(s)))) {
        list_ch.push_back(help___key_row(th, ben::get_idx<0>(s), ben::get_idx<1>(s)));
      }
    } }
  } else {
    auto topics = ben::make_arr_or_tup(ben::make_arr_or_tup(ben::String("Scanning a page"), ben::String("1. Pick your scanner in the list on the left.  2. Put the page face down on the glass and click Overview: a quick, rough scan shows what's there.  3. Drag a box over the part you want (or leave it, to scan the whole glass).  4. Choose the kind of picture and the resolution on the right, then click Scan.")), ben::make_arr_or_tup(ben::String("Scanning many pages with the document feeder"), ben::String("If your scanner has a document feeder (ADF), choose it under Source on the right, put the pages in the feeder and click Scan. Sheaf scans every page until the feeder is empty. To scan both sides of each sheet, choose Duplex or turn on Both Sides when your scanner has it.")), ben::make_arr_or_tup(ben::String("Choosing a resolution"), ben::String("Resolution is how many dots per inch (dpi) are scanned. 150 dpi: fine for reading on screen and emailing. 300 dpi: the usual choice for documents and text recognition. 600 dpi or more: photos you want to enlarge or print, small print.")), ben::make_arr_or_tup(ben::String("Kind of picture (colour, gray, text)"), ben::String("Colour keeps colours (photos, coloured forms). Gray is black and white with shades in between (most letters and receipts). Text (line art) is pure black and white: smallest files, crisp text.")), ben::make_arr_or_tup(ben::String("Selecting part of the glass"), ben::String("On the overview, drag to draw a box around what you want. Drag inside the box to move it, or drag its corners and edges to change its size. Select Document draws the box around the document found on the overview. Whole Glass clears the box.")), ben::make_arr_or_tup(ben::String("Fixing pages: rotate, straighten, crop"), ben::String("Hover over a page in the tray for quick rotate and delete buttons, or select it and use the Page menu. Straighten turns a crooked page level. Crop to Content trims empty borders. Crop by Hand lets you draw a box. Every change can be undone with Undo (Ctrl+Z).")), ben::make_arr_or_tup(ben::String("Putting pages in order"), ben::String("Drag or use Move Earlier / Move Later (Ctrl+Left / Ctrl+Right) in the Page menu. Delete removes selected pages (Delete).")), ben::make_arr_or_tup(ben::String("Saving"), ben::String("Click Save… (Ctrl+S). Give the file a name, choose a folder and format (PDF keeps every page in one document with optional Searchable Text; PNG saves full-quality pictures; JPEG saves smaller pictures).")), ben::make_arr_or_tup(ben::String("Searchable text (OCR)"), ben::String("When you save a PDF with Searchable Text, Sheaf reads the words on each page with tesseract and puts them invisibly over the picture so you can search and copy text. Works best at 300 dpi.")), ben::make_arr_or_tup(ben::String("My scanner isn't in the list"), ben::String("Make sure it's turned on and connected by USB or on the same network (AirScan/eSCL), then click ↻ (or press F5) to look again.")), ben::make_arr_or_tup(ben::String("The scanner is busy or doesn't answer"), ben::String("Only one app can use a scanner at a time: close other scanning apps. If a scan stopped half way, power-cycle the scanner and select it again.")), ben::make_arr_or_tup(ben::String("More scanner options"), ben::String("Scanner > More Options shows everything your scanner can be set to (brightness, contrast, sharpness, bit depth, test picture…). Sheaf remembers your choices for each scanner.")));
    { auto __ben_iter = topics;
    for (const auto& tp : __ben_iter) {
      if ((help___matches(search_q, ben::get_idx<0>(tp)) || help___matches(search_q, ben::get_idx<1>(tp)))) {
        list_ch.push_back(help___topic_row(th, ben::get_idx<0>(tp), ben::get_idx<1>(tp)));
      }
    } }
  }
  BEN_TRACE_LINE(82);
  if (list_ch.empty()) {
    list_ch.push_back(ui__Label((ben::String("Nothing matches “") + ben::to_str(search_q) + ben::String("”.")), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg_secondary, ben::String("")));
  }
  BEN_TRACE_LINE(85);
  auto seg_bg = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(20LL));
  BEN_TRACE_LINE(86);
  auto seg_active = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(48LL));
  BEN_TRACE_LINE(87);
  if ((!th.dark)) {
    seg_bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
    seg_active = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
  }
  BEN_TRACE_LINE(90);
  auto bg0 = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(91);
  auto bg1 = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(92);
  auto fg0 = th.fg_secondary;
  BEN_TRACE_LINE(93);
  auto fg1 = th.fg_secondary;
  BEN_TRACE_LINE(94);
  if ((tab_idx == static_cast<int64_t>(0LL))) {
    bg0 = ben::move(seg_active);
    fg0 = th.fg;
  } else {
    bg1 = ben::move(seg_active);
    fg1 = th.fg;
  }
  BEN_TRACE_LINE(101);
  int64_t card_h = static_cast<int64_t>(580LL);
  BEN_TRACE_LINE(102);
  if ((max_h < card_h)) {
    card_h = max_h;
  }
  BEN_TRACE_LINE(104);
  return ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(12LL), static_cast<int64_t>(680LL), card_h, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), th.glass_menu, th.separator, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Sheaf Help"), static_cast<int64_t>(17LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.fg, ben::String("")), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Card(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), seg_bg, ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)), ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Help"), static_cast<int64_t>(76LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), (tab_idx == static_cast<int64_t>(0LL)), false, true, true, bg0, true, fg0, ben::String("action:help")), ui__Button(ben::String("Keyboard Shortcuts"), static_cast<int64_t>(158LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), (tab_idx == static_cast<int64_t>(1LL)), false, true, true, bg1, true, fg1, ben::String("action:shortcutlist")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__TextField(search_q, ben::String("Search help"), (focused_field == ben::String("help_search")), static_cast<int64_t>(386LL), ben::String("field:help_search"), ben::String(""), static_cast<int64_t>(0LL)))), ui__Scroll(scroll_y, static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), static_cast<int64_t>(1LL), list_ch), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Done"), static_cast<int64_t>(88LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("sheet:close"))))));
}

