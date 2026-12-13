#include "ben_common.hpp"

void ScannerSession__refresh(ScannerSession& self) {
  BEN_TRACE_FN("ScannerSession__refresh", "src/scanner.ben", 121);
  BEN_TRACE_LINE(122);
  self.searching = true;
  BEN_TRACE_LINE(123);
  self.devices = sane__sane_get_devices();
  BEN_TRACE_LINE(124);
  self.searching = false;
}

void ScannerSession__open_device(ScannerSession& self, const ben::String& name) {
  BEN_TRACE_FN("ScannerSession__open_device", "src/scanner.ben", 126);
  BEN_TRACE_LINE(127);
  self.opening = true;
  BEN_TRACE_LINE(128);
  self.device = name;
  BEN_TRACE_LINE(129);
  self.device_label = name;
  BEN_TRACE_LINE(130);
  { auto __ben_iter = self.devices;
  for (const auto& d : __ben_iter) {
    if ((d.name == name)) {
      self.device_label = d.label;
    }
  } }
  BEN_TRACE_LINE(133);
  auto real_opts = sane__sane_open_options(name);
  BEN_TRACE_LINE(134);
  if (real_opts.empty()) {
    real_opts = sane__default_scanner_options();
  }
  BEN_TRACE_LINE(136);
  self.options = real_opts;
  BEN_TRACE_LINE(137);
  self.has_duplex = false;
  BEN_TRACE_LINE(138);
  self.duplex_opt_name = ben::String("");
  BEN_TRACE_LINE(139);
  self.duplex_val = false;
  BEN_TRACE_LINE(140);
  auto min_x = 0.0;
  BEN_TRACE_LINE(141);
  auto max_x = 0.0;
  BEN_TRACE_LINE(142);
  auto min_y = 0.0;
  BEN_TRACE_LINE(143);
  auto max_y = 0.0;
  BEN_TRACE_LINE(144);
  { auto __ben_iter = real_opts;
  for (const auto& o : __ben_iter) {
    if ((((o.name == ben::String("source")) && o.active) && (!o.value.empty()))) {
      self.source_val = scanner__map_source_label(o.value);
    } else {
      if ((((o.name == ben::String("mode")) && o.active) && (!o.value.empty()))) {
        self.mode_val = scanner__map_mode_label(o.value);
      } else {
        if ((((o.name == ben::String("resolution")) && o.active) && (!o.value.empty()))) {
          auto dval = sane__to_i64(sane__parse_f64_simple(o.value, 150.0));
          if ((dval < static_cast<int64_t>(75LL))) {
            dval = static_cast<int64_t>(150LL);
          }
          self.dpi_val = dval;
        } else {
          if (((o.name == ben::String("br-x")) && o.has_range)) {
            min_x = o.min_val;
            max_x = o.max_val;
          } else {
            if (((o.name == ben::String("br-y")) && o.has_range)) {
              min_y = o.min_val;
              max_y = o.max_val;
            } else {
              if (((o.kind == ben::String("bool")) && ((ben::contains_any(o.name.to_lower(), ben::String("duplex")) || ben::contains_any(o.title.to_lower(), ben::String("duplex"))) || ben::contains_any(o.title.to_lower(), ben::String("both sides"))))) {
                self.has_duplex = o.active;
                self.duplex_opt_name = o.name;
                self.duplex_val = (o.value == ben::String("true"));
              }
            }
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(164);
  if (((max_x > min_x) && (max_y > min_y))) {
    self.glass_w_mm = sane__to_i64((max_x - min_x));
    self.glass_h_mm = sane__to_i64((max_y - min_y));
  } else {
    self.glass_w_mm = static_cast<int64_t>(216LL);
    self.glass_h_mm = static_cast<int64_t>(297LL);
  }
  BEN_TRACE_LINE(170);
  self.preview_path = ben::String("");
  BEN_TRACE_LINE(171);
  self.size_val = ben::String("Whole glass");
  BEN_TRACE_LINE(172);
  self.area_set = false;
  BEN_TRACE_LINE(173);
  self.area_x0 = 0.0;
  BEN_TRACE_LINE(174);
  self.area_y0 = 0.0;
  BEN_TRACE_LINE(175);
  self.area_x1 = 1.0;
  BEN_TRACE_LINE(176);
  self.area_y1 = 1.0;
  BEN_TRACE_LINE(177);
  self.preview_bounds_set = false;
  BEN_TRACE_LINE(178);
  if (ScannerSession__is_feeder(self)) {
    self.status = ben::String("Document feeder");
  } else {
    self.status = ben::String("Ready");
  }
  BEN_TRACE_LINE(182);
  self.opening = false;
}

void ScannerSession__set_option(ScannerSession& self, const ben::String& opt_name, const ben::String& val) {
  BEN_TRACE_FN("ScannerSession__set_option", "src/scanner.ben", 184);
  BEN_TRACE_LINE(185);
  if ((opt_name == ben::String("source"))) {
    self.source_val = scanner__map_source_label(val);
    if (ScannerSession__is_feeder(self)) {
      self.status = ben::String("Document feeder");
    } else {
      self.status = ben::String("Ready");
    }
  } else {
    if ((opt_name == ben::String("mode"))) {
      self.mode_val = scanner__map_mode_label(val);
    } else {
      if ((opt_name == ben::String("resolution"))) {
        auto parts = ben::str_split(val, ben::String(" "));
        self.dpi_val = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(parts))), static_cast<int64_t>(300LL));
      } else {
        if ((opt_name == ben::String("size"))) {
          self.size_val = val;
          if ((val == ben::String("Whole glass"))) {
            self.area_set = false;
            self.area_x0 = 0.0;
            self.area_y0 = 0.0;
            self.area_x1 = 1.0;
            self.area_y1 = 1.0;
          } else {
            auto dims = scanner__preset_dims_mm(val);
            if (((((ben::get_idx<0>(dims) > static_cast<int64_t>(0LL)) && (ben::get_idx<1>(dims) > static_cast<int64_t>(0LL))) && (self.glass_w_mm > static_cast<int64_t>(0LL))) && (self.glass_h_mm > static_cast<int64_t>(0LL)))) {
              auto fx1 = (static_cast<double>(ben::get_idx<0>(dims)) / static_cast<double>(self.glass_w_mm));
              auto fy1 = (static_cast<double>(ben::get_idx<1>(dims)) / static_cast<double>(self.glass_h_mm));
              if ((fx1 > 1.0)) {
                fx1 = 1.0;
              }
              if ((fy1 > 1.0)) {
                fy1 = 1.0;
              }
              self.area_set = true;
              self.area_x0 = 0.0;
              self.area_y0 = 0.0;
              self.area_x1 = ben::move(fx1);
              self.area_y1 = ben::move(fy1);
            }
          }
        } else {
          if (((opt_name == ben::String("duplex")) || (opt_name == self.duplex_opt_name))) {
            self.duplex_val = ((val == ben::String("true")) || (val == ben::String("1")));
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(220);
  auto i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(221);
  while ((i < __ben_field_or_len(self.options))) {
    auto o = self.options[i];
    if ((o.name == opt_name)) {
      o.value = val;
      self.options.set(i, o);
    }
    i += static_cast<int64_t>(1LL);
  }
}

void ScannerSession__set_area(ScannerSession& self, double x0, double y0, double x1, double y1) {
  BEN_TRACE_FN("ScannerSession__set_area", "src/scanner.ben", 228);
  BEN_TRACE_LINE(229);
  self.area_set = true;
  BEN_TRACE_LINE(230);
  self.area_x0 = x0;
  BEN_TRACE_LINE(231);
  self.area_y0 = y0;
  BEN_TRACE_LINE(232);
  self.area_x1 = x1;
  BEN_TRACE_LINE(233);
  self.area_y1 = y1;
  BEN_TRACE_LINE(234);
  self.size_val = ben::String("My selection");
}

void ScannerSession__clear_area(ScannerSession& self) {
  BEN_TRACE_FN("ScannerSession__clear_area", "src/scanner.ben", 236);
  BEN_TRACE_LINE(237);
  self.area_set = false;
  BEN_TRACE_LINE(238);
  self.area_x0 = 0.0;
  BEN_TRACE_LINE(239);
  self.area_y0 = 0.0;
  BEN_TRACE_LINE(240);
  self.area_x1 = 1.0;
  BEN_TRACE_LINE(241);
  self.area_y1 = 1.0;
  BEN_TRACE_LINE(242);
  self.size_val = ben::String("Whole glass");
}

ben::String ScannerSession__opt_value(const ScannerSession& self, const ben::String& opt_name, const ben::String& fallback) {
  BEN_TRACE_FN("ScannerSession__opt_value", "src/scanner.ben", 244);
  BEN_TRACE_LINE(245);
  { auto __ben_iter = self.options;
  for (const auto& o : __ben_iter) {
    if ((o.name == opt_name)) {
      return o.value;
    }
  } }
  BEN_TRACE_LINE(248);
  return fallback;
}

ben::Option<SaneOpt> ScannerSession__find_opt(const ScannerSession& self, const ben::String& opt_name) {
  BEN_TRACE_FN("ScannerSession__find_opt", "src/scanner.ben", 250);
  BEN_TRACE_LINE(251);
  { auto __ben_iter = self.options;
  for (const auto& o : __ben_iter) {
    if ((o.name == opt_name)) {
      return ben::some(o);
    }
  } }
  BEN_TRACE_LINE(254);
  return ben::None;
}

bool ScannerSession__has_usable_opt(const ScannerSession& self, const ben::String& opt_name) {
  BEN_TRACE_FN("ScannerSession__has_usable_opt", "src/scanner.ben", 256);
  BEN_TRACE_LINE(257);
  { auto __ben_iter = self.options;
  for (const auto& o : __ben_iter) {
    if ((o.name == opt_name)) {
      return (o.active && o.settable);
    }
  } }
  BEN_TRACE_LINE(260);
  return false;
}

bool ScannerSession__has_glass(const ScannerSession& self) {
  BEN_TRACE_FN("ScannerSession__has_glass", "src/scanner.ben", 262);
  BEN_TRACE_LINE(263);
  auto has_x = false;
  BEN_TRACE_LINE(264);
  auto has_y = false;
  BEN_TRACE_LINE(265);
  { auto __ben_iter = self.options;
  for (const auto& o : __ben_iter) {
    if (((o.name == ben::String("br-x")) && o.has_range)) {
      has_x = true;
    } else {
      if (((o.name == ben::String("br-y")) && o.has_range)) {
        has_y = true;
      }
    }
  } }
  BEN_TRACE_LINE(270);
  return (has_x && has_y);
}

ben::Array<ben::String> ScannerSession__avail_sources(const ScannerSession& self) {
  BEN_TRACE_FN("ScannerSession__avail_sources", "src/scanner.ben", 272);
  BEN_TRACE_LINE(273);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(274);
  { auto __ben_iter = self.options;
  for (const auto& o : __ben_iter) {
    if (((((o.name == ben::String("source")) && o.active) && o.settable) && (!o.choices.empty()))) {
      { auto __ben_iter = o.choices;
      for (const auto& c : __ben_iter) {
        out.push_back(scanner__map_source_label(c));
      } }
      return out;
    }
  } }
  BEN_TRACE_LINE(279);
  return out;
}

ben::Array<ben::String> ScannerSession__avail_modes(const ScannerSession& self) {
  BEN_TRACE_FN("ScannerSession__avail_modes", "src/scanner.ben", 281);
  BEN_TRACE_LINE(282);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(283);
  { auto __ben_iter = self.options;
  for (const auto& o : __ben_iter) {
    if (((((o.name == ben::String("mode")) && o.active) && o.settable) && (!o.choices.empty()))) {
      { auto __ben_iter = o.choices;
      for (const auto& c : __ben_iter) {
        out.push_back(scanner__map_mode_label(c));
      } }
      return out;
    }
  } }
  BEN_TRACE_LINE(288);
  return out;
}

ben::Array<int64_t> ScannerSession__avail_resolutions(const ScannerSession& self) {
  BEN_TRACE_FN("ScannerSession__avail_resolutions", "src/scanner.ben", 290);
  BEN_TRACE_LINE(291);
  auto common = ben::make_arr_or_tup(static_cast<int64_t>(75LL), static_cast<int64_t>(100LL), static_cast<int64_t>(150LL), static_cast<int64_t>(200LL), static_cast<int64_t>(300LL), static_cast<int64_t>(400LL), static_cast<int64_t>(600LL), static_cast<int64_t>(1200LL), static_cast<int64_t>(2400LL), static_cast<int64_t>(4800LL));
  BEN_TRACE_LINE(292);
  ben::Array<int64_t> out;
  BEN_TRACE_LINE(293);
  { auto __ben_iter = self.options;
  for (const auto& o : __ben_iter) {
    if ((((o.name == ben::String("resolution")) && o.active) && o.settable)) {
      if ((!o.choices.empty())) {
        ben::Array<int64_t> raw;
        { auto __ben_iter = o.choices;
        for (const auto& c : __ben_iter) {
          auto v = sane__to_i64(sane__parse_f64_simple(c, 0.0));
          if ((v > static_cast<int64_t>(0LL))) {
            raw.push_back(v);
          }
        } }
        if ((__ben_field_or_len(raw) > static_cast<int64_t>(12LL))) {
          { auto __ben_iter = raw;
          for (const auto& v : __ben_iter) {
            { auto __ben_iter = common;
            for (const auto& cm : __ben_iter) {
              if ((v == cm)) {
                out.push_back(v);
                break;
              }
            } }
          } }
          if ((!out.empty())) {
            return out;
          }
        }
        return raw;
      }
      if (o.has_range) {
        auto rmin = sane__to_i64(o.min_val);
        auto rmax = sane__to_i64(o.max_val);
        { auto __ben_iter = common;
        for (const auto& cm : __ben_iter) {
          if (((cm >= rmin) && (cm <= rmax))) {
            out.push_back(cm);
          }
        } }
        return out;
      }
    }
  } }
  BEN_TRACE_LINE(317);
  return ben::make_arr_or_tup(static_cast<int64_t>(75LL), static_cast<int64_t>(150LL), static_cast<int64_t>(300LL), static_cast<int64_t>(600LL));
}

ben::Array<ben::String> ScannerSession__avail_sizes(const ScannerSession& self) {
  BEN_TRACE_FN("ScannerSession__avail_sizes", "src/scanner.ben", 319);
  BEN_TRACE_LINE(320);
  ben::Array<ben::String> out = [&]() { auto _v0 = ben::String("Whole glass"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(321);
  if (self.area_set) {
    out.push_back(ben::String("My selection"));
  }
  BEN_TRACE_LINE(323);
  auto presets = ben::make_arr_or_tup(ben::String("A4"), ben::String("US Letter"), ben::String("US Legal"), ben::String("A5"), ben::String("Photo 4×6 in"), ben::String("Photo 5×7 in"), ben::String("Business card"));
  BEN_TRACE_LINE(324);
  auto gw = static_cast<double>(self.glass_w_mm);
  BEN_TRACE_LINE(325);
  auto gh = static_cast<double>(self.glass_h_mm);
  BEN_TRACE_LINE(326);
  { auto __ben_iter = presets;
  for (const auto& p : __ben_iter) {
    auto d = scanner__preset_dims_mm(p);
    if (((static_cast<double>(ben::get_idx<0>(d)) <= (gw + 0.5)) && (static_cast<double>(ben::get_idx<1>(d)) <= (gh + 0.5)))) {
      out.push_back(p);
    }
  } }
  BEN_TRACE_LINE(330);
  return out;
}

bool ScannerSession__is_feeder(const ScannerSession& self) {
  BEN_TRACE_FN("ScannerSession__is_feeder", "src/scanner.ben", 332);
  BEN_TRACE_LINE(333);
  return sane__is_feeder(self.source_val);
}

ben::String ScannerSession__feeder_loop(const ScannerSession& self, const ben::String& out_dir, const ben::String& prefix) {
  BEN_TRACE_FN("ScannerSession__feeder_loop", "src/scanner.ben", 336);
  BEN_TRACE_LINE(337);
  return sane__scan_with_options(self.device, self.source_val, self.mode_val, self.dpi_val, self.area_x0, self.area_y0, self.area_x1, self.area_y1, static_cast<double>(self.glass_w_mm), static_cast<double>(self.glass_h_mm), out_dir, prefix, ScannerSession__is_feeder(self), self.options);
}

ben::String ScannerSession__pixels_text(const ScannerSession& self) {
  BEN_TRACE_FN("ScannerSession__pixels_text", "src/scanner.ben", 339);
  BEN_TRACE_LINE(340);
  auto w_mm = self.glass_w_mm;
  BEN_TRACE_LINE(341);
  auto h_mm = self.glass_h_mm;
  BEN_TRACE_LINE(342);
  if (self.area_set) {
    w_mm = sane__to_i64(((self.area_x1 - self.area_x0) * static_cast<double>(self.glass_w_mm)));
    h_mm = sane__to_i64(((self.area_y1 - self.area_y0) * static_cast<double>(self.glass_h_mm)));
  } else {
    auto dims = scanner__preset_dims_mm(self.size_val);
    if (((ben::get_idx<0>(dims) > static_cast<int64_t>(0LL)) && (ben::get_idx<1>(dims) > static_cast<int64_t>(0LL)))) {
      w_mm = ben::get_idx<0>(dims);
      h_mm = ben::get_idx<1>(dims);
    }
  }
  BEN_TRACE_LINE(350);
  if ((w_mm < static_cast<int64_t>(1LL))) {
    w_mm = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(352);
  if ((h_mm < static_cast<int64_t>(1LL))) {
    h_mm = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(354);
  auto pw = (((w_mm * self.dpi_val) * static_cast<int64_t>(10LL)) / static_cast<int64_t>(254LL));
  BEN_TRACE_LINE(355);
  auto ph = (((h_mm * self.dpi_val) * static_cast<int64_t>(10LL)) / static_cast<int64_t>(254LL));
  BEN_TRACE_LINE(356);
  return (ben::to_str(pw) + ben::String(" × ") + ben::to_str(ph) + ben::String(" pixels (") + ben::to_str(w_mm) + ben::String(" × ") + ben::to_str(h_mm) + ben::String(" mm)"));
}

