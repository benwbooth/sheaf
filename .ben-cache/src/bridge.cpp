#include "ben_common.hpp"

void bridge___step_option(SheafController& ctl, const ben::String& oname, int64_t dir) {
  BEN_TRACE_FN("bridge___step_option", "src/bridge.ben", 10);
  BEN_TRACE_LINE(11);
  { auto __ben_iter = ctl.scanner.options;
  for (const auto& o : __ben_iter) {
    if ((o.name == oname)) {
      if ((!o.choices.empty())) {
        int64_t cur_idx = static_cast<int64_t>(0LL);
        int64_t k = static_cast<int64_t>(0LL);
        while ((k < __ben_field_or_len(o.choices))) {
          if ((o.choices[k] == o.value)) {
            cur_idx = k;
            break;
          }
          k += static_cast<int64_t>(1LL);
        }
        auto nxt = ((cur_idx + dir) % __ben_field_or_len(o.choices));
        if ((nxt < static_cast<int64_t>(0LL))) {
          nxt += __ben_field_or_len(o.choices);
        }
        ScannerSession__set_option(ctl.scanner, oname, o.choices[nxt]);
        return;
      } else {
        if (o.has_range) {
          auto step = o.step_val;
          if ((step <= 0.0)) {
            if ((o.kind == ben::String("int"))) {
              step = 1.0;
            } else {
              step = ((o.max_val - o.min_val) / 20.0);
              if ((step <= 0.0)) {
                step = 0.5;
              }
            }
          }
          auto cur_f = sane__parse_f64_simple(o.value, o.min_val);
          auto nf = (cur_f + (static_cast<double>(dir) * step));
          if ((nf < o.min_val)) {
            nf = o.min_val;
          }
          if ((nf > o.max_val)) {
            nf = o.max_val;
          }
          if ((o.kind == ben::String("int"))) {
            auto ni = sane__to_i64((nf + 0.5));
            ScannerSession__set_option(ctl.scanner, oname, ben::to_str(ni));
          } else {
            auto nt = sane__to_i64(((nf * 10.0) + 0.5));
            ScannerSession__set_option(ctl.scanner, oname, (ben::to_str((nt / static_cast<int64_t>(10LL))) + ben::String(".") + ben::to_str((nt % static_cast<int64_t>(10LL)))));
          }
          return;
        }
      }
    }
  } }
}

void bridge__dispatch(SheafController& ctl, const ben::String& act) {
  BEN_TRACE_FN("bridge__dispatch", "src/bridge.ben", 49);
  BEN_TRACE_LINE(50);
  if (act.empty()) {
    return;
  }
  BEN_TRACE_LINE(52);
  if (((act == ben::String("popup:close")) || (act == ben::String("menu:close")))) {
    ctl.open_menu = ben::String("");
    ctl.open_submenu = ben::String("");
    return;
  }
  BEN_TRACE_LINE(56);
  if ((act == ben::String("menu:toggle_app"))) {
    if ((ctl.open_menu == ben::String("app"))) {
      ctl.open_menu = ben::String("");
      ctl.open_submenu = ben::String("");
    } else {
      ctl.open_menu = ben::String("app");
      ctl.open_submenu = ben::String("");
    }
    return;
  }
  BEN_TRACE_LINE(64);
  if (ben::str_starts_with(act, ben::String("menu:cat:"))) {
    auto cat = ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size()));
    if ((ctl.open_menu != ben::String("app"))) {
      ctl.open_menu = ben::String("app");
    }
    ctl.open_submenu = ben::move(cat);
    return;
  }
  BEN_TRACE_LINE(70);
  if (ben::str_starts_with(act, ben::String("opt:menu:"))) {
    auto oname = ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size()));
    auto key = (ben::String("opt:") + ben::to_str(oname));
    if ((ctl.open_menu == key)) {
      ctl.open_menu = ben::String("");
    } else {
      ctl.open_menu = ben::move(key);
    }
    ctl.open_submenu = ben::String("");
    return;
  }
  BEN_TRACE_LINE(79);
  if (ben::str_starts_with(act, ben::String("combo:"))) {
    auto key = ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size()));
    if ((ctl.open_menu == key)) {
      ctl.open_menu = ben::String("");
    } else {
      ctl.open_menu = ben::move(key);
    }
    ctl.open_submenu = ben::String("");
    return;
  }
  BEN_TRACE_LINE(87);
  ctl.open_menu = ben::String("");
  BEN_TRACE_LINE(88);
  ctl.open_submenu = ben::String("");
  BEN_TRACE_LINE(90);
  if (((act == ben::String("window:close")) || (act == ben::String("quit")))) {
    if (((ctl.store.dirty && (!ctl.store.pages.empty())) && (!ctl.really_close))) {
      SheafController__open_sheet(ctl, ben::String("close"));
    } else {
      ctl.should_quit = true;
    }
  } else {
    if ((act == ben::String("close:confirm"))) {
      ctl.really_close = true;
      ctl.active_sheet = ben::String("");
      pages__page_store_clear_disk(ctl.store);
      ctl.should_quit = true;
    } else {
      if ((act == ben::String("action:close"))) {
        if (((ctl.store.dirty && (!ctl.store.pages.empty())) && (!ctl.really_close))) {
          SheafController__open_sheet(ctl, ben::String("close"));
        } else {
          ctl.should_quit = true;
        }
      } else {
        if ((act == ben::String("save:from_close"))) {
          ctl.after_save_quit = true;
          SheafController__open_sheet(ctl, ben::String("save"));
        } else {
          if ((act == ben::String("toggle:sidebar"))) {
            ctl.sidebar_shown = (!ctl.sidebar_shown);
          } else {
            if ((act == ben::String("tab:scanner"))) {
              ctl.view_tab = static_cast<int64_t>(0LL);
            } else {
              if ((act == ben::String("tab:pages"))) {
                if ((!ctl.store.pages.empty())) {
                  if ((ctl.store.current < static_cast<int64_t>(0LL))) {
                    ctl.store.current = static_cast<int64_t>(0LL);
                  }
                  ctl.view_tab = static_cast<int64_t>(1LL);
                }
              } else {
                if ((act == ben::String("toggle:straighten"))) {
                  SheafController__toggle_straighten(ctl);
                } else {
                  if ((act == ben::String("toggle:crop"))) {
                    SheafController__toggle_crop(ctl);
                  } else {
                    if ((act == ben::String("toggle:advanced"))) {
                      SheafController__toggle_advanced(ctl);
                    } else {
                      if ((act == ben::String("toggle:duplex"))) {
                        auto nxt = (!ctl.scanner.duplex_val);
                        auto val_s = ben::String("false");
                        if (nxt) {
                          val_s = ben::String("true");
                        }
                        auto dname = ctl.scanner.duplex_opt_name;
                        if (dname.empty()) {
                          dname = ben::String("duplex");
                        }
                        ScannerSession__set_option(ctl.scanner, dname, val_s);
                      } else {
                        if ((act == ben::String("refresh:scanners"))) {
                          ScannerSession__refresh(ctl.scanner);
                        } else {
                          if ((act == ben::String("action:overview"))) {
                            SheafController__do_preview(ctl);
                          } else {
                            if ((act == ben::String("action:scan"))) {
                              SheafController__do_scan(ctl);
                            } else {
                              if ((act == ben::String("action:stop"))) {
                                sane__cancel_scan();
                                ctl.scanner.busy = false;
                                ctl.scanner.busy_kind = ben::String("");
                                SheafController__show_toast(ctl, ben::String("Scan stopped."), false, ben::String(""));
                              } else {
                                if ((act == ben::String("action:detect"))) {
                                  if (ctl.scanner.preview_bounds_set) {
                                    ScannerSession__set_area(ctl.scanner, ctl.scanner.pb_x0, ctl.scanner.pb_y0, ctl.scanner.pb_x1, ctl.scanner.pb_y1);
                                  } else {
                                    if ((!ctl.scanner.preview_path.empty())) {
                                      ScannerSession__set_area(ctl.scanner, 0.08, 0.08, 0.92, 0.92);
                                    }
                                  }
                                } else {
                                  if ((act == ben::String("action:wholearea"))) {
                                    ScannerSession__clear_area(ctl.scanner);
                                  } else {
                                    if ((act == ben::String("action:save"))) {
                                      if ((!ctl.store.pages.empty())) {
                                        SheafController__open_sheet(ctl, ben::String("save"));
                                      }
                                    } else {
                                      if ((act == ben::String("save:confirm"))) {
                                        SheafController__save_pages(ctl, ctl.save_name);
                                      } else {
                                        if (ben::str_starts_with(act, ben::String("save:format:"))) {
                                          auto fmt = ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size()));
                                          ctl.save_format = fmt;
                                          ctl.settings.format = ben::move(fmt);
                                          settings__settings_save(ctl.settings);
                                        } else {
                                          if ((act == ben::String("save:ocr"))) {
                                            ctl.save_ocr = (!ctl.save_ocr);
                                            ctl.settings.ocr = ctl.save_ocr;
                                            settings__settings_save(ctl.settings);
                                          } else {
                                            if ((act == ben::String("save:quality:up"))) {
                                              auto q = (ctl.save_quality + static_cast<int64_t>(5LL));
                                              if ((q > static_cast<int64_t>(100LL))) {
                                                q = static_cast<int64_t>(100LL);
                                              }
                                              ctl.save_quality = q;
                                              ctl.settings.jpeg_quality = ben::move(q);
                                              settings__settings_save(ctl.settings);
                                            } else {
                                              if ((act == ben::String("save:quality:down"))) {
                                                auto q = (ctl.save_quality - static_cast<int64_t>(5LL));
                                                if ((q < static_cast<int64_t>(30LL))) {
                                                  q = static_cast<int64_t>(30LL);
                                                }
                                                ctl.save_quality = q;
                                                ctl.settings.jpeg_quality = ben::move(q);
                                                settings__settings_save(ctl.settings);
                                              } else {
                                                if ((act == ben::String("save:browse"))) {
                                                  auto picked = desktop__choose_folder(ctl.save_folder);
                                                  if ((!picked.empty())) {
                                                    ctl.save_folder = picked;
                                                    ctl.settings.save_folder = ben::move(picked);
                                                    settings__settings_save(ctl.settings);
                                                  }
                                                } else {
                                                  if (ben::str_starts_with(act, ben::String("save:folder:"))) {
                                                    auto fld = ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size()));
                                                    ctl.save_folder = fld;
                                                    ctl.settings.save_folder = ben::move(fld);
                                                    settings__settings_save(ctl.settings);
                                                  } else {
                                                    if (ben::str_starts_with(act, ben::String("settings:appearance:"))) {
                                                      auto ap = ben::ben_slice(act, static_cast<int64_t>(20LL), static_cast<int64_t>(act.size()));
                                                      ctl.settings.appearance = ben::move(ap);
                                                      settings__settings_save(ctl.settings);
                                                    } else {
                                                      if (ben::str_starts_with(act, ben::String("settings:after:"))) {
                                                        auto af = ben::ben_slice(act, static_cast<int64_t>(15LL), static_cast<int64_t>(act.size()));
                                                        ctl.settings.after_save = ben::move(af);
                                                        settings__settings_save(ctl.settings);
                                                      } else {
                                                        if ((act == ben::String("settings:ocr"))) {
                                                          ctl.settings.ocr = (!ctl.settings.ocr);
                                                          settings__settings_save(ctl.settings);
                                                        } else {
                                                          if ((act == ben::String("settings:quality_up"))) {
                                                            auto q = (ctl.settings.jpeg_quality + static_cast<int64_t>(5LL));
                                                            if ((q > static_cast<int64_t>(100LL))) {
                                                              q = static_cast<int64_t>(100LL);
                                                            }
                                                            ctl.settings.jpeg_quality = ben::move(q);
                                                            settings__settings_save(ctl.settings);
                                                          } else {
                                                            if ((act == ben::String("settings:quality_down"))) {
                                                              auto q = (ctl.settings.jpeg_quality - static_cast<int64_t>(5LL));
                                                              if ((q < static_cast<int64_t>(30LL))) {
                                                                q = static_cast<int64_t>(30LL);
                                                              }
                                                              ctl.settings.jpeg_quality = ben::move(q);
                                                              settings__settings_save(ctl.settings);
                                                            } else {
                                                              if ((act == ben::String("settings:lang_next"))) {
                                                                auto langs = export__ocr_languages();
                                                                if ((!langs.empty())) {
                                                                  int64_t idx = static_cast<int64_t>(0LL);
                                                                  int64_t k = static_cast<int64_t>(0LL);
                                                                  while ((k < __ben_field_or_len(langs))) {
                                                                    if ((langs[k] == ctl.settings.ocr_language)) {
                                                                      idx = k;
                                                                      break;
                                                                    }
                                                                    k += static_cast<int64_t>(1LL);
                                                                  }
                                                                  auto nxt = ((idx + static_cast<int64_t>(1LL)) % __ben_field_or_len(langs));
                                                                  ctl.settings.ocr_language = langs[nxt];
                                                                  settings__settings_save(ctl.settings);
                                                                }
                                                              } else {
                                                                if ((act == ben::String("settings:browse"))) {
                                                                  auto picked = desktop__choose_folder(ctl.settings.save_folder);
                                                                  if ((!picked.empty())) {
                                                                    ctl.settings.save_folder = ben::move(picked);
                                                                    settings__settings_save(ctl.settings);
                                                                  }
                                                                } else {
                                                                  if ((act == ben::String("action:startover"))) {
                                                                    if ((!ctl.store.pages.empty())) {
                                                                      SheafController__open_sheet(ctl, ben::String("startover"));
                                                                    }
                                                                  } else {
                                                                    if ((act == ben::String("startover:confirm"))) {
                                                                      if ((!ctl.store.pages.empty())) {
                                                                        pages__page_store_clear(ctl.store);
                                                                        ctl.view_tab = static_cast<int64_t>(0LL);
                                                                        ctl.active_sheet = ben::String("");
                                                                      }
                                                                    } else {
                                                                      if ((act == ben::String("action:more"))) {
                                                                        SheafController__open_sheet(ctl, ben::String("options"));
                                                                      } else {
                                                                        if ((act == ben::String("action:help"))) {
                                                                          SheafController__open_sheet(ctl, ben::String("help"));
                                                                        } else {
                                                                          if ((act == ben::String("action:shortcutlist"))) {
                                                                            SheafController__open_sheet(ctl, ben::String("shortcuts"));
                                                                          } else {
                                                                            if ((act == ben::String("action:settings"))) {
                                                                              SheafController__open_sheet(ctl, ben::String("settings"));
                                                                            } else {
                                                                              if ((act == ben::String("action:about"))) {
                                                                                SheafController__open_sheet(ctl, ben::String("about"));
                                                                              } else {
                                                                                if ((act == ben::String("action:welcome"))) {
                                                                                  SheafController__open_sheet(ctl, ben::String("welcome"));
                                                                                } else {
                                                                                  if ((act == ben::String("welcome:next"))) {
                                                                                    if ((ctl.welcome_step < static_cast<int64_t>(3LL))) {
                                                                                      ctl.welcome_step += static_cast<int64_t>(1LL);
                                                                                    } else {
                                                                                      SheafController__close_sheet(ctl);
                                                                                    }
                                                                                  } else {
                                                                                    if ((act == ben::String("welcome:back"))) {
                                                                                      if ((ctl.welcome_step > static_cast<int64_t>(0LL))) {
                                                                                        ctl.welcome_step -= static_cast<int64_t>(1LL);
                                                                                      }
                                                                                    } else {
                                                                                      if ((act == ben::String("welcome:skip"))) {
                                                                                        SheafController__close_sheet(ctl);
                                                                                      } else {
                                                                                        if ((act == ben::String("help:clear_search"))) {
                                                                                          ctl.help_search = ben::String("");
                                                                                          ctl.focused_field = ben::String("help_search");
                                                                                        } else {
                                                                                          if (ben::str_starts_with(act, ben::String("field:"))) {
                                                                                            ctl.focused_field = ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size()));
                                                                                          } else {
                                                                                            if ((act == ben::String("sheet:close"))) {
                                                                                              SheafController__close_sheet(ctl);
                                                                                            } else {
                                                                                              if ((act == ben::String("toast:dismiss"))) {
                                                                                                SheafController__clear_toast(ctl);
                                                                                              } else {
                                                                                                if ((act == ben::String("toast:open"))) {
                                                                                                  auto f = ctl.toast_file;
                                                                                                  SheafController__clear_toast(ctl);
                                                                                                  if ((!f.empty())) {
                                                                                                    desktop__open_file(f);
                                                                                                  }
                                                                                                } else {
                                                                                                  if ((act == ben::String("toast:grove"))) {
                                                                                                    auto f = ctl.toast_file;
                                                                                                    SheafController__clear_toast(ctl);
                                                                                                    if ((!f.empty())) {
                                                                                                      desktop__show_in_file_manager(f);
                                                                                                    }
                                                                                                  } else {
                                                                                                    if ((act == ben::String("action:undo"))) {
                                                                                                      SheafController__undo(ctl);
                                                                                                    } else {
                                                                                                      if ((act == ben::String("action:selectall"))) {
                                                                                                        SheafController__select_all_pages(ctl);
                                                                                                      } else {
                                                                                                        if ((act == ben::String("page:delete"))) {
                                                                                                          SheafController__delete_current_page(ctl);
                                                                                                        } else {
                                                                                                          if ((act == ben::String("page:rotleft"))) {
                                                                                                            SheafController__edit_current_page(ctl, ben::String("rotate:-90"));
                                                                                                          } else {
                                                                                                            if ((act == ben::String("page:rotright"))) {
                                                                                                              SheafController__edit_current_page(ctl, ben::String("rotate:90"));
                                                                                                            } else {
                                                                                                              if ((act == ben::String("page:straighten"))) {
                                                                                                                SheafController__edit_current_page(ctl, ben::String("straighten"));
                                                                                                              } else {
                                                                                                                if ((act == ben::String("page:autocrop"))) {
                                                                                                                  SheafController__edit_current_page(ctl, ben::String("autocrop"));
                                                                                                                } else {
                                                                                                                  if ((act == ben::String("page:crop_toggle"))) {
                                                                                                                    ctl.cropping = (!ctl.cropping);
                                                                                                                  } else {
                                                                                                                    if ((act == ben::String("page:crop_apply"))) {
                                                                                                                      SheafController__edit_current_page(ctl, (ben::String("crop:") + ben::to_str(ctl.crop_x0) + ben::String(",") + ben::to_str(ctl.crop_y0) + ben::String(",") + ben::to_str(ctl.crop_x1) + ben::String(",") + ben::to_str(ctl.crop_y1)));
                                                                                                                    } else {
                                                                                                                      if ((act == ben::String("page:crop_cancel"))) {
                                                                                                                        ctl.cropping = false;
                                                                                                                      } else {
                                                                                                                        if ((act == ben::String("page:moveup"))) {
                                                                                                                          SheafController__move_current_page(ctl, (-static_cast<int64_t>(1LL)));
                                                                                                                        } else {
                                                                                                                          if ((act == ben::String("page:movedown"))) {
                                                                                                                            SheafController__move_current_page(ctl, static_cast<int64_t>(1LL));
                                                                                                                          } else {
                                                                                                                            if ((act == ben::String("page:prev"))) {
                                                                                                                              if ((ctl.store.current > static_cast<int64_t>(0LL))) {
                                                                                                                                ctl.store.current -= static_cast<int64_t>(1LL);
                                                                                                                              }
                                                                                                                            } else {
                                                                                                                              if ((act == ben::String("page:next"))) {
                                                                                                                                if (((ctl.store.current + static_cast<int64_t>(1LL)) < __ben_field_or_len(ctl.store.pages))) {
                                                                                                                                  ctl.store.current += static_cast<int64_t>(1LL);
                                                                                                                                }
                                                                                                                              } else {
                                                                                                                                if (ben::str_starts_with(act, ben::String("page:rotleft_at:"))) {
                                                                                                                                  auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(16LL), static_cast<int64_t>(act.size())))), (-static_cast<int64_t>(1LL)));
                                                                                                                                  SheafController__edit_page_at(ctl, idx, ben::String("rotate:-90"));
                                                                                                                                } else {
                                                                                                                                  if (ben::str_starts_with(act, ben::String("page:rotright_at:"))) {
                                                                                                                                    auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(17LL), static_cast<int64_t>(act.size())))), (-static_cast<int64_t>(1LL)));
                                                                                                                                    SheafController__edit_page_at(ctl, idx, ben::String("rotate:90"));
                                                                                                                                  } else {
                                                                                                                                    if (ben::str_starts_with(act, ben::String("page:delete_at:"))) {
                                                                                                                                      auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(15LL), static_cast<int64_t>(act.size())))), (-static_cast<int64_t>(1LL)));
                                                                                                                                      if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(ctl.store.pages)))) {
                                                                                                                                        ctl.store.current = ben::move(idx);
                                                                                                                                        SheafController__delete_current_page(ctl);
                                                                                                                                      }
                                                                                                                                    } else {
                                                                                                                                      if (ben::str_starts_with(act, ben::String("page:select:"))) {
                                                                                                                                        auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size())))), (-static_cast<int64_t>(1LL)));
                                                                                                                                        if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(ctl.store.pages)))) {
                                                                                                                                          auto k = static_cast<int64_t>(0LL);
                                                                                                                                          while ((k < __ben_field_or_len(ctl.store.pages))) {
                                                                                                                                            auto p = ctl.store.pages[k];
                                                                                                                                            p.selected = (k == idx);
                                                                                                                                            ctl.store.pages.set(k, p);
                                                                                                                                            k += static_cast<int64_t>(1LL);
                                                                                                                                          }
                                                                                                                                          ctl.store.current = ben::move(idx);
                                                                                                                                        }
                                                                                                                                      } else {
                                                                                                                                        if (ben::str_starts_with(act, ben::String("page:open:"))) {
                                                                                                                                          auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(10LL), static_cast<int64_t>(act.size())))), (-static_cast<int64_t>(1LL)));
                                                                                                                                          if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(ctl.store.pages)))) {
                                                                                                                                            auto k = static_cast<int64_t>(0LL);
                                                                                                                                            while ((k < __ben_field_or_len(ctl.store.pages))) {
                                                                                                                                              auto p = ctl.store.pages[k];
                                                                                                                                              p.selected = (k == idx);
                                                                                                                                              ctl.store.pages.set(k, p);
                                                                                                                                              k += static_cast<int64_t>(1LL);
                                                                                                                                            }
                                                                                                                                            ctl.store.current = ben::move(idx);
                                                                                                                                            ctl.view_tab = static_cast<int64_t>(1LL);
                                                                                                                                          }
                                                                                                                                        } else {
                                                                                                                                          if ((act == ben::String("selbox:shrink"))) {
                                                                                                                                            ScannerSession__set_area(ctl.scanner, 0.12, 0.12, 0.88, 0.88);
                                                                                                                                          } else {
                                                                                                                                            if ((act == ben::String("selbox:expand"))) {
                                                                                                                                              ScannerSession__set_area(ctl.scanner, 0.04, 0.04, 0.96, 0.96);
                                                                                                                                            } else {
                                                                                                                                              if ((act == ben::String("selbox:clear"))) {
                                                                                                                                                ScannerSession__clear_area(ctl.scanner);
                                                                                                                                              } else {
                                                                                                                                                if (ben::str_starts_with(act, ben::String("device:"))) {
                                                                                                                                                  auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(7LL), static_cast<int64_t>(act.size())))), (-static_cast<int64_t>(1LL)));
                                                                                                                                                  SheafController__select_device(ctl, idx);
                                                                                                                                                } else {
                                                                                                                                                  if (ben::str_starts_with(act, ben::String("set:source:"))) {
                                                                                                                                                    ScannerSession__set_option(ctl.scanner, ben::String("source"), ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())));
                                                                                                                                                  } else {
                                                                                                                                                    if (ben::str_starts_with(act, ben::String("set:mode:"))) {
                                                                                                                                                      ScannerSession__set_option(ctl.scanner, ben::String("mode"), ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size())));
                                                                                                                                                    } else {
                                                                                                                                                      if (ben::str_starts_with(act, ben::String("set:resolution:"))) {
                                                                                                                                                        ScannerSession__set_option(ctl.scanner, ben::String("resolution"), ben::ben_slice(act, static_cast<int64_t>(15LL), static_cast<int64_t>(act.size())));
                                                                                                                                                      } else {
                                                                                                                                                        if (ben::str_starts_with(act, ben::String("set:size:"))) {
                                                                                                                                                          ScannerSession__set_option(ctl.scanner, ben::String("size"), ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size())));
                                                                                                                                                        } else {
                                                                                                                                                          if (ben::str_starts_with(act, ben::String("opt:toggle:"))) {
                                                                                                                                                            auto oname = ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size()));
                                                                                                                                                            auto cur = ScannerSession__opt_value(ctl.scanner, oname, ben::String("false"));
                                                                                                                                                            auto nv = ben::String("true");
                                                                                                                                                            if ((cur == ben::String("true"))) {
                                                                                                                                                              nv = ben::String("false");
                                                                                                                                                            }
                                                                                                                                                            ScannerSession__set_option(ctl.scanner, oname, nv);
                                                                                                                                                          } else {
                                                                                                                                                            if (ben::str_starts_with(act, ben::String("opt:cycle:"))) {
                                                                                                                                                              bridge___step_option(ctl, ben::ben_slice(act, static_cast<int64_t>(10LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(1LL));
                                                                                                                                                            } else {
                                                                                                                                                              if (ben::str_starts_with(act, ben::String("opt:inc:"))) {
                                                                                                                                                                bridge___step_option(ctl, ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(1LL));
                                                                                                                                                              } else {
                                                                                                                                                                if (ben::str_starts_with(act, ben::String("opt:dec:"))) {
                                                                                                                                                                  bridge___step_option(ctl, ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size())), (-static_cast<int64_t>(1LL)));
                                                                                                                                                                } else {
                                                                                                                                                                  if (ben::str_starts_with(act, ben::String("opt:btn:"))) {
                                                                                                                                                                    ScannerSession__set_option(ctl.scanner, ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size())), ben::String("true"));
                                                                                                                                                                  } else {
                                                                                                                                                                    if (ben::str_starts_with(act, ben::String("opt:set:"))) {
                                                                                                                                                                      auto rest = ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size()));
                                                                                                                                                                      auto col = ben::str_index_of(rest, ben::String(":"));
                                                                                                                                                                      if ((col >= static_cast<int64_t>(0LL))) {
                                                                                                                                                                        ScannerSession__set_option(ctl.scanner, ben::ben_slice(rest, static_cast<int64_t>(0LL), col), ben::ben_slice(rest, (col + static_cast<int64_t>(1LL)), static_cast<int64_t>(rest.size())));
                                                                                                                                                                      }
                                                                                                                                                                    }
                                                                                                                                                                  }
                                                                                                                                                                }
                                                                                                                                                              }
                                                                                                                                                            }
                                                                                                                                                          }
                                                                                                                                                        }
                                                                                                                                                      }
                                                                                                                                                    }
                                                                                                                                                  }
                                                                                                                                                }
                                                                                                                                              }
                                                                                                                                            }
                                                                                                                                          }
                                                                                                                                        }
                                                                                                                                      }
                                                                                                                                    }
                                                                                                                                  }
                                                                                                                                }
                                                                                                                              }
                                                                                                                            }
                                                                                                                          }
                                                                                                                        }
                                                                                                                      }
                                                                                                                    }
                                                                                                                  }
                                                                                                                }
                                                                                                              }
                                                                                                            }
                                                                                                          }
                                                                                                        }
                                                                                                      }
                                                                                                    }
                                                                                                  }
                                                                                                }
                                                                                              }
                                                                                            }
                                                                                          }
                                                                                        }
                                                                                      }
                                                                                    }
                                                                                  }
                                                                                }
                                                                              }
                                                                            }
                                                                          }
                                                                        }
                                                                      }
                                                                    }
                                                                  }
                                                                }
                                                              }
                                                            }
                                                          }
                                                        }
                                                      }
                                                    }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

