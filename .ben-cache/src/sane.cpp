#include "ben_common.hpp"

ben::String sane__sane_status_text(int64_t code) {
  BEN_TRACE_FN("sane__sane_status_text", "src/sane.ben", 37);
  BEN_TRACE_LINE(38);
  return [&]() -> ben::String { auto __m = (code); if (__m == 0LL) { return ben::String("OK");
} else if (__m == 1LL) { return ben::String("Operation not supported");
} else if (__m == 2LL) { return ben::String("Operation cancelled");
} else if (__m == 3LL) { return ben::String("Device is busy");
} else if (__m == 4LL) { return ben::String("Invalid argument");
} else if (__m == 5LL) { return ben::String("End of file");
} else if (__m == 6LL) { return ben::String("Document feeder jammed");
} else if (__m == 7LL) { return ben::String("Document feeder out of documents");
} else if (__m == 8LL) { return ben::String("Scanner cover is open");
} else if (__m == 9LL) { return ben::String("Error during device I/O");
} else { return (ben::String("SANE error ") + ben::to_str(code));
} }();
}

bool sane__is_feeder(const ben::String& source) {
  BEN_TRACE_FN("sane__is_feeder", "src/sane.ben", 51);
  BEN_TRACE_LINE(52);
  auto lo = source.to_lower();
  BEN_TRACE_LINE(53);
  return (((ben::contains_any(lo, ben::String("adf")) || ben::contains_any(lo, ben::String("feeder"))) || ben::contains_any(lo, ben::String("duplex"))) || ben::contains_any(lo, ben::String("automatic")));
}

bool sane__is_duplex(const ben::String& source) {
  BEN_TRACE_FN("sane__is_duplex", "src/sane.ben", 55);
  BEN_TRACE_LINE(56);
  auto lo = source.to_lower();
  BEN_TRACE_LINE(57);
  return (ben::contains_any(lo, ben::String("duplex")) || ben::contains_any(lo, ben::String("both")));
}

ben::String sane__conn_kind(const ben::String& name) {
  BEN_TRACE_FN("sane__conn_kind", "src/sane.ben", 59);
  BEN_TRACE_LINE(60);
  if ((((((ben::contains_any(name, ben::String("escl:")) || ben::contains_any(name, ben::String("airscan:"))) || ben::contains_any(name, ben::String("net:"))) || ben::contains_any(name, ben::String("bjnp:"))) || ben::contains_any(name, ben::String("http://"))) || ben::contains_any(name, ben::String("https://")))) {
    return ben::String("network");
  }
  BEN_TRACE_LINE(62);
  if ((((ben::contains_any(name, ben::String("libusb")) || ben::contains_any(name, ben::String("usb"))) || ben::contains_any(name, ben::String("pixma:"))) || ben::contains_any(name, ben::String("v4l:")))) {
    return ben::String("usb");
  }
  BEN_TRACE_LINE(64);
  return ben::String("scanner");
}

int64_t sane__sane_state_ptr() {
  BEN_TRACE_FN("sane__sane_state_ptr", "src/sane.ben", 66);
  BEN_TRACE_LINE(67);
  auto p = ben::ffi_global_get(static_cast<int64_t>(10LL));
  if ((p == static_cast<int64_t>(0LL))) {
    p = ben::ffi_alloc(static_cast<int64_t>(24LL));
    ben::ffi_memset(p, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL));
    ben::ffi_global_set(static_cast<int64_t>(10LL), p);
  }
  return p;
}

void sane__reset_cancel() {
  BEN_TRACE_FN("sane__reset_cancel", "src/sane.ben", 75);
  BEN_TRACE_LINE(76);
  auto p = sane__sane_state_ptr();
  BEN_TRACE_LINE(77);
  {
    ben::ffi_write_i64(p, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
    ben::ffi_write_i64(p, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL));
    ben::ffi_write_i64(p, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(81);
  ben::Unit{};
}

bool sane__is_scan_cancelled() {
  BEN_TRACE_FN("sane__is_scan_cancelled", "src/sane.ben", 83);
  BEN_TRACE_LINE(84);
  auto p = sane__sane_state_ptr();
  BEN_TRACE_LINE(85);
  auto v = [&]() { return ben::ffi_read_i64(p, static_cast<int64_t>(0LL));
}();
  BEN_TRACE_LINE(87);
  return (v != static_cast<int64_t>(0LL));
}

void sane__cancel_scan() {
  BEN_TRACE_FN("sane__cancel_scan", "src/sane.ben", 89);
  BEN_TRACE_LINE(90);
  auto p = sane__sane_state_ptr();
  BEN_TRACE_LINE(91);
  {
    ben::ffi_write_i64(p, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
    auto h = ben::ffi_read_i64(p, static_cast<int64_t>(8LL));
    auto fn_cancel = ben::ffi_read_i64(p, static_cast<int64_t>(16LL));
    if (((h != static_cast<int64_t>(0LL)) && (fn_cancel != static_cast<int64_t>(0LL)))) {
      (void)(ben::ffi_call1(fn_cancel, h));
    }
  }
  BEN_TRACE_LINE(97);
  ben::Unit{};
}

ben::String sane__sane_type_name(int64_t t) {
  BEN_TRACE_FN("sane__sane_type_name", "src/sane.ben", 99);
  BEN_TRACE_LINE(100);
  return [&]() -> ben::String { auto __m = (t); if (__m == 0LL) { return ben::String("bool");
} else if (__m == 1LL) { return ben::String("int");
} else if (__m == 2LL) { return ben::String("fixed");
} else if (__m == 3LL) { return ben::String("string");
} else if (__m == 4LL) { return ben::String("button");
} else if (__m == 5LL) { return ben::String("group");
} else { return ben::String("unknown");
} }();
}

ben::String sane__sane_unit_name(int64_t u) {
  BEN_TRACE_FN("sane__sane_unit_name", "src/sane.ben", 109);
  BEN_TRACE_LINE(110);
  return [&]() -> ben::String { auto __m = (u); if (__m == 1LL) { return ben::String("px");
} else if (__m == 2LL) { return ben::String("bit");
} else if (__m == 3LL) { return ben::String("mm");
} else if (__m == 4LL) { return ben::String("dpi");
} else if (__m == 5LL) { return ben::String("%");
} else if (__m == 6LL) { return ben::String("us");
} else { return ben::String("");
} }();
}

double sane__to_f64(int64_t x) {
  BEN_TRACE_FN("sane__to_f64", "src/sane.ben", 119);
  BEN_TRACE_LINE(119);
  return static_cast<double>(x);
}

int64_t sane__to_i64(double v) {
  BEN_TRACE_FN("sane__to_i64", "src/sane.ben", 121);
  BEN_TRACE_LINE(122);
  if ((v < 0.0)) {
    return (static_cast<int64_t>(0LL) - sane__to_i64((0.0 - v)));
  }
  BEN_TRACE_LINE(124);
  if ((v < 1.0)) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(126);
  int64_t hi = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(127);
  while (((static_cast<double>(hi) <= v) && (hi < static_cast<int64_t>(1073741824LL)))) {
    hi = (hi * static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(129);
  int64_t lo = (hi / static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(130);
  int64_t ans = lo;
  BEN_TRACE_LINE(131);
  while ((lo <= hi)) {
    auto mid = (lo + ((hi - lo) / static_cast<int64_t>(2LL)));
    if ((static_cast<double>(mid) <= v)) {
      ans = mid;
      lo = (mid + static_cast<int64_t>(1LL));
    } else {
      hi = (mid - static_cast<int64_t>(1LL));
    }
  }
  BEN_TRACE_LINE(138);
  return ans;
}

ben::String sane__fmt_f64_1(double v) {
  BEN_TRACE_FN("sane__fmt_f64_1", "src/sane.ben", 140);
  BEN_TRACE_LINE(141);
  auto scaled = sane__to_i64((v * 10.0));
  BEN_TRACE_LINE(142);
  auto whole = (scaled / static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(143);
  auto frac = (scaled % static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(144);
  if ((frac < static_cast<int64_t>(0LL))) {
    frac = (static_cast<int64_t>(0LL) - frac);
  }
  BEN_TRACE_LINE(146);
  if ((frac == static_cast<int64_t>(0LL))) {
    return ben::to_str(whole);
  }
  BEN_TRACE_LINE(148);
  return (ben::to_str(whole) + ben::String(".") + ben::to_str(frac));
}

double sane__parse_f64_simple(const ben::String& s, double fallback) {
  BEN_TRACE_FN("sane__parse_f64_simple", "src/sane.ben", 150);
  BEN_TRACE_LINE(151);
  auto t = s.trim();
  BEN_TRACE_LINE(152);
  if (t.empty()) {
    return fallback;
  }
  BEN_TRACE_LINE(154);
  auto parts = ben::str_split(t, ben::String("."));
  BEN_TRACE_LINE(155);
  auto whole = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(parts))), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(156);
  if ((__ben_field_or_len(parts) == static_cast<int64_t>(1LL))) {
    return sane__to_f64(whole);
  }
  BEN_TRACE_LINE(158);
  auto frac_s = ben::get_idx<1>(parts);
  BEN_TRACE_LINE(159);
  if ((__ben_field_or_len(frac_s) > static_cast<int64_t>(3LL))) {
    frac_s = ben::ben_slice(frac_s, static_cast<int64_t>(0LL), static_cast<int64_t>(3LL));
  }
  BEN_TRACE_LINE(161);
  auto denom = 1.0;
  BEN_TRACE_LINE(162);
  auto i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(163);
  while ((i < __ben_field_or_len(frac_s))) {
    denom = (denom * 10.0);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(166);
  auto frac = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(frac_s)), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(167);
  if (((whole < static_cast<int64_t>(0LL)) || ben::str_starts_with(t, ben::String("-")))) {
    return (sane__to_f64(whole) - (sane__to_f64(frac) / denom));
  }
  BEN_TRACE_LINE(169);
  return (sane__to_f64(whole) + (sane__to_f64(frac) / denom));
}

ben::Array<DeviceInfo> sane__sane_get_devices() {
  BEN_TRACE_FN("sane__sane_get_devices", "src/sane.ben", 172);
  BEN_TRACE_LINE(173);
  ben::Array<DeviceInfo> devs;
  BEN_TRACE_LINE(174);
  {
    auto so = ben::ffi_dlopen(ben::String("libsane.so.1"));
    if ((so != static_cast<int64_t>(0LL))) {
      auto fn_init = ben::ffi_dlsym(so, ben::String("sane_init"));
      auto fn_get = ben::ffi_dlsym(so, ben::String("sane_get_devices"));
      auto fn_exit = ben::ffi_dlsym(so, ben::String("sane_exit"));
      if ((((fn_init != static_cast<int64_t>(0LL)) && (fn_get != static_cast<int64_t>(0LL))) && (fn_exit != static_cast<int64_t>(0LL)))) {
        auto ver_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        auto list_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        if (((ben::ffi_call2(fn_init, ver_ptr, static_cast<int64_t>(0LL)) & static_cast<int64_t>(4294967295LL)) == static_cast<int64_t>(0LL))) {
          if (((ben::ffi_call2(fn_get, list_ptr, static_cast<int64_t>(0LL)) & static_cast<int64_t>(4294967295LL)) == static_cast<int64_t>(0LL))) {
            auto arr_ptr = ben::ffi_read_ptr(list_ptr, static_cast<int64_t>(0LL));
            if ((arr_ptr != static_cast<int64_t>(0LL))) {
              int64_t idx = static_cast<int64_t>(0LL);
              while ((idx < static_cast<int64_t>(64LL))) {
                auto dev_ptr = ben::ffi_read_ptr(arr_ptr, (idx * static_cast<int64_t>(8LL)));
                if ((dev_ptr == static_cast<int64_t>(0LL))) {
                  break;
                }
                auto nm = ben::ffi_read_cstr(ben::ffi_read_ptr(dev_ptr, static_cast<int64_t>(0LL)));
                if ((!ben::str_starts_with(nm, ben::String("v4l:")))) {
                  auto vnd = ben::ffi_read_cstr(ben::ffi_read_ptr(dev_ptr, static_cast<int64_t>(8LL)));
                  auto mdl = ben::ffi_read_cstr(ben::ffi_read_ptr(dev_ptr, static_cast<int64_t>(16LL)));
                  auto typ = ben::ffi_read_cstr(ben::ffi_read_ptr(dev_ptr, static_cast<int64_t>(24LL)));
                  auto lbl = mdl;
                  if (lbl.empty()) {
                    lbl = nm;
                  } else {
                    if ((((!vnd.empty()) && (!ben::str_starts_with(mdl.to_lower(), vnd.to_lower()))) && (vnd != ben::String("Noname")))) {
                      lbl = (ben::to_str(vnd) + ben::String(" ") + ben::to_str(mdl));
                    }
                  }
                  auto knd = typ;
                  if (knd.empty()) {
                    knd = ben::String("flatbed scanner");
                  }
                  auto d = DeviceInfo{nm, vnd, mdl, sane__conn_kind(nm), knd, lbl};
                  devs.push_back(d);
                }
                idx += static_cast<int64_t>(1LL);
              }
            }
          }
          (void)(ben::ffi_call0(fn_exit));
        }
        ben::ffi_free(ver_ptr);
        ben::ffi_free(list_ptr);
      }
    }
  }
  BEN_TRACE_LINE(212);
  return devs;
}

ben::Array<SaneOpt> sane__sane_open_options(const ben::String& dev) {
  BEN_TRACE_FN("sane__sane_open_options", "src/sane.ben", 215);
  BEN_TRACE_LINE(216);
  ben::Array<SaneOpt> out;
  BEN_TRACE_LINE(217);
  if (dev.empty()) {
    return out;
  }
  BEN_TRACE_LINE(219);
  {
    auto so = ben::ffi_dlopen(ben::String("libsane.so.1"));
    if ((so != static_cast<int64_t>(0LL))) {
      auto fn_init = ben::ffi_dlsym(so, ben::String("sane_init"));
      auto fn_open = ben::ffi_dlsym(so, ben::String("sane_open"));
      auto fn_close = ben::ffi_dlsym(so, ben::String("sane_close"));
      auto fn_desc = ben::ffi_dlsym(so, ben::String("sane_get_option_descriptor"));
      auto fn_ctrl = ben::ffi_dlsym(so, ben::String("sane_control_option"));
      auto fn_exit = ben::ffi_dlsym(so, ben::String("sane_exit"));
      if (((((((fn_init != static_cast<int64_t>(0LL)) && (fn_open != static_cast<int64_t>(0LL))) && (fn_close != static_cast<int64_t>(0LL))) && (fn_desc != static_cast<int64_t>(0LL))) && (fn_ctrl != static_cast<int64_t>(0LL))) && (fn_exit != static_cast<int64_t>(0LL)))) {
        auto ver_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        auto h_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        auto cnt_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        auto info_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        if (((ben::ffi_call2(fn_init, ver_ptr, static_cast<int64_t>(0LL)) & static_cast<int64_t>(4294967295LL)) == static_cast<int64_t>(0LL))) {
          auto st = (ben::ffi_call2(fn_open, ben::ffi_cstr(dev), h_ptr) & static_cast<int64_t>(4294967295LL));
          auto handle = ben::ffi_read_ptr(h_ptr, static_cast<int64_t>(0LL));
          if (((st == static_cast<int64_t>(0LL)) && (handle != static_cast<int64_t>(0LL)))) {
            ben::ffi_write_i32(cnt_ptr, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
            (void)(ben::ffi_call5(fn_ctrl, handle, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), cnt_ptr, info_ptr));
            auto count = ben::ffi_read_i32(cnt_ptr, static_cast<int64_t>(0LL));
            if ((count < static_cast<int64_t>(1LL))) {
              count = static_cast<int64_t>(1LL);
            }
            if ((count > static_cast<int64_t>(256LL))) {
              count = static_cast<int64_t>(256LL);
            }
            int64_t oi = static_cast<int64_t>(1LL);
            while ((oi < count)) {
              auto dp = ben::ffi_call2(fn_desc, handle, oi);
              if ((dp != static_cast<int64_t>(0LL))) {
                auto nm = ben::ffi_read_cstr(ben::ffi_read_ptr(dp, static_cast<int64_t>(0LL)));
                auto ttl = ben::ffi_read_cstr(ben::ffi_read_ptr(dp, static_cast<int64_t>(8LL)));
                auto dsc = ben::ffi_read_cstr(ben::ffi_read_ptr(dp, static_cast<int64_t>(16LL)));
                auto vtype = ben::ffi_read_i32(dp, static_cast<int64_t>(24LL));
                auto vunit = ben::ffi_read_i32(dp, static_cast<int64_t>(28LL));
                auto vsize = ben::ffi_read_i32(dp, static_cast<int64_t>(32LL));
                auto vcap = ben::ffi_read_i32(dp, static_cast<int64_t>(36LL));
                auto ctype = ben::ffi_read_i32(dp, static_cast<int64_t>(40LL));
                auto cptr = ben::ffi_read_ptr(dp, static_cast<int64_t>(48LL));
                auto active = ((vcap & static_cast<int64_t>(32LL)) == static_cast<int64_t>(0LL));
                auto settable = ((vcap & static_cast<int64_t>(1LL)) != static_cast<int64_t>(0LL));
                auto advanced = ((vcap & static_cast<int64_t>(64LL)) != static_cast<int64_t>(0LL));
                auto min_v = 0.0;
                auto max_v = 0.0;
                auto step_v = 0.0;
                auto has_rng = false;
                ben::Array<ben::String> choices;
                if ((cptr != static_cast<int64_t>(0LL))) {
                  if ((ctype == static_cast<int64_t>(1LL))) {
                    has_rng = true;
                    auto rmin = ben::ffi_read_i32(cptr, static_cast<int64_t>(0LL));
                    auto rmax = ben::ffi_read_i32(cptr, static_cast<int64_t>(4LL));
                    auto rqnt = ben::ffi_read_i32(cptr, static_cast<int64_t>(8LL));
                    if ((vtype == static_cast<int64_t>(2LL))) {
                      min_v = (sane__to_f64(rmin) / 65536.0);
                      max_v = (sane__to_f64(rmax) / 65536.0);
                      step_v = (sane__to_f64(rqnt) / 65536.0);
                    } else {
                      min_v = sane__to_f64(rmin);
                      max_v = sane__to_f64(rmax);
                      step_v = sane__to_f64(rqnt);
                    }
                  } else {
                    if ((ctype == static_cast<int64_t>(2LL))) {
                      auto wcnt = ben::ffi_read_i32(cptr, static_cast<int64_t>(0LL));
                      if ((wcnt > static_cast<int64_t>(64LL))) {
                        wcnt = static_cast<int64_t>(64LL);
                      }
                      int64_t wi = static_cast<int64_t>(1LL);
                      while ((wi <= wcnt)) {
                        auto wv = ben::ffi_read_i32(cptr, (wi * static_cast<int64_t>(4LL)));
                        if ((vtype == static_cast<int64_t>(2LL))) {
                          choices.push_back(sane__fmt_f64_1((sane__to_f64(wv) / 65536.0)));
                        } else {
                          choices.push_back(ben::to_str(wv));
                        }
                        wi += static_cast<int64_t>(1LL);
                      }
                    } else {
                      if ((ctype == static_cast<int64_t>(3LL))) {
                        int64_t si = static_cast<int64_t>(0LL);
                        while ((si < static_cast<int64_t>(64LL))) {
                          auto sp = ben::ffi_read_ptr(cptr, (si * static_cast<int64_t>(8LL)));
                          if ((sp == static_cast<int64_t>(0LL))) {
                            break;
                          }
                          choices.push_back(ben::ffi_read_cstr(sp));
                          si += static_cast<int64_t>(1LL);
                        }
                      }
                    }
                  }
                }
                auto val_str = ben::String("");
                if ((((active && (vtype != static_cast<int64_t>(4LL))) && (vtype != static_cast<int64_t>(5LL))) && ((vtype == static_cast<int64_t>(3LL)) || (vsize <= static_cast<int64_t>(4LL))))) {
                  auto bsz = (vsize + static_cast<int64_t>(16LL));
                  if ((bsz < static_cast<int64_t>(32LL))) {
                    bsz = static_cast<int64_t>(32LL);
                  }
                  auto vbuf = ben::ffi_alloc(bsz);
                  ben::ffi_memset(vbuf, static_cast<int64_t>(0LL), bsz);
                  auto gst = (ben::ffi_call5(fn_ctrl, handle, oi, static_cast<int64_t>(0LL), vbuf, info_ptr) & static_cast<int64_t>(4294967295LL));
                  if ((gst == static_cast<int64_t>(0LL))) {
                    if ((vtype == static_cast<int64_t>(0LL))) {
                      if ((ben::ffi_read_i32(vbuf, static_cast<int64_t>(0LL)) != static_cast<int64_t>(0LL))) {
                        val_str = ben::String("true");
                      } else {
                        val_str = ben::String("false");
                      }
                    } else {
                      if ((vtype == static_cast<int64_t>(1LL))) {
                        val_str = ben::to_str(ben::ffi_read_i32(vbuf, static_cast<int64_t>(0LL)));
                      } else {
                        if ((vtype == static_cast<int64_t>(2LL))) {
                          auto fv = (sane__to_f64(ben::ffi_read_i32(vbuf, static_cast<int64_t>(0LL))) / 65536.0);
                          val_str = sane__fmt_f64_1(fv);
                        } else {
                          if ((vtype == static_cast<int64_t>(3LL))) {
                            val_str = ben::ffi_read_cstr(vbuf);
                          }
                        }
                      }
                    }
                  }
                  ben::ffi_free(vbuf);
                }
                out.push_back(SaneOpt{oi, nm, ttl, dsc, sane__sane_type_name(vtype), sane__sane_unit_name(vunit), val_str, active, settable, advanced, min_v, max_v, step_v, has_rng, choices});
              }
              oi += static_cast<int64_t>(1LL);
            }
            (void)(ben::ffi_call1(fn_close, handle));
          }
          (void)(ben::ffi_call0(fn_exit));
        }
        ben::ffi_free(ver_ptr);
        ben::ffi_free(h_ptr);
        ben::ffi_free(cnt_ptr);
        ben::ffi_free(info_ptr);
      }
    }
  }
  BEN_TRACE_LINE(329);
  return out;
}

ben::String sane__match_choice(const ben::String& target, const ben::Array<ben::String>& choices) {
  BEN_TRACE_FN("sane__match_choice", "src/sane.ben", 331);
  BEN_TRACE_LINE(332);
  if (choices.empty()) {
    return target;
  }
  BEN_TRACE_LINE(334);
  auto lo = target.to_lower();
  BEN_TRACE_LINE(335);
  { auto __ben_iter = choices;
  for (const auto& c : __ben_iter) {
    if ((c.to_lower() == lo)) {
      return c;
    }
  } }
  BEN_TRACE_LINE(338);
  if ((ben::contains_any(lo, ben::String("duplex")) || ben::contains_any(lo, ben::String("both")))) {
    { auto __ben_iter = choices;
    for (const auto& c : __ben_iter) {
      if (ben::contains_any(c.to_lower(), ben::String("duplex"))) {
        return c;
      }
    } }
  }
  BEN_TRACE_LINE(342);
  if (((ben::contains_any(lo, ben::String("feeder")) || ben::contains_any(lo, ben::String("adf"))) || ben::contains_any(lo, ben::String("automatic")))) {
    { auto __ben_iter = choices;
    for (const auto& c : __ben_iter) {
      auto cl = c.to_lower();
      if (((ben::contains_any(cl, ben::String("feeder")) || ben::contains_any(cl, ben::String("adf"))) || ben::contains_any(cl, ben::String("automatic")))) {
        return c;
      }
    } }
  }
  BEN_TRACE_LINE(347);
  if ((ben::contains_any(lo, ben::String("flatbed")) || ben::contains_any(lo, ben::String("glass")))) {
    { auto __ben_iter = choices;
    for (const auto& c : __ben_iter) {
      auto cl = c.to_lower();
      if ((ben::contains_any(cl, ben::String("flatbed")) || ben::contains_any(cl, ben::String("normal")))) {
        return c;
      }
    } }
  }
  BEN_TRACE_LINE(352);
  if ((ben::contains_any(lo, ben::String("colour")) || ben::contains_any(lo, ben::String("color")))) {
    { auto __ben_iter = choices;
    for (const auto& c : __ben_iter) {
      auto cl = c.to_lower();
      if ((ben::contains_any(cl, ben::String("color")) || ben::contains_any(cl, ben::String("colour")))) {
        return c;
      }
    } }
  }
  BEN_TRACE_LINE(357);
  if ((ben::contains_any(lo, ben::String("gray")) || ben::contains_any(lo, ben::String("grey")))) {
    { auto __ben_iter = choices;
    for (const auto& c : __ben_iter) {
      auto cl = c.to_lower();
      if ((ben::contains_any(cl, ben::String("gray")) || ben::contains_any(cl, ben::String("grey")))) {
        return c;
      }
    } }
  }
  BEN_TRACE_LINE(362);
  if (((ben::contains_any(lo, ben::String("text")) || ben::contains_any(lo, ben::String("lineart"))) || ben::contains_any(lo, ben::String("black")))) {
    { auto __ben_iter = choices;
    for (const auto& c : __ben_iter) {
      auto cl = c.to_lower();
      if (((ben::contains_any(cl, ben::String("lineart")) || ben::contains_any(cl, ben::String("binary"))) || ben::contains_any(cl, ben::String("black")))) {
        return c;
      }
    } }
  }
  BEN_TRACE_LINE(367);
  return target;
}

void sane__apply_option_on_handle(int64_t fn_desc, int64_t fn_ctrl, int64_t handle, int64_t count, const ben::String& opt_name, const ben::String& val_str) {
  BEN_TRACE_FN("sane__apply_option_on_handle", "src/sane.ben", 369);
  BEN_TRACE_LINE(370);
  {
    auto info_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
    int64_t oi = static_cast<int64_t>(1LL);
    while ((oi < count)) {
      auto dp = ben::ffi_call2(fn_desc, handle, oi);
      if ((dp != static_cast<int64_t>(0LL))) {
        auto nm = ben::ffi_read_cstr(ben::ffi_read_ptr(dp, static_cast<int64_t>(0LL)));
        if ((nm == opt_name)) {
          auto vtype = ben::ffi_read_i32(dp, static_cast<int64_t>(24LL));
          auto vsize = ben::ffi_read_i32(dp, static_cast<int64_t>(32LL));
          auto vcap = ben::ffi_read_i32(dp, static_cast<int64_t>(36LL));
          auto ctype = ben::ffi_read_i32(dp, static_cast<int64_t>(40LL));
          auto cptr = ben::ffi_read_ptr(dp, static_cast<int64_t>(48LL));
          auto active = ((vcap & static_cast<int64_t>(32LL)) == static_cast<int64_t>(0LL));
          auto settable = ((vcap & static_cast<int64_t>(1LL)) != static_cast<int64_t>(0LL));
          if ((active && settable)) {
            if ((vtype == static_cast<int64_t>(0LL))) {
              auto vbuf = ben::ffi_alloc(static_cast<int64_t>(8LL));
              int64_t bv = static_cast<int64_t>(0LL);
              if (((val_str == ben::String("true")) || (val_str == ben::String("1")))) {
                bv = static_cast<int64_t>(1LL);
              }
              ben::ffi_write_i32(vbuf, static_cast<int64_t>(0LL), bv);
              (void)(ben::ffi_call5(fn_ctrl, handle, oi, static_cast<int64_t>(1LL), vbuf, info_ptr));
              ben::ffi_free(vbuf);
            } else {
              if ((vtype == static_cast<int64_t>(1LL))) {
                auto vbuf = ben::ffi_alloc(static_cast<int64_t>(8LL));
                auto iv = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(val_str)), sane__to_i64(sane__parse_f64_simple(val_str, 0.0)));
                ben::ffi_write_i32(vbuf, static_cast<int64_t>(0LL), iv);
                (void)(ben::ffi_call5(fn_ctrl, handle, oi, static_cast<int64_t>(1LL), vbuf, info_ptr));
                ben::ffi_free(vbuf);
              } else {
                if ((vtype == static_cast<int64_t>(2LL))) {
                  auto vbuf = ben::ffi_alloc(static_cast<int64_t>(8LL));
                  auto fv = sane__parse_f64_simple(val_str, 0.0);
                  auto fixed = sane__to_i64((fv * 65536.0));
                  ben::ffi_write_i32(vbuf, static_cast<int64_t>(0LL), fixed);
                  (void)(ben::ffi_call5(fn_ctrl, handle, oi, static_cast<int64_t>(1LL), vbuf, info_ptr));
                  ben::ffi_free(vbuf);
                } else {
                  if ((vtype == static_cast<int64_t>(3LL))) {
                    ben::Array<ben::String> choices;
                    if (((ctype == static_cast<int64_t>(3LL)) && (cptr != static_cast<int64_t>(0LL)))) {
                      int64_t si = static_cast<int64_t>(0LL);
                      while ((si < static_cast<int64_t>(64LL))) {
                        auto sp = ben::ffi_read_ptr(cptr, (si * static_cast<int64_t>(8LL)));
                        if ((sp == static_cast<int64_t>(0LL))) {
                          break;
                        }
                        choices.push_back(ben::ffi_read_cstr(sp));
                        si += static_cast<int64_t>(1LL);
                      }
                    }
                    auto chosen = sane__match_choice(val_str, choices);
                    auto alloc_sz = vsize;
                    if (((__ben_field_or_len(chosen) + static_cast<int64_t>(1LL)) > alloc_sz)) {
                      alloc_sz = (__ben_field_or_len(chosen) + static_cast<int64_t>(1LL));
                    }
                    if ((alloc_sz < static_cast<int64_t>(64LL))) {
                      alloc_sz = static_cast<int64_t>(64LL);
                    }
                    auto sbuf = ben::ffi_alloc(alloc_sz);
                    ben::ffi_memset(sbuf, static_cast<int64_t>(0LL), alloc_sz);
                    ben::ffi_memcpy(sbuf, ben::ffi_cstr(chosen), __ben_field_or_len(chosen));
                    (void)(ben::ffi_call5(fn_ctrl, handle, oi, static_cast<int64_t>(1LL), sbuf, info_ptr));
                    ben::ffi_free(sbuf);
                  }
                }
              }
            }
          }
          break;
        }
      }
      oi += static_cast<int64_t>(1LL);
    }
    ben::ffi_free(info_ptr);
  }
  BEN_TRACE_LINE(431);
  ben::Unit{};
}

ben::String sane__scan_with_options(const ben::String& dev, const ben::String& source, const ben::String& mode, int64_t dpi, double x0, double y0, double x1, double y1, double gw_mm, double gh_mm, const ben::String& out_dir, const ben::String& prefix, bool feeder, const ben::Array<SaneOpt>& extra_opts) {
  BEN_TRACE_FN("sane__scan_with_options", "src/sane.ben", 435);
  BEN_TRACE_LINE(436);
  if ((dev.empty() || out_dir.empty())) {
    return ben::String("ERR\tinvalid arguments");
  }
  BEN_TRACE_LINE(438);
  sane__reset_cancel();
  BEN_TRACE_LINE(439);
  auto result = ben::String("ERR\tlibsane.so.1 unavailable");
  BEN_TRACE_LINE(440);
  {
    auto so = ben::ffi_dlopen(ben::String("libsane.so.1"));
    if ((so != static_cast<int64_t>(0LL))) {
      auto fn_init = ben::ffi_dlsym(so, ben::String("sane_init"));
      auto fn_open = ben::ffi_dlsym(so, ben::String("sane_open"));
      auto fn_close = ben::ffi_dlsym(so, ben::String("sane_close"));
      auto fn_desc = ben::ffi_dlsym(so, ben::String("sane_get_option_descriptor"));
      auto fn_ctrl = ben::ffi_dlsym(so, ben::String("sane_control_option"));
      auto fn_start = ben::ffi_dlsym(so, ben::String("sane_start"));
      auto fn_params = ben::ffi_dlsym(so, ben::String("sane_get_parameters"));
      auto fn_read = ben::ffi_dlsym(so, ben::String("sane_read"));
      auto fn_cancel = ben::ffi_dlsym(so, ben::String("sane_cancel"));
      auto fn_exit = ben::ffi_dlsym(so, ben::String("sane_exit"));
      if ((((((fn_init == static_cast<int64_t>(0LL)) || (fn_open == static_cast<int64_t>(0LL))) || (fn_start == static_cast<int64_t>(0LL))) || (fn_params == static_cast<int64_t>(0LL))) || (fn_read == static_cast<int64_t>(0LL)))) {
        result = ben::String("ERR\tmissing SANE symbols");
      } else {
        auto ver_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        auto h_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        auto cnt_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        auto info_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        auto p_ptr = ben::ffi_alloc(static_cast<int64_t>(32LL));
        auto got_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        if (((ben::ffi_call2(fn_init, ver_ptr, static_cast<int64_t>(0LL)) & static_cast<int64_t>(4294967295LL)) == static_cast<int64_t>(0LL))) {
          auto st = (ben::ffi_call2(fn_open, ben::ffi_cstr(dev), h_ptr) & static_cast<int64_t>(4294967295LL));
          auto handle = ben::ffi_read_ptr(h_ptr, static_cast<int64_t>(0LL));
          if (((st == static_cast<int64_t>(0LL)) && (handle != static_cast<int64_t>(0LL)))) {
            auto st_ptr = sane__sane_state_ptr();
            ben::ffi_write_i64(st_ptr, static_cast<int64_t>(8LL), handle);
            ben::ffi_write_i64(st_ptr, static_cast<int64_t>(16LL), fn_cancel);
            if (((fn_desc != static_cast<int64_t>(0LL)) && (fn_ctrl != static_cast<int64_t>(0LL)))) {
              ben::ffi_write_i32(cnt_ptr, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
              (void)(ben::ffi_call5(fn_ctrl, handle, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), cnt_ptr, info_ptr));
              auto count = ben::ffi_read_i32(cnt_ptr, static_cast<int64_t>(0LL));
              if ((count < static_cast<int64_t>(1LL))) {
                count = static_cast<int64_t>(1LL);
              }
              if ((count > static_cast<int64_t>(256LL))) {
                count = static_cast<int64_t>(256LL);
              }
              if ((!source.empty())) {
                sane__apply_option_on_handle(fn_desc, fn_ctrl, handle, count, ben::String("source"), source);
              }
              if ((!mode.empty())) {
                sane__apply_option_on_handle(fn_desc, fn_ctrl, handle, count, ben::String("mode"), mode);
              }
              if ((dpi > static_cast<int64_t>(0LL))) {
                sane__apply_option_on_handle(fn_desc, fn_ctrl, handle, count, ben::String("resolution"), ben::to_str(dpi));
              }
              { auto __ben_iter = extra_opts;
              for (const auto& eo : __ben_iter) {
                if (((((((((eo.settable && (!eo.value.empty())) && (eo.name != ben::String("source"))) && (eo.name != ben::String("mode"))) && (eo.name != ben::String("resolution"))) && (eo.name != ben::String("tl-x"))) && (eo.name != ben::String("tl-y"))) && (eo.name != ben::String("br-x"))) && (eo.name != ben::String("br-y")))) {
                  sane__apply_option_on_handle(fn_desc, fn_ctrl, handle, count, eo.name, eo.value);
                }
              } }
              if (((gw_mm > 0.0) && (gh_mm > 0.0))) {
                sane__apply_option_on_handle(fn_desc, fn_ctrl, handle, count, ben::String("tl-x"), sane__fmt_f64_1((x0 * gw_mm)));
                sane__apply_option_on_handle(fn_desc, fn_ctrl, handle, count, ben::String("tl-y"), sane__fmt_f64_1((y0 * gh_mm)));
                sane__apply_option_on_handle(fn_desc, fn_ctrl, handle, count, ben::String("br-x"), sane__fmt_f64_1((x1 * gw_mm)));
                sane__apply_option_on_handle(fn_desc, fn_ctrl, handle, count, ben::String("br-y"), sane__fmt_f64_1((y1 * gh_mm)));
              }
            }
            ben::Array<ben::String> page_entries;
            int64_t page_idx = static_cast<int64_t>(0LL);
            int64_t max_pages = static_cast<int64_t>(1LL);
            if (feeder) {
              max_pages = static_cast<int64_t>(32LL);
            }
            auto err_msg = ben::String("");
            while ((page_idx < max_pages)) {
              if (sane__is_scan_cancelled()) {
                (void)(ben::ffi_call1(fn_cancel, handle));
                err_msg = ben::String("The scan was cancelled.");
                break;
              }
              auto st2 = (ben::ffi_call1(fn_start, handle) & static_cast<int64_t>(4294967295LL));
              if ((st2 == static_cast<int64_t>(7LL))) {
                (void)(ben::ffi_call1(fn_cancel, handle));
                break;
              }
              if ((st2 != static_cast<int64_t>(0LL))) {
                err_msg = (ben::String("sane_start failed (") + ben::to_str(sane__sane_status_text(st2)) + ben::String(")"));
                break;
              }
              (void)(ben::ffi_call2(fn_params, handle, p_ptr));
              auto fmt = ben::ffi_read_i32(p_ptr, static_cast<int64_t>(0LL));
              auto bpl = ben::ffi_read_i32(p_ptr, static_cast<int64_t>(8LL));
              auto w = ben::ffi_read_i32(p_ptr, static_cast<int64_t>(12LL));
              auto h = ben::ffi_read_i32(p_ptr, static_cast<int64_t>(16LL));
              if ((w <= static_cast<int64_t>(0LL))) {
                w = static_cast<int64_t>(800LL);
              }
              if ((h <= static_cast<int64_t>(0LL))) {
                h = static_cast<int64_t>(1100LL);
              }
              auto cap = (bpl * h);
              if ((cap < static_cast<int64_t>(65536LL))) {
                cap = static_cast<int64_t>(65536LL);
              }
              if ((cap > static_cast<int64_t>(33554432LL))) {
                cap = static_cast<int64_t>(33554432LL);
              }
              auto buf = ben::ffi_alloc(cap);
              int64_t total = static_cast<int64_t>(0LL);
              while (((total + static_cast<int64_t>(32768LL)) <= cap)) {
                if (sane__is_scan_cancelled()) {
                  (void)(ben::ffi_call1(fn_cancel, handle));
                  err_msg = ben::String("The scan was cancelled.");
                  break;
                }
                auto r = (ben::ffi_call4(fn_read, handle, (buf + total), static_cast<int64_t>(32768LL), got_ptr) & static_cast<int64_t>(4294967295LL));
                auto got = ben::ffi_read_i32(got_ptr, static_cast<int64_t>(0LL));
                if ((got > static_cast<int64_t>(0LL))) {
                  total += got;
                }
                if (((r == static_cast<int64_t>(5LL)) || (r != static_cast<int64_t>(0LL)))) {
                  break;
                }
              }
              if (err_msg.empty()) {
                auto lines = h;
                if (((bpl > static_cast<int64_t>(0LL)) && (total > static_cast<int64_t>(0LL)))) {
                  lines = (total / bpl);
                }
                if ((lines <= static_cast<int64_t>(0LL))) {
                  lines = static_cast<int64_t>(1LL);
                }
                auto out_p = (ben::to_str(out_dir) + ben::String("/") + ben::to_str(prefix) + ben::String("_") + ben::to_str(page_idx) + ben::String(".ppm"));
                if (ffi__write_ppm(out_p, w, lines, buf, total, fmt, bpl)) {
                  page_entries.push_back((ben::to_str(w) + ben::String(",") + ben::to_str(lines) + ben::String(",") + ben::to_str(out_p)));
                } else {
                  err_msg = (ben::String("could not write ") + ben::to_str(out_p));
                }
              }
              ben::ffi_free(buf);
              if ((!err_msg.empty())) {
                break;
              }
              page_idx += static_cast<int64_t>(1LL);
              if ((!feeder)) {
                (void)(ben::ffi_call1(fn_cancel, handle));
                break;
              }
            }
            ben::ffi_write_i64(st_ptr, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL));
            ben::ffi_write_i64(st_ptr, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL));
            (void)(ben::ffi_call1(fn_close, handle));
            if ((!page_entries.empty())) {
              result = (ben::String("OK\t") + ben::to_str(ben::str_join(page_entries, ben::String("|"))));
            } else {
              if ((!err_msg.empty())) {
                result = (ben::String("ERR\t") + ben::to_str(err_msg));
              } else {
                result = ben::String("ERR\tThe document feeder is empty.");
              }
            }
          } else {
            result = (ben::String("ERR\tcould not open scanner (") + ben::to_str(sane__sane_status_text(st)) + ben::String(")"));
          }
          (void)(ben::ffi_call0(fn_exit));
        }
        ben::ffi_free(ver_ptr);
        ben::ffi_free(h_ptr);
        ben::ffi_free(cnt_ptr);
        ben::ffi_free(info_ptr);
        ben::ffi_free(p_ptr);
        ben::ffi_free(got_ptr);
      }
    }
  }
  BEN_TRACE_LINE(574);
  return result;
}

ben::String sane__scan_ppm(const ben::String& dev, const ben::String& out_path) {
  BEN_TRACE_FN("sane__scan_ppm", "src/sane.ben", 577);
  BEN_TRACE_LINE(578);
  if ((dev.empty() || out_path.empty())) {
    return ben::String("ERR\tinvalid arguments");
  }
  BEN_TRACE_LINE(580);
  sane__reset_cancel();
  BEN_TRACE_LINE(581);
  auto result = ben::String("ERR\tlibsane.so.1 unavailable");
  BEN_TRACE_LINE(582);
  {
    auto so = ben::ffi_dlopen(ben::String("libsane.so.1"));
    if ((so != static_cast<int64_t>(0LL))) {
      auto fn_init = ben::ffi_dlsym(so, ben::String("sane_init"));
      auto fn_open = ben::ffi_dlsym(so, ben::String("sane_open"));
      auto fn_close = ben::ffi_dlsym(so, ben::String("sane_close"));
      auto fn_start = ben::ffi_dlsym(so, ben::String("sane_start"));
      auto fn_params = ben::ffi_dlsym(so, ben::String("sane_get_parameters"));
      auto fn_read = ben::ffi_dlsym(so, ben::String("sane_read"));
      auto fn_cancel = ben::ffi_dlsym(so, ben::String("sane_cancel"));
      auto fn_exit = ben::ffi_dlsym(so, ben::String("sane_exit"));
      if ((((((fn_init == static_cast<int64_t>(0LL)) || (fn_open == static_cast<int64_t>(0LL))) || (fn_start == static_cast<int64_t>(0LL))) || (fn_params == static_cast<int64_t>(0LL))) || (fn_read == static_cast<int64_t>(0LL)))) {
        result = ben::String("ERR\tmissing SANE symbols");
      } else {
        auto ver_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        auto h_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        auto p_ptr = ben::ffi_alloc(static_cast<int64_t>(32LL));
        auto got_ptr = ben::ffi_alloc(static_cast<int64_t>(8LL));
        if (((ben::ffi_call2(fn_init, ver_ptr, static_cast<int64_t>(0LL)) & static_cast<int64_t>(4294967295LL)) == static_cast<int64_t>(0LL))) {
          auto st = (ben::ffi_call2(fn_open, ben::ffi_cstr(dev), h_ptr) & static_cast<int64_t>(4294967295LL));
          auto handle = ben::ffi_read_ptr(h_ptr, static_cast<int64_t>(0LL));
          if (((st == static_cast<int64_t>(0LL)) && (handle != static_cast<int64_t>(0LL)))) {
            auto st_ptr = sane__sane_state_ptr();
            ben::ffi_write_i64(st_ptr, static_cast<int64_t>(8LL), handle);
            ben::ffi_write_i64(st_ptr, static_cast<int64_t>(16LL), fn_cancel);
            auto st2 = (ben::ffi_call1(fn_start, handle) & static_cast<int64_t>(4294967295LL));
            if ((st2 == static_cast<int64_t>(0LL))) {
              (void)(ben::ffi_call2(fn_params, handle, p_ptr));
              auto fmt = ben::ffi_read_i32(p_ptr, static_cast<int64_t>(0LL));
              auto bpl = ben::ffi_read_i32(p_ptr, static_cast<int64_t>(8LL));
              auto w = ben::ffi_read_i32(p_ptr, static_cast<int64_t>(12LL));
              auto h = ben::ffi_read_i32(p_ptr, static_cast<int64_t>(16LL));
              if ((w <= static_cast<int64_t>(0LL))) {
                w = static_cast<int64_t>(800LL);
              }
              if ((h <= static_cast<int64_t>(0LL))) {
                h = static_cast<int64_t>(1100LL);
              }
              auto cap = (bpl * h);
              if ((cap < static_cast<int64_t>(65536LL))) {
                cap = static_cast<int64_t>(65536LL);
              }
              if ((cap > static_cast<int64_t>(33554432LL))) {
                cap = static_cast<int64_t>(33554432LL);
              }
              auto buf = ben::ffi_alloc(cap);
              int64_t total = static_cast<int64_t>(0LL);
              while (((total + static_cast<int64_t>(32768LL)) <= cap)) {
                if (sane__is_scan_cancelled()) {
                  break;
                }
                auto r = (ben::ffi_call4(fn_read, handle, (buf + total), static_cast<int64_t>(32768LL), got_ptr) & static_cast<int64_t>(4294967295LL));
                auto got = ben::ffi_read_i32(got_ptr, static_cast<int64_t>(0LL));
                if ((got > static_cast<int64_t>(0LL))) {
                  total += got;
                }
                if (((r == static_cast<int64_t>(5LL)) || (r != static_cast<int64_t>(0LL)))) {
                  break;
                }
              }
              (void)(ben::ffi_call1(fn_cancel, handle));
              ben::ffi_write_i64(st_ptr, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL));
              ben::ffi_write_i64(st_ptr, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL));
              (void)(ben::ffi_call1(fn_close, handle));
              if (sane__is_scan_cancelled()) {
                result = ben::String("ERR\tThe scan was cancelled.");
              } else {
                auto lines = h;
                if (((bpl > static_cast<int64_t>(0LL)) && (total > static_cast<int64_t>(0LL)))) {
                  lines = (total / bpl);
                }
                if ((lines <= static_cast<int64_t>(0LL))) {
                  lines = static_cast<int64_t>(1LL);
                }
                if (ffi__write_ppm(out_path, w, lines, buf, total, fmt, bpl)) {
                  result = (ben::String("OK\t") + ben::to_str(w) + ben::String("\t") + ben::to_str(lines));
                } else {
                  result = (ben::String("ERR\tcould not write ") + ben::to_str(out_path));
                }
              }
              ben::ffi_free(buf);
            } else {
              ben::ffi_write_i64(st_ptr, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL));
              ben::ffi_write_i64(st_ptr, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL));
              (void)(ben::ffi_call1(fn_close, handle));
              result = (ben::String("ERR\tsane_start failed (") + ben::to_str(sane__sane_status_text(st2)) + ben::String(")"));
            }
          } else {
            result = (ben::String("ERR\tcould not open scanner (") + ben::to_str(sane__sane_status_text(st)) + ben::String(")"));
          }
          (void)(ben::ffi_call0(fn_exit));
        }
        ben::ffi_free(ver_ptr);
        ben::ffi_free(h_ptr);
        ben::ffi_free(p_ptr);
        ben::ffi_free(got_ptr);
      }
    }
  }
  BEN_TRACE_LINE(663);
  return result;
}

ben::Array<SaneOpt> sane__default_scanner_options() {
  BEN_TRACE_FN("sane__default_scanner_options", "src/sane.ben", 665);
  BEN_TRACE_LINE(666);
  ben::Array<SaneOpt> opts;
  BEN_TRACE_LINE(667);
  opts.push_back(SaneOpt{static_cast<int64_t>(1LL), ben::String("source"), ben::String("Source"), ben::String("Flatbed or Automatic Document Feeder"), ben::String("string"), ben::String(""), ben::String("Flatbed (glass)"), true, true, false, 0.0, 0.0, 0.0, false, ben::make_arr_or_tup(ben::String("Flatbed (glass)"), ben::String("Document feeder"), ben::String("Document feeder, both sides"))});
  BEN_TRACE_LINE(668);
  opts.push_back(SaneOpt{static_cast<int64_t>(2LL), ben::String("mode"), ben::String("Kind"), ben::String("Colour, Gray, or Text"), ben::String("string"), ben::String(""), ben::String("Colour"), true, true, false, 0.0, 0.0, 0.0, false, ben::make_arr_or_tup(ben::String("Colour"), ben::String("Gray (black and white photo)"), ben::String("Text (pure black and white)"))});
  BEN_TRACE_LINE(669);
  opts.push_back(SaneOpt{static_cast<int64_t>(3LL), ben::String("resolution"), ben::String("Resolution"), ben::String("Scan DPI"), ben::String("int"), ben::String("dpi"), ben::String("300"), true, true, false, 75.0, 1200.0, 1.0, true, ben::make_arr_or_tup(ben::String("75"), ben::String("150"), ben::String("300"), ben::String("600"))});
  BEN_TRACE_LINE(670);
  opts.push_back(SaneOpt{static_cast<int64_t>(4LL), ben::String("br-x"), ben::String("Bottom-right X"), ben::String("Scan glass width in mm"), ben::String("fixed"), ben::String("mm"), ben::String("216"), true, true, false, 0.0, 216.0, 1.0, true, {}});
  BEN_TRACE_LINE(671);
  opts.push_back(SaneOpt{static_cast<int64_t>(5LL), ben::String("br-y"), ben::String("Bottom-right Y"), ben::String("Scan glass height in mm"), ben::String("fixed"), ben::String("mm"), ben::String("297"), true, true, false, 0.0, 297.0, 1.0, true, {}});
  BEN_TRACE_LINE(672);
  return opts;
}

