#include "ben_common.hpp"

void SheafController__show_toast(SheafController& self, const ben::String& msg, bool is_err, const ben::String& file_path) {
  BEN_TRACE_FN("SheafController__show_toast", "src/controller.ben", 170);
  BEN_TRACE_LINE(171);
  self.toast_msg = msg;
  BEN_TRACE_LINE(172);
  self.toast_error = is_err;
  BEN_TRACE_LINE(173);
  self.toast_file = file_path;
  BEN_TRACE_LINE(174);
  auto now = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(175);
  int64_t dur = static_cast<int64_t>(4000LL);
  BEN_TRACE_LINE(176);
  if ((!file_path.empty())) {
    dur = static_cast<int64_t>(12000LL);
  } else {
    if (is_err) {
      dur = static_cast<int64_t>(9000LL);
    }
  }
  BEN_TRACE_LINE(180);
  self.toast_until_ms = (now + dur);
}

void SheafController__clear_toast(SheafController& self) {
  BEN_TRACE_FN("SheafController__clear_toast", "src/controller.ben", 182);
  BEN_TRACE_LINE(183);
  self.toast_msg = ben::String("");
  BEN_TRACE_LINE(184);
  self.toast_error = false;
  BEN_TRACE_LINE(185);
  self.toast_file = ben::String("");
  BEN_TRACE_LINE(186);
  self.toast_until_ms = static_cast<int64_t>(0LL);
}

void SheafController__recover_session(SheafController& self) {
  BEN_TRACE_FN("SheafController__recover_session", "src/controller.ben", 188);
  BEN_TRACE_LINE(189);
  auto n = pages__page_store_recover(self.store);
  BEN_TRACE_LINE(190);
  if ((n > static_cast<int64_t>(0LL))) {
    if ((n == static_cast<int64_t>(1LL))) {
      SheafController__show_toast(self, ben::String("Your unsaved page from last time is back."), false, ben::String(""));
    } else {
      SheafController__show_toast(self, (ben::String("Your ") + ben::to_str(n) + ben::String(" unsaved pages from last time are back.")), false, ben::String(""));
    }
  }
  BEN_TRACE_LINE(195);
  ben::Unit{};
}

void SheafController__toggle_straighten(SheafController& self) {
  BEN_TRACE_FN("SheafController__toggle_straighten", "src/controller.ben", 197);
  BEN_TRACE_LINE(198);
  self.settings.auto_straighten = (!self.settings.auto_straighten);
  BEN_TRACE_LINE(199);
  settings__settings_save(self.settings);
}

void SheafController__toggle_crop(SheafController& self) {
  BEN_TRACE_FN("SheafController__toggle_crop", "src/controller.ben", 201);
  BEN_TRACE_LINE(202);
  self.settings.auto_crop = (!self.settings.auto_crop);
  BEN_TRACE_LINE(203);
  settings__settings_save(self.settings);
}

void SheafController__toggle_advanced(SheafController& self) {
  BEN_TRACE_FN("SheafController__toggle_advanced", "src/controller.ben", 205);
  BEN_TRACE_LINE(206);
  self.settings.show_advanced = (!self.settings.show_advanced);
  BEN_TRACE_LINE(207);
  settings__settings_save(self.settings);
}

void SheafController__select_device(SheafController& self, int64_t idx) {
  BEN_TRACE_FN("SheafController__select_device", "src/controller.ben", 209);
  BEN_TRACE_LINE(210);
  if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(self.scanner.devices)))) {
    auto d = self.scanner.devices[idx];
    ScannerSession__open_device(self.scanner, d.name);
    self.settings.last_device = d.name;
    settings__settings_save(self.settings);
  }
}

void SheafController__do_preview(SheafController& self) {
  BEN_TRACE_FN("SheafController__do_preview", "src/controller.ben", 216);
  BEN_TRACE_LINE(217);
  if ((self.scanner.device.empty() || self.scanner.busy)) {
    return;
  }
  BEN_TRACE_LINE(219);
  self.scanner.busy = true;
  BEN_TRACE_LINE(220);
  self.scanner.busy_kind = ben::String("preview");
  BEN_TRACE_LINE(221);
  self.scanner.status = ben::String("Making an overview…");
  BEN_TRACE_LINE(222);
  auto res = sane__scan_with_options(self.scanner.device, ben::String("Flatbed (glass)"), self.scanner.mode_val, static_cast<int64_t>(75LL), 0.0, 0.0, 1.0, 1.0, static_cast<double>(self.scanner.glass_w_mm), static_cast<double>(self.scanner.glass_h_mm), ben::String("/tmp"), ben::String("sheaf_ben_preview"), false, self.scanner.options);
  BEN_TRACE_LINE(223);
  self.scanner.busy = false;
  BEN_TRACE_LINE(224);
  self.scanner.busy_kind = ben::String("");
  BEN_TRACE_LINE(225);
  if (ScannerSession__is_feeder(self.scanner)) {
    self.scanner.status = ben::String("Document feeder");
  } else {
    self.scanner.status = ben::String("Ready");
  }
  BEN_TRACE_LINE(229);
  if (ben::str_starts_with(res, ben::String("OK\t"))) {
    auto entries = ben::str_split(ben::ben_slice(res, static_cast<int64_t>(3LL), static_cast<int64_t>(res.size())), ben::String("|"));
    if ((!entries.empty())) {
      auto cols = ben::str_split(ben::get_idx<0>(entries), ben::String(","));
      if ((__ben_field_or_len(cols) >= static_cast<int64_t>(3LL))) {
        auto out_p = ben::get_idx<2>(cols);
        auto img = imgproc__ppm_load(out_p, static_cast<int64_t>(75LL));
        auto disp_p = ben::String("/tmp/sheaf_ben_preview_disp.ppm");
        if (imgproc__ppm_save_opt(img, disp_p, true)) {
          self.scanner.preview_path = ben::move(disp_p);
        } else {
          self.scanner.preview_path = ben::move(out_p);
        }
        auto cb = imgproc__content_bounds(img);
        if (cb.valid) {
          self.scanner.preview_bounds_set = true;
          self.scanner.pb_x0 = cb.x0;
          self.scanner.pb_y0 = cb.y0;
          self.scanner.pb_x1 = cb.x1;
          self.scanner.pb_y1 = cb.y1;
        } else {
          self.scanner.preview_bounds_set = false;
        }
      }
    }
  } else {
    SheafController__show_toast(self, (ben::String("The overview failed: ") + ben::to_str(res)), true, ben::String(""));
  }
}

void SheafController__do_scan(SheafController& self) {
  BEN_TRACE_FN("SheafController__do_scan", "src/controller.ben", 253);
  BEN_TRACE_LINE(254);
  if ((self.scanner.device.empty() || self.scanner.busy)) {
    return;
  }
  BEN_TRACE_LINE(256);
  self.scanner.busy = true;
  BEN_TRACE_LINE(257);
  self.scanner.busy_kind = ben::String("scan");
  BEN_TRACE_LINE(258);
  self.scanner.progress = static_cast<int64_t>(50LL);
  BEN_TRACE_LINE(259);
  self.scanner.status = ben::String("Scanning…");
  BEN_TRACE_LINE(260);
  (void)(fs__mkdir_p(self.store.dir));
  BEN_TRACE_LINE(261);
  auto res = ScannerSession__feeder_loop(self.scanner, self.store.dir, (ben::String("scan_") + ben::to_str(self.store.next_id)));
  BEN_TRACE_LINE(262);
  self.scanner.busy = false;
  BEN_TRACE_LINE(263);
  self.scanner.busy_kind = ben::String("");
  BEN_TRACE_LINE(264);
  self.scanner.progress = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(265);
  if (ScannerSession__is_feeder(self.scanner)) {
    self.scanner.status = ben::String("Document feeder");
  } else {
    self.scanner.status = ben::String("Ready");
  }
  BEN_TRACE_LINE(269);
  if (ben::str_starts_with(res, ben::String("OK\t"))) {
    auto entries = ben::str_split(ben::ben_slice(res, static_cast<int64_t>(3LL), static_cast<int64_t>(res.size())), ben::String("|"));
    ben::Array<ben::String> p_paths;
    ben::Array<int64_t> p_ws;
    ben::Array<int64_t> p_hs;
    { auto __ben_iter = entries;
    for (const auto& ent : __ben_iter) {
      auto cols = ben::str_split(ent, ben::String(","));
      if ((__ben_field_or_len(cols) >= static_cast<int64_t>(3LL))) {
        auto w = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(cols))), static_cast<int64_t>(800LL));
        auto h = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(cols))), static_cast<int64_t>(1100LL));
        auto pp = ben::get_idx<2>(cols);
        if ((self.settings.auto_straighten || self.settings.auto_crop)) {
          auto img = imgproc__ppm_load(pp, self.scanner.dpi_val);
          if (((img.width > static_cast<int64_t>(0LL)) && (img.height > static_cast<int64_t>(0LL)))) {
            auto changed = false;
            if (self.settings.auto_straighten) {
              auto dimg = imgproc__deskew(img);
              if ((dimg.width > static_cast<int64_t>(0LL))) {
                img = dimg;
                changed = true;
              }
            }
            if (self.settings.auto_crop) {
              auto cimg = imgproc__autocrop(img);
              if (((cimg.width != img.width) || (cimg.height != img.height))) {
                img = cimg;
                changed = true;
              }
            }
            if (changed) {
              (void)(imgproc__ppm_save(img, pp));
              w = img.width;
              h = img.height;
            }
          }
        }
        p_paths.push_back(pp);
        p_ws.push_back(w);
        p_hs.push_back(h);
      }
    } }
    auto added = pages__page_store_add_batch(self.store, p_paths, p_ws, p_hs, self.scanner.dpi_val);
    if ((added > static_cast<int64_t>(1LL))) {
      SheafController__show_toast(self, (ben::to_str(added) + ben::String(" pages scanned.")), false, ben::String(""));
    }
  } else {
    SheafController__show_toast(self, (ben::String("Scan failed: ") + ben::to_str(res)), true, ben::String(""));
  }
}

void SheafController__edit_page_at(SheafController& self, int64_t idx, const ben::String& op) {
  BEN_TRACE_FN("SheafController__edit_page_at", "src/controller.ben", 307);
  BEN_TRACE_LINE(308);
  auto msg = pages__page_store_edit(self.store, idx, op);
  BEN_TRACE_LINE(309);
  if (((op == ben::String("straighten")) || (op == ben::String("autocrop")))) {
    if ((ben::contains_any(msg, ben::String("straight")) || ben::contains_any(msg, ben::String("empty border")))) {
      SheafController__show_toast(self, msg, false, ben::String(""));
    }
  } else {
    if (ben::str_starts_with(msg, ben::String("Couldn't"))) {
      SheafController__show_toast(self, msg, true, ben::String(""));
    }
  }
  BEN_TRACE_LINE(314);
  self.cropping = false;
}

void SheafController__edit_current_page(SheafController& self, const ben::String& op) {
  BEN_TRACE_FN("SheafController__edit_current_page", "src/controller.ben", 316);
  BEN_TRACE_LINE(317);
  SheafController__edit_page_at(self, self.store.current, op);
}

void SheafController__delete_current_page(SheafController& self) {
  BEN_TRACE_FN("SheafController__delete_current_page", "src/controller.ben", 319);
  BEN_TRACE_LINE(320);
  auto n = pages__page_store_delete_targets(self.store);
  BEN_TRACE_LINE(321);
  if (((n > static_cast<int64_t>(0LL)) && self.store.pages.empty())) {
    self.view_tab = static_cast<int64_t>(0LL);
  }
}

void SheafController__move_current_page(SheafController& self, int64_t delta) {
  BEN_TRACE_FN("SheafController__move_current_page", "src/controller.ben", 324);
  BEN_TRACE_LINE(325);
  (void)(pages__page_store_move(self.store, delta));
}

void SheafController__undo(SheafController& self) {
  BEN_TRACE_FN("SheafController__undo", "src/controller.ben", 327);
  BEN_TRACE_LINE(328);
  auto msg = pages__page_store_undo(self.store);
  BEN_TRACE_LINE(329);
  if ((!msg.empty())) {
    if (self.store.pages.empty()) {
      self.view_tab = static_cast<int64_t>(0LL);
    }
  }
}

void SheafController__select_all_pages(SheafController& self) {
  BEN_TRACE_FN("SheafController__select_all_pages", "src/controller.ben", 333);
  BEN_TRACE_LINE(334);
  auto i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(335);
  while ((i < __ben_field_or_len(self.store.pages))) {
    auto p = self.store.pages[i];
    p.selected = true;
    self.store.pages.set(i, p);
    i += static_cast<int64_t>(1LL);
  }
}

void SheafController__save_pages(SheafController& self, const ben::String& name) {
  BEN_TRACE_FN("SheafController__save_pages", "src/controller.ben", 341);
  BEN_TRACE_LINE(342);
  auto use_name = name.trim();
  BEN_TRACE_LINE(343);
  if (use_name.empty()) {
    use_name = self.save_name.trim();
  }
  BEN_TRACE_LINE(345);
  if (use_name.empty()) {
    use_name = controller__format_suggested_name(self.settings.name_pattern);
  }
  BEN_TRACE_LINE(347);
  auto use_fmt = self.save_format;
  BEN_TRACE_LINE(348);
  if (use_fmt.empty()) {
    use_fmt = self.settings.format;
  }
  BEN_TRACE_LINE(350);
  auto use_dir = self.save_folder;
  BEN_TRACE_LINE(351);
  if (use_dir.empty()) {
    use_dir = self.settings.save_folder;
  }
  BEN_TRACE_LINE(353);
  ben::Array<PageInfo> list_to_save;
  BEN_TRACE_LINE(354);
  { auto __ben_iter = self.store.pages;
  for (const auto& p : __ben_iter) {
    if (p.selected) {
      list_to_save.push_back(p);
    }
  } }
  BEN_TRACE_LINE(357);
  if (list_to_save.empty()) {
    list_to_save = self.store.pages;
  }
  BEN_TRACE_LINE(359);
  auto opts = ExportOptions{use_fmt, self.save_quality, self.save_ocr, self.settings.ocr_language};
  BEN_TRACE_LINE(360);
  auto dest = export__export_save(list_to_save, use_dir, use_name, opts);
  BEN_TRACE_LINE(361);
  if ((!dest.empty())) {
    self.store.dirty = false;
    pages__page_store_keep(self.store);
    self.active_sheet = ben::String("");
    self.focused_field = ben::String("");
    auto fname = controller___basename(dest);
    if (((use_fmt == ben::String("pdf")) || (__ben_field_or_len(list_to_save) <= static_cast<int64_t>(1LL)))) {
      SheafController__show_toast(self, (ben::String("Saved “") + ben::to_str(fname) + ben::String("”.")), false, dest);
    } else {
      auto dir_base = controller___basename(use_dir);
      SheafController__show_toast(self, (ben::String("Saved ") + ben::to_str(__ben_field_or_len(list_to_save)) + ben::String(" files in ") + ben::to_str(dir_base) + ben::String(".")), false, dest);
    }
    auto is_test = (!ben::or_else(ben::env_get(ben::String("SHEAF_TEST")), ben::String("")).empty());
    auto is_shot = ((!ben::or_else(ben::env_get(ben::String("BENUI_SCREENSHOT")), ben::String("")).empty()) || (!ben::or_else(ben::env_get(ben::String("SHEAF_SCREENSHOT")), ben::String("")).empty()));
    if (((!is_test) && (!is_shot))) {
      if ((self.settings.after_save == ben::String("open"))) {
        desktop__open_file(dest);
      } else {
        if ((self.settings.after_save == ben::String("grove"))) {
          desktop__show_in_file_manager(dest);
        }
      }
    }
    if (self.after_save_quit) {
      self.should_quit = true;
    }
  } else {
    SheafController__show_toast(self, (ben::String("Couldn't save: failed to write in ") + ben::to_str(use_dir)), true, ben::String(""));
  }
}

void SheafController__open_sheet(SheafController& self, const ben::String& sheet_name) {
  BEN_TRACE_FN("SheafController__open_sheet", "src/controller.ben", 384);
  BEN_TRACE_LINE(385);
  self.open_menu = ben::String("");
  BEN_TRACE_LINE(386);
  self.open_submenu = ben::String("");
  BEN_TRACE_LINE(387);
  self.sheet_scroll = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(388);
  self.focused_field = ben::String("");
  BEN_TRACE_LINE(389);
  if ((sheet_name == ben::String("save"))) {
    self.save_format = self.settings.format;
    self.save_quality = self.settings.jpeg_quality;
    self.save_ocr = (self.settings.ocr && (!export__ocr_languages().empty()));
    self.save_folder = self.settings.save_folder;
    if (self.save_folder.empty()) {
      self.save_folder = settings__user_dir(ben::String("DOCUMENTS"));
    }
    self.save_name = controller__format_suggested_name(self.settings.name_pattern);
    self.focused_field = ben::String("save_name");
  } else {
    if ((sheet_name == ben::String("help"))) {
      self.help_tab = static_cast<int64_t>(0LL);
      self.help_search = ben::String("");
      self.focused_field = ben::String("help_search");
      self.active_sheet = ben::String("help");
      return;
    } else {
      if ((sheet_name == ben::String("shortcuts"))) {
        self.help_tab = static_cast<int64_t>(1LL);
        self.help_search = ben::String("");
        self.focused_field = ben::String("help_search");
        self.active_sheet = ben::String("shortcuts");
        return;
      } else {
        if ((sheet_name == ben::String("welcome"))) {
          self.welcome_step = static_cast<int64_t>(0LL);
        } else {
          if ((sheet_name == ben::String("settings"))) {
            self.focused_field = ben::String("");
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(414);
  self.active_sheet = sheet_name;
}

void SheafController__close_sheet(SheafController& self) {
  BEN_TRACE_FN("SheafController__close_sheet", "src/controller.ben", 416);
  BEN_TRACE_LINE(417);
  self.open_menu = ben::String("");
  BEN_TRACE_LINE(418);
  self.open_submenu = ben::String("");
  BEN_TRACE_LINE(419);
  self.sheet_scroll = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(420);
  self.focused_field = ben::String("");
  BEN_TRACE_LINE(421);
  self.after_save_quit = false;
  BEN_TRACE_LINE(422);
  if (((self.active_sheet == ben::String("welcome")) && (!self.settings.welcomed))) {
    self.settings.welcomed = true;
    settings__settings_save(self.settings);
  }
  BEN_TRACE_LINE(425);
  self.active_sheet = ben::String("");
}

