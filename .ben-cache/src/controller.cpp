#include "ben_common.hpp"

ben::String controller___pad2(int64_t n) {
  BEN_TRACE_FN("controller___pad2", "src/controller.ben", 56);
  BEN_TRACE_LINE(57);
  if ((n < static_cast<int64_t>(10LL))) {
    return (ben::String("0") + ben::to_str(n));
  }
  BEN_TRACE_LINE(59);
  return ben::to_str(n);
}

ben::String controller__format_suggested_name(const ben::String& pattern) {
  BEN_TRACE_FN("controller__format_suggested_name", "src/controller.ben", 61);
  BEN_TRACE_LINE(62);
  auto date_s = ben::String("2026-12-12");
  BEN_TRACE_LINE(63);
  auto time_s = ben::String("12.00.00");
  BEN_TRACE_LINE(64);
  {
    auto libc = ben::ffi_dlopen(ben::String(""));
    auto fn_time = ben::ffi_dlsym(libc, ben::String("time"));
    auto fn_local = ben::ffi_dlsym(libc, ben::String("localtime_r"));
    if (((fn_time != static_cast<int64_t>(0LL)) && (fn_local != static_cast<int64_t>(0LL)))) {
      auto tp = ben::ffi_alloc(static_cast<int64_t>(8LL));
      auto tm = ben::ffi_alloc(static_cast<int64_t>(64LL));
      ben::ffi_memset(tp, static_cast<int64_t>(0LL), static_cast<int64_t>(8LL));
      ben::ffi_memset(tm, static_cast<int64_t>(0LL), static_cast<int64_t>(64LL));
      (void)(ben::ffi_call1(fn_time, tp));
      (void)(ben::ffi_call2(fn_local, tp, tm));
      auto sec = ben::ffi_read_i32(tm, static_cast<int64_t>(0LL));
      auto min = ben::ffi_read_i32(tm, static_cast<int64_t>(4LL));
      auto hr = ben::ffi_read_i32(tm, static_cast<int64_t>(8LL));
      auto mday = ben::ffi_read_i32(tm, static_cast<int64_t>(12LL));
      auto mon = (ben::ffi_read_i32(tm, static_cast<int64_t>(16LL)) + static_cast<int64_t>(1LL));
      auto yr = (ben::ffi_read_i32(tm, static_cast<int64_t>(20LL)) + static_cast<int64_t>(1900LL));
      if ((((((yr >= static_cast<int64_t>(2000LL)) && (mon >= static_cast<int64_t>(1LL))) && (mon <= static_cast<int64_t>(12LL))) && (mday >= static_cast<int64_t>(1LL))) && (mday <= static_cast<int64_t>(31LL)))) {
        date_s = (ben::to_str(yr) + ben::String("-") + ben::to_str(controller___pad2(mon)) + ben::String("-") + ben::to_str(controller___pad2(mday)));
        time_s = (ben::to_str(controller___pad2(hr)) + ben::String(".") + ben::to_str(controller___pad2(min)) + ben::String(".") + ben::to_str(controller___pad2(sec)));
      }
      ben::ffi_free(tm);
      ben::ffi_free(tp);
    }
  }
  BEN_TRACE_LINE(86);
  auto pat = pattern;
  BEN_TRACE_LINE(87);
  if (pat.empty()) {
    pat = ben::String("Scan {date} at {time}");
  }
  BEN_TRACE_LINE(89);
  auto out = string__replace(pat, ben::make_arr_or_tup(ben::String("{date}"), ben::move(date_s)));
  BEN_TRACE_LINE(90);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("{time}"), ben::move(time_s)));
  BEN_TRACE_LINE(91);
  return out;
}

ben::String controller___basename(const ben::String& p) {
  BEN_TRACE_FN("controller___basename", "src/controller.ben", 93);
  BEN_TRACE_LINE(94);
  if (p.empty()) {
    return ben::String("");
  }
  BEN_TRACE_LINE(96);
  auto parts = ben::str_split(p, ben::String("/"));
  BEN_TRACE_LINE(97);
  if (parts.empty()) {
    return p;
  }
  BEN_TRACE_LINE(99);
  return parts[(__ben_field_or_len(parts) - static_cast<int64_t>(1LL))];
}

SheafController controller___make_ctl(const Settings& cfg, const ScannerSession& sc, const PageStore& st) {
  BEN_TRACE_FN("controller___make_ctl", "src/controller.ben", 101);
  BEN_TRACE_LINE(102);
  auto fmt = cfg.format;
  BEN_TRACE_LINE(103);
  if (fmt.empty()) {
    fmt = ben::String("pdf");
  }
  BEN_TRACE_LINE(105);
  auto q = cfg.jpeg_quality;
  BEN_TRACE_LINE(106);
  if (((q < static_cast<int64_t>(30LL)) || (q > static_cast<int64_t>(100LL)))) {
    q = static_cast<int64_t>(85LL);
  }
  BEN_TRACE_LINE(108);
  auto fld = cfg.save_folder;
  BEN_TRACE_LINE(109);
  if (fld.empty()) {
    fld = settings__user_dir(ben::String("DOCUMENTS"));
  }
  BEN_TRACE_LINE(111);
  return SheafController{cfg, sc, st, true, static_cast<int64_t>(0LL), ben::String(""), ben::String(""), ben::String(""), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ben::String(""), static_cast<int64_t>(0LL), ben::String(""), ben::String(""), false, ben::String(""), static_cast<int64_t>(0LL), false, false, false, false, 0.1, 0.1, 0.9, 0.9, ben::String(""), ben::String(""), 0.0, 0.0, 0.0, 0.0, 1.0, 1.0, controller__format_suggested_name(cfg.name_pattern), ben::move(fmt), cfg.ocr, ben::move(q), ben::move(fld), ben::String("")};
}

SheafController controller__new_fast() {
  BEN_TRACE_FN("controller__new_fast", "src/controller.ben", 152);
  BEN_TRACE_LINE(153);
  auto cfg = settings__settings_load();
  BEN_TRACE_LINE(154);
  auto sc = scanner__new_empty();
  BEN_TRACE_LINE(155);
  auto st = pages__page_store_new();
  BEN_TRACE_LINE(156);
  return controller___make_ctl(cfg, sc, st);
}

SheafController controller__new() {
  BEN_TRACE_FN("controller__new", "src/controller.ben", 158);
  BEN_TRACE_LINE(159);
  auto cfg = settings__settings_load();
  BEN_TRACE_LINE(160);
  auto sc = scanner__new();
  BEN_TRACE_LINE(161);
  if (((!cfg.last_device.empty()) && sc.device.empty())) {
    { auto __ben_iter = sc.devices;
    for (const auto& d : __ben_iter) {
      if ((d.name == cfg.last_device)) {
        ScannerSession__open_device(sc, d.name);
        break;
      }
    } }
  }
  BEN_TRACE_LINE(166);
  auto st = pages__page_store_new();
  BEN_TRACE_LINE(167);
  return controller___make_ctl(cfg, sc, st);
}

