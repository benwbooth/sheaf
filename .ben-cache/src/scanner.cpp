#include "ben_common.hpp"

ScannerSession scanner__make_default_session(bool searching_in, const ben::String& status_in, const ben::Array<DeviceInfo>& devs_in, const ben::Array<SaneOpt>& opts_in) {
  BEN_TRACE_FN("scanner__make_default_session", "src/scanner.ben", 38);
  BEN_TRACE_LINE(39);
  return ScannerSession{searching_in, false, false, ben::String(""), static_cast<int64_t>(0LL), status_in, ben::String(""), ben::String(""), ben::String(""), ben::String("Flatbed (glass)"), ben::String("Colour"), static_cast<int64_t>(150LL), ben::String("Whole glass"), static_cast<int64_t>(216LL), static_cast<int64_t>(297LL), false, false, ben::String(""), false, 0.0, 0.0, 1.0, 1.0, false, 0.0, 0.0, 1.0, 1.0, devs_in, opts_in};
}

ScannerSession scanner__new_empty() {
  BEN_TRACE_FN("scanner__new_empty", "src/scanner.ben", 71);
  BEN_TRACE_LINE(72);
  ben::Array<DeviceInfo> empty_d;
  BEN_TRACE_LINE(73);
  ben::Array<SaneOpt> empty_o;
  BEN_TRACE_LINE(74);
  return scanner__make_default_session(true, ben::String("Looking for scanners…"), empty_d, empty_o);
}

ScannerSession scanner__new() {
  BEN_TRACE_FN("scanner__new", "src/scanner.ben", 76);
  BEN_TRACE_LINE(77);
  auto devs = sane__sane_get_devices();
  BEN_TRACE_LINE(78);
  auto s = scanner__make_default_session(false, ben::String("No scanner chosen"), devs, {});
  BEN_TRACE_LINE(79);
  if ((__ben_field_or_len(devs) == static_cast<int64_t>(1LL))) {
    ScannerSession__open_device(s, ben::get_idx<0>(devs).name);
  }
  BEN_TRACE_LINE(81);
  return s;
}

ben::String scanner__map_source_label(const ben::String& s) {
  BEN_TRACE_FN("scanner__map_source_label", "src/scanner.ben", 83);
  BEN_TRACE_LINE(84);
  auto lo = s.to_lower();
  BEN_TRACE_LINE(85);
  if (ben::contains_any(lo, ben::String("duplex"))) {
    return ben::String("Document feeder, both sides");
  }
  BEN_TRACE_LINE(87);
  if (((ben::contains_any(lo, ben::String("adf")) || ben::contains_any(lo, ben::String("feeder"))) || ben::contains_any(lo, ben::String("automatic")))) {
    return ben::String("Document feeder");
  }
  BEN_TRACE_LINE(89);
  if ((ben::contains_any(lo, ben::String("flatbed")) || ben::contains_any(lo, ben::String("normal")))) {
    return ben::String("Flatbed (glass)");
  }
  BEN_TRACE_LINE(91);
  return s;
}

ben::String scanner__map_mode_label(const ben::String& m) {
  BEN_TRACE_FN("scanner__map_mode_label", "src/scanner.ben", 93);
  BEN_TRACE_LINE(94);
  auto lo = m.to_lower();
  BEN_TRACE_LINE(95);
  if ((ben::contains_any(lo, ben::String("color")) || ben::contains_any(lo, ben::String("colour")))) {
    return ben::String("Colour");
  }
  BEN_TRACE_LINE(97);
  if ((ben::contains_any(lo, ben::String("gray")) || ben::contains_any(lo, ben::String("grey")))) {
    return ben::String("Gray (black and white photo)");
  }
  BEN_TRACE_LINE(99);
  if (((ben::contains_any(lo, ben::String("lineart")) || ben::contains_any(lo, ben::String("binary"))) || ben::contains_any(lo, ben::String("black")))) {
    return ben::String("Text (pure black and white)");
  }
  BEN_TRACE_LINE(101);
  return m;
}

ben::Array<int64_t> scanner__preset_dims_mm(const ben::String& preset) {
  BEN_TRACE_FN("scanner__preset_dims_mm", "src/scanner.ben", 103);
  BEN_TRACE_LINE(104);
  if ((preset == ben::String("A4"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(210LL), static_cast<int64_t>(297LL));
  }
  BEN_TRACE_LINE(106);
  if ((preset == ben::String("US Letter"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(216LL), static_cast<int64_t>(279LL));
  }
  BEN_TRACE_LINE(108);
  if ((preset == ben::String("US Legal"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(216LL), static_cast<int64_t>(356LL));
  }
  BEN_TRACE_LINE(110);
  if ((preset == ben::String("A5"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(148LL), static_cast<int64_t>(210LL));
  }
  BEN_TRACE_LINE(112);
  if ((preset == ben::String("Photo 4×6 in"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(102LL), static_cast<int64_t>(152LL));
  }
  BEN_TRACE_LINE(114);
  if ((preset == ben::String("Photo 5×7 in"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(127LL), static_cast<int64_t>(178LL));
  }
  BEN_TRACE_LINE(116);
  if ((preset == ben::String("Business card"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(85LL), static_cast<int64_t>(55LL));
  }
  BEN_TRACE_LINE(118);
  return ben::make_arr_or_tup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
}

