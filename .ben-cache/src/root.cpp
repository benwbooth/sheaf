#include "ben_common.hpp"

ben::String bflag(bool b) {
  BEN_TRACE_FN("bflag", "src/main.ben", 19);
  BEN_TRACE_LINE(20);
  if (b) {
    return ben::String("1");
  }
  BEN_TRACE_LINE(22);
  return ben::String("0");
}

ben::String global_menu_spec(const SheafController& ctl) {
  BEN_TRACE_FN("global_menu_spec", "src/main.ben", 24);
  BEN_TRACE_LINE(25);
  auto has_dev = bflag((!ctl.scanner.device.empty()));
  BEN_TRACE_LINE(26);
  auto has_pages = bflag((!ctl.store.pages.empty()));
  BEN_TRACE_LINE(27);
  auto can_prev = bflag(((!ctl.scanner.device.empty()) && (!ScannerSession__is_feeder(ctl.scanner))));
  BEN_TRACE_LINE(28);
  auto sb_chk = bflag(ctl.sidebar_shown);
  BEN_TRACE_LINE(29);
  auto tab_scan = bflag((ctl.view_tab == static_cast<int64_t>(0LL)));
  BEN_TRACE_LINE(30);
  auto tab_pages = bflag((ctl.view_tab == static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(31);
  ben::Array<ben::String> lines = ben::make_arr_or_tup(ben::String("M\tSheaf"), ben::String("I\taction:about\tAbout Sheaf\t1"), ben::String("S"), ben::String("I\taction:settings\tSettings…\t1"), ben::String("S"), ben::String("I\tquit\tQuit Sheaf\t1"), ben::String("M\tFile"), (ben::String("I\taction:save\tSave…\t") + ben::to_str(has_pages)), ben::String("S"), (ben::String("I\taction:startover\tStart Over…\t") + ben::to_str(has_pages)), ben::String("M\tEdit"), ben::String("I\taction:undo\tUndo\t1"), (ben::String("I\taction:selectall\tSelect All Pages\t") + ben::to_str(has_pages)), (ben::String("I\tpage:delete\tDelete Current Page\t") + ben::to_str(has_pages)), ben::String("M\tScanner"), (ben::String("I\taction:overview\tOverview\t") + ben::to_str(can_prev)), (ben::String("I\taction:scan\tScan\t") + ben::to_str(has_dev)), ben::String("S"), ben::String("I\trefresh:scanners\tLook for Scanners Again\t1"), (ben::String("I\taction:more\tMore Options…\t") + ben::to_str(has_dev)), ben::String("M\tPage"), (ben::String("I\tpage:rotleft\tRotate Left\t") + ben::to_str(has_pages)), (ben::String("I\tpage:rotright\tRotate Right\t") + ben::to_str(has_pages)), (ben::String("I\tpage:straighten\tStraighten\t") + ben::to_str(has_pages)), (ben::String("I\tpage:autocrop\tCrop to Content\t") + ben::to_str(has_pages)), (ben::String("I\tpage:delete\tDelete Page\t") + ben::to_str(has_pages)), ben::String("M\tView"), (ben::String("I\ttoggle:sidebar\tScanner List\t1\t1\t") + ben::to_str(sb_chk)), ben::String("S"), (ben::String("I\ttab:scanner\tScanner\t1\t1\t") + ben::to_str(tab_scan)), (ben::String("I\ttab:pages\tPages\t") + ben::to_str(has_pages) + ben::String("\t1\t") + ben::to_str(tab_pages)), ben::String("M\tHelp"), ben::String("I\taction:help\tSheaf Help\t1"), ben::String("I\taction:shortcutlist\tKeyboard Shortcuts\t1"), ben::String("I\taction:welcome\tWelcome Tour\t1"));
  BEN_TRACE_LINE(68);
  return ben::str_join(lines, ben::String("\n"));
}

ben::String tooltip_for_action(const ben::String& act) {
  BEN_TRACE_FN("tooltip_for_action", "src/main.ben", 70);
  BEN_TRACE_LINE(71);
  if ((act == ben::String("toggle:sidebar"))) {
    return ben::String("Show or hide the scanner list  (Ctrl+Alt+S)");
  }
  BEN_TRACE_LINE(73);
  if ((act == ben::String("action:overview"))) {
    return ben::String("A quick, rough scan of the whole glass  (Ctrl+Shift+P)");
  }
  BEN_TRACE_LINE(75);
  if ((act == ben::String("action:scan"))) {
    return ben::String("Scan  (Ctrl+Return)");
  }
  BEN_TRACE_LINE(77);
  if ((act == ben::String("action:save"))) {
    return ben::String("Save the pages as a PDF or as pictures  (Ctrl+S)");
  }
  BEN_TRACE_LINE(79);
  if ((act == ben::String("menu:toggle_app"))) {
    return ben::String("All menus");
  }
  BEN_TRACE_LINE(81);
  if ((act == ben::String("action:help"))) {
    return ben::String("Sheaf Help  (F1)");
  }
  BEN_TRACE_LINE(83);
  if ((act == ben::String("refresh:scanners"))) {
    return ben::String("Look for scanners again  (F5)");
  }
  BEN_TRACE_LINE(85);
  if ((act == ben::String("page:rotleft"))) {
    return ben::String("Rotate left  (Ctrl+L)");
  }
  BEN_TRACE_LINE(87);
  if ((act == ben::String("page:rotright"))) {
    return ben::String("Rotate right  (Ctrl+R)");
  }
  BEN_TRACE_LINE(89);
  if ((act == ben::String("page:straighten"))) {
    return ben::String("Level a tilted page  (Ctrl+T)");
  }
  BEN_TRACE_LINE(91);
  if ((act == ben::String("page:autocrop"))) {
    return ben::String("Trim the empty border  (Ctrl+K)");
  }
  BEN_TRACE_LINE(93);
  return ben::String("");
}

bool save_shot_to(int64_t canvas, const UiTree& tree, const ben::String& out_path) {
  BEN_TRACE_FN("save_shot_to", "src/main.ben", 95);
  BEN_TRACE_LINE(96);
  ui__render_tree_hovered(canvas, tree, ben::String(""));
  BEN_TRACE_LINE(97);
  if (ben::str_ends_with(out_path, ben::String(".png"))) {
    auto tmp_ppm = (ben::String("/tmp/sheaf_shot_tmp_") + ben::to_str((ben::time_unix_millis() % static_cast<int64_t>(100000LL))) + ben::String(".ppm"));
    if ((!ui__save_ppm(canvas, tmp_ppm))) {
      return false;
    }
    auto img = imgproc__ppm_load(tmp_ppm, static_cast<int64_t>(72LL));
    (void)(fs__remove_file(tmp_ppm));
    if (((img.width <= static_cast<int64_t>(0LL)) || (img.height <= static_cast<int64_t>(0LL)))) {
      return false;
    }
    return export__write_png(img, out_path);
  }
  BEN_TRACE_LINE(106);
  return ui__save_ppm(canvas, out_path);
}

double _parse_f64_tok(const ben::String& s, double fallback) {
  BEN_TRACE_FN("_parse_f64_tok", "src/main.ben", 108);
  BEN_TRACE_LINE(109);
  return sane__parse_f64_simple(s, fallback);
}

double _clamp01(double v) {
  BEN_TRACE_FN("_clamp01", "src/main.ben", 111);
  BEN_TRACE_LINE(112);
  if ((v < 0.0)) {
    return 0.0;
  }
  BEN_TRACE_LINE(114);
  if ((v > 1.0)) {
    return 1.0;
  }
  BEN_TRACE_LINE(116);
  return v;
}

void _update_drag(SheafController& ctl, int64_t mx, int64_t my, int64_t win_w, int64_t win_h) {
  BEN_TRACE_FN("_update_drag", "src/main.ben", 118);
  BEN_TRACE_LINE(119);
  auto th = theme__dark();
  BEN_TRACE_LINE(120);
  int64_t gx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(121);
  int64_t gy = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(122);
  int64_t gw = static_cast<int64_t>(100LL);
  BEN_TRACE_LINE(123);
  int64_t gh = static_cast<int64_t>(100LL);
  BEN_TRACE_LINE(124);
  auto is_scan = ben::str_starts_with(ctl.drag_mode, ben::String("selbox:"));
  BEN_TRACE_LINE(125);
  if (is_scan) {
    auto gr = scan_view__platen_rect(ctl.scanner, ctl.sidebar_shown, th.toolbar_height, th.sidebar_width, th.settings_width, win_w, win_h, th.tray_height);
    gx = gr.x;
    gy = gr.y;
    gw = gr.w;
    gh = gr.h;
  } else {
    if (((ctl.store.current >= static_cast<int64_t>(0LL)) && (ctl.store.current < __ben_field_or_len(ctl.store.pages)))) {
      auto pr = page_view__image_rect(ctl.store.pages[ctl.store.current], ctl.sidebar_shown, th.toolbar_height, th.sidebar_width, win_w, win_h, th.tray_height);
      gx = pr.x;
      gy = pr.y;
      gw = pr.w;
      gh = pr.h;
    }
  }
  BEN_TRACE_LINE(137);
  if (((gw < static_cast<int64_t>(10LL)) || (gh < static_cast<int64_t>(10LL)))) {
    return;
  }
  BEN_TRACE_LINE(139);
  auto fx = _clamp01((static_cast<double>((mx - gx)) / static_cast<double>(gw)));
  BEN_TRACE_LINE(140);
  auto fy = _clamp01((static_cast<double>((my - gy)) / static_cast<double>(gh)));
  BEN_TRACE_LINE(141);
  auto nx0 = ctl.drag_start_x0;
  BEN_TRACE_LINE(142);
  auto ny0 = ctl.drag_start_y0;
  BEN_TRACE_LINE(143);
  auto nx1 = ctl.drag_start_x1;
  BEN_TRACE_LINE(144);
  auto ny1 = ctl.drag_start_y1;
  BEN_TRACE_LINE(145);
  if (ben::str_ends_with(ctl.drag_mode, ben::String(":draw"))) {
    if ((fx < ctl.drag_anchor_x)) {
      nx0 = ben::move(fx);
      nx1 = ctl.drag_anchor_x;
    } else {
      nx0 = ctl.drag_anchor_x;
      nx1 = ben::move(fx);
    }
    if ((fy < ctl.drag_anchor_y)) {
      ny0 = ben::move(fy);
      ny1 = ctl.drag_anchor_y;
    } else {
      ny0 = ctl.drag_anchor_y;
      ny1 = ben::move(fy);
    }
  } else {
    if (ben::str_ends_with(ctl.drag_mode, ben::String(":move"))) {
      auto bw = (ctl.drag_start_x1 - ctl.drag_start_x0);
      auto bh = (ctl.drag_start_y1 - ctl.drag_start_y0);
      auto dx = (fx - ctl.drag_anchor_x);
      auto dy = (fy - ctl.drag_anchor_y);
      if (((nx0 + dx) < 0.0)) {
        dx = (-nx0);
      }
      if (((nx1 + dx) > 1.0)) {
        dx = (1.0 - nx1);
      }
      if (((ny0 + dy) < 0.0)) {
        dy = (-ny0);
      }
      if (((ny1 + dy) > 1.0)) {
        dy = (1.0 - ny1);
      }
      nx0 += dx;
      nx1 = (nx0 + bw);
      ny0 += dy;
      ny1 = (ny0 + bh);
    } else {
      if (ben::str_ends_with(ctl.drag_mode, ben::String(":h:nw"))) {
        nx0 = ben::move(fx);
        ny0 = ben::move(fy);
      } else {
        if (ben::str_ends_with(ctl.drag_mode, ben::String(":h:n"))) {
          ny0 = ben::move(fy);
        } else {
          if (ben::str_ends_with(ctl.drag_mode, ben::String(":h:ne"))) {
            nx1 = ben::move(fx);
            ny0 = ben::move(fy);
          } else {
            if (ben::str_ends_with(ctl.drag_mode, ben::String(":h:e"))) {
              nx1 = ben::move(fx);
            } else {
              if (ben::str_ends_with(ctl.drag_mode, ben::String(":h:se"))) {
                nx1 = ben::move(fx);
                ny1 = ben::move(fy);
              } else {
                if (ben::str_ends_with(ctl.drag_mode, ben::String(":h:s"))) {
                  ny1 = ben::move(fy);
                } else {
                  if (ben::str_ends_with(ctl.drag_mode, ben::String(":h:sw"))) {
                    nx0 = ben::move(fx);
                    ny1 = ben::move(fy);
                  } else {
                    if (ben::str_ends_with(ctl.drag_mode, ben::String(":h:w"))) {
                      nx0 = ben::move(fx);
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
  BEN_TRACE_LINE(195);
  if (((nx1 - nx0) < 0.04)) {
    return;
  }
  BEN_TRACE_LINE(197);
  if (((ny1 - ny0) < 0.04)) {
    return;
  }
  BEN_TRACE_LINE(199);
  if (is_scan) {
    ScannerSession__set_area(ctl.scanner, nx0, ny0, nx1, ny1);
  } else {
    ctl.crop_x0 = ben::move(nx0);
    ctl.crop_y0 = ben::move(ny0);
    ctl.crop_x1 = ben::move(nx1);
    ctl.crop_y1 = ben::move(ny1);
  }
}

void _begin_drag(SheafController& ctl, const ben::String& act, int64_t mx, int64_t my, int64_t win_w, int64_t win_h) {
  BEN_TRACE_FN("_begin_drag", "src/main.ben", 207);
  BEN_TRACE_LINE(208);
  auto th = theme__dark();
  BEN_TRACE_LINE(209);
  auto is_scan = ben::str_starts_with(act, ben::String("selbox:"));
  BEN_TRACE_LINE(210);
  int64_t gx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(211);
  int64_t gy = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(212);
  int64_t gw = static_cast<int64_t>(100LL);
  BEN_TRACE_LINE(213);
  int64_t gh = static_cast<int64_t>(100LL);
  BEN_TRACE_LINE(214);
  if (is_scan) {
    auto gr = scan_view__platen_rect(ctl.scanner, ctl.sidebar_shown, th.toolbar_height, th.sidebar_width, th.settings_width, win_w, win_h, th.tray_height);
    gx = gr.x;
    gy = gr.y;
    gw = gr.w;
    gh = gr.h;
    if ((!ctl.scanner.area_set)) {
      ScannerSession__set_area(ctl.scanner, 0.1, 0.1, 0.9, 0.9);
    }
    ctl.drag_start_x0 = ctl.scanner.area_x0;
    ctl.drag_start_y0 = ctl.scanner.area_y0;
    ctl.drag_start_x1 = ctl.scanner.area_x1;
    ctl.drag_start_y1 = ctl.scanner.area_y1;
  } else {
    if (((ctl.store.current >= static_cast<int64_t>(0LL)) && (ctl.store.current < __ben_field_or_len(ctl.store.pages)))) {
      auto pr = page_view__image_rect(ctl.store.pages[ctl.store.current], ctl.sidebar_shown, th.toolbar_height, th.sidebar_width, win_w, win_h, th.tray_height);
      gx = pr.x;
      gy = pr.y;
      gw = pr.w;
      gh = pr.h;
      ctl.drag_start_x0 = ctl.crop_x0;
      ctl.drag_start_y0 = ctl.crop_y0;
      ctl.drag_start_x1 = ctl.crop_x1;
      ctl.drag_start_y1 = ctl.crop_y1;
    }
  }
  BEN_TRACE_LINE(236);
  auto fx = _clamp01((static_cast<double>((mx - gx)) / static_cast<double>(gw)));
  BEN_TRACE_LINE(237);
  auto fy = _clamp01((static_cast<double>((my - gy)) / static_cast<double>(gh)));
  BEN_TRACE_LINE(238);
  ctl.drag_anchor_x = ben::move(fx);
  BEN_TRACE_LINE(239);
  ctl.drag_anchor_y = ben::move(fy);
  BEN_TRACE_LINE(240);
  if (ben::str_ends_with(act, ben::String(":canvas"))) {
    ctl.drag_mode = (ben::to_str(ben::ben_slice(act, static_cast<int64_t>(0LL), static_cast<int64_t>(7LL))) + ben::String("draw"));
    if ((!is_scan)) {
      ctl.drag_mode = ben::String("pagecrop:draw");
    }
  } else {
    ctl.drag_mode = act;
  }
}

void run_test_steps(SheafController& ctl, int64_t canvas, int64_t win_w, int64_t win_h, const ben::String& shot_path, const ben::String& spec) {
  BEN_TRACE_FN("run_test_steps", "src/main.ben", 247);
  BEN_TRACE_LINE(248);
  if (spec.empty()) {
    return;
  }
  BEN_TRACE_LINE(250);
  auto steps = ben::str_split(spec, ben::String(";"));
  BEN_TRACE_LINE(251);
  { auto __ben_iter = steps;
  for (const auto& raw_s : __ben_iter) {
    auto s = raw_s.trim();
    if (s.empty()) {
      continue;
    }
    auto eq = ben::str_index_of(s, ben::String("="));
    auto cmd = s;
    auto arg = ben::String("");
    if ((eq >= static_cast<int64_t>(0LL))) {
      cmd = ben::ben_slice(s, static_cast<int64_t>(0LL), eq);
      arg = ben::ben_slice(s, (eq + static_cast<int64_t>(1LL)), static_cast<int64_t>(s.size()));
    }
    if ((cmd == ben::String("device"))) {
      if (ctl.scanner.devices.empty()) {
        ScannerSession__refresh(ctl.scanner);
      }
      ScannerSession__open_device(ctl.scanner, arg);
    } else {
      if ((cmd == ben::String("set"))) {
        auto col = ben::str_index_of(arg, ben::String(":"));
        if ((col >= static_cast<int64_t>(0LL))) {
          ScannerSession__set_option(ctl.scanner, ben::ben_slice(arg, static_cast<int64_t>(0LL), col), ben::ben_slice(arg, (col + static_cast<int64_t>(1LL)), static_cast<int64_t>(arg.size())));
        }
      } else {
        if ((cmd == ben::String("preview"))) {
          SheafController__do_preview(ctl);
        } else {
          if ((cmd == ben::String("select"))) {
            auto coords = ben::str_split(arg, ben::String(","));
            if ((__ben_field_or_len(coords) == static_cast<int64_t>(4LL))) {
              ScannerSession__set_area(ctl.scanner, _parse_f64_tok(ben::get_idx<0>(coords), 0.0), _parse_f64_tok(ben::get_idx<1>(coords), 0.0), _parse_f64_tok(ben::get_idx<2>(coords), 1.0), _parse_f64_tok(ben::get_idx<3>(coords), 1.0));
            }
          } else {
            if ((cmd == ben::String("detect"))) {
              bridge__dispatch(ctl, ben::String("action:detect"));
            } else {
              if ((cmd == ben::String("scan"))) {
                SheafController__do_scan(ctl);
              } else {
                if ((cmd == ben::String("page"))) {
                  auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(arg)), static_cast<int64_t>(0LL));
                  bridge__dispatch(ctl, (ben::String("page:open:") + ben::to_str(idx)));
                } else {
                  if ((cmd == ben::String("view"))) {
                    ctl.view_tab = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(arg)), static_cast<int64_t>(0LL));
                  } else {
                    if ((cmd == ben::String("act"))) {
                      bridge__dispatch(ctl, arg);
                    } else {
                      if ((cmd == ben::String("sheet"))) {
                        SheafController__open_sheet(ctl, arg);
                      } else {
                        if ((cmd == ben::String("save"))) {
                          auto parts = ben::str_split(arg, ben::String(","));
                          if ((__ben_field_or_len(parts) >= static_cast<int64_t>(1LL))) {
                            ctl.save_folder = ben::get_idx<0>(parts);
                          }
                          if (((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL)) && (!ben::get_idx<1>(parts).empty()))) {
                            ctl.save_format = ben::get_idx<1>(parts);
                          }
                          if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
                            ctl.save_ocr = (ben::get_idx<2>(parts) == ben::String("ocr"));
                          }
                          SheafController__save_pages(ctl, ben::String("Test"));
                        } else {
                          if ((cmd == ben::String("shot"))) {
                            if ((!shot_path.empty())) {
                              auto sub_p = (ben::to_str(shot_path) + ben::String("-") + ben::to_str(arg));
                              if (ben::str_ends_with(shot_path, ben::String(".png"))) {
                                sub_p = string__replace(shot_path, ben::make_arr_or_tup(ben::String(".png"), (ben::String("-") + ben::to_str(arg) + ben::String(".png"))));
                              } else {
                                if (ben::str_ends_with(shot_path, ben::String(".ppm"))) {
                                  sub_p = string__replace(shot_path, ben::make_arr_or_tup(ben::String(".ppm"), (ben::String("-") + ben::to_str(arg) + ben::String(".ppm"))));
                                }
                              }
                              auto tree = main_window__render(ctl, win_w, win_h);
                              (void)(save_shot_to(canvas, tree, sub_p));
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
  } }
  BEN_TRACE_LINE(306);
  ben::Unit{};
}

bool handle_key(SheafController& ctl, int64_t key_code, const ben::String& ch) {
  BEN_TRACE_FN("handle_key", "src/main.ben", 308);
  BEN_TRACE_LINE(309);
  if ((key_code == static_cast<int64_t>(1LL))) {
    if ((!ctl.drag_mode.empty())) {
      ctl.drag_mode = ben::String("");
      return true;
    }
    if ((!ctl.open_menu.empty())) {
      ctl.open_menu = ben::String("");
      ctl.open_submenu = ben::String("");
      return true;
    }
    if ((!ctl.active_sheet.empty())) {
      SheafController__close_sheet(ctl);
      return true;
    }
    if (ctl.cropping) {
      ctl.cropping = false;
      return true;
    }
    if (ctl.scanner.busy) {
      bridge__dispatch(ctl, ben::String("action:stop"));
      return true;
    }
    if ((ctl.view_tab == static_cast<int64_t>(1LL))) {
      ctl.view_tab = static_cast<int64_t>(0LL);
      return true;
    }
    return false;
  }
  BEN_TRACE_LINE(331);
  if ((!ctl.active_sheet.empty())) {
    if ((ctl.focused_field == ben::String("save_name"))) {
      if ((key_code == static_cast<int64_t>(28LL))) {
        bridge__dispatch(ctl, ben::String("save:confirm"));
        return true;
      }
      ctl.save_name = ui__key_edit(ctl.save_name, key_code, ch);
      return true;
    } else {
      if ((ctl.focused_field == ben::String("settings_pattern"))) {
        if ((key_code == static_cast<int64_t>(28LL))) {
          ctl.focused_field = ben::String("");
          settings__settings_save(ctl.settings);
          return true;
        }
        ctl.settings.name_pattern = ui__key_edit(ctl.settings.name_pattern, key_code, ch);
        settings__settings_save(ctl.settings);
        return true;
      } else {
        if ((ctl.focused_field == ben::String("help_search"))) {
          ctl.help_search = ui__key_edit(ctl.help_search, key_code, ch);
          ctl.sheet_scroll = static_cast<int64_t>(0LL);
          return true;
        }
      }
    }
    return false;
  }
  BEN_TRACE_LINE(351);
  if ((key_code == static_cast<int64_t>(59LL))) {
    bridge__dispatch(ctl, ben::String("action:help"));
    return true;
  }
  BEN_TRACE_LINE(355);
  if ((key_code == static_cast<int64_t>(63LL))) {
    bridge__dispatch(ctl, ben::String("refresh:scanners"));
    return true;
  }
  BEN_TRACE_LINE(359);
  if (((key_code == static_cast<int64_t>(111LL)) || (key_code == static_cast<int64_t>(14LL)))) {
    bridge__dispatch(ctl, ben::String("page:delete"));
    return true;
  }
  BEN_TRACE_LINE(363);
  if ((key_code == static_cast<int64_t>(28LL))) {
    if (((ctl.view_tab == static_cast<int64_t>(0LL)) && (ctl.store.current >= static_cast<int64_t>(0LL)))) {
      ctl.view_tab = static_cast<int64_t>(1LL);
      return true;
    }
  }
  BEN_TRACE_LINE(368);
  if ((key_code == static_cast<int64_t>(105LL))) {
    if ((ctl.store.current > static_cast<int64_t>(0LL))) {
      ctl.store.current -= static_cast<int64_t>(1LL);
      return true;
    }
  }
  BEN_TRACE_LINE(373);
  if ((key_code == static_cast<int64_t>(106LL))) {
    if (((ctl.store.current + static_cast<int64_t>(1LL)) < __ben_field_or_len(ctl.store.pages))) {
      ctl.store.current += static_cast<int64_t>(1LL);
      return true;
    }
  }
  BEN_TRACE_LINE(378);
  return false;
}

void init_hearth_env() {
  BEN_TRACE_FN("init_hearth_env", "src/main.ben", 380);
  BEN_TRACE_LINE(381);
  auto cur = ben::or_else(ben::env_get(ben::String("SHEAF_HEARTH")), ben::String(""));
  BEN_TRACE_LINE(382);
  if ((!cur.empty())) {
    return;
  }
  BEN_TRACE_LINE(384);
  auto hp = (ben::to_str(settings__config_home()) + ben::String("/hearth/settings.json"));
  BEN_TRACE_LINE(385);
  if (fs__path_exists(hp)) {
    auto raw = ben::or_else(fs__read_text(hp), ben::String(""));
    if (ben::contains_any(raw, ben::String("\"light\""))) {
      env__set_env(ben::String("SHEAF_HEARTH"), ben::String("\"light\""));
    } else {
      if (ben::contains_any(raw, ben::String("\"dark\""))) {
        env__set_env(ben::String("SHEAF_HEARTH"), ben::String("\"dark\""));
      }
    }
  }
  BEN_TRACE_LINE(391);
  ben::Unit{};
}

int64_t run_app() {
  BEN_TRACE_FN("run_app", "src/main.ben", 393);
  BEN_TRACE_LINE(394);
  auto args = ben::cli_args();
  BEN_TRACE_LINE(395);
  auto want_help = false;
  BEN_TRACE_LINE(396);
  auto want_ver = false;
  BEN_TRACE_LINE(397);
  auto want_audit = false;
  BEN_TRACE_LINE(398);
  auto want_bench = false;
  BEN_TRACE_LINE(399);
  auto shot_arg = ben::String("");
  BEN_TRACE_LINE(400);
  int64_t ai = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(401);
  while ((ai < __ben_field_or_len(args))) {
    auto a = args[ai];
    if (((a == ben::String("--help")) || (a == ben::String("-h")))) {
      want_help = true;
    } else {
      if (((a == ben::String("--version")) || (a == ben::String("-V")))) {
        want_ver = true;
      } else {
        if ((a == ben::String("--audit-ui"))) {
          want_audit = true;
        } else {
          if ((a == ben::String("--bench-ui"))) {
            want_bench = true;
          } else {
            if (((a == ben::String("--screenshot")) && ((ai + static_cast<int64_t>(1LL)) < __ben_field_or_len(args)))) {
              auto p = args[(ai + static_cast<int64_t>(1LL))];
              if (ben::str_starts_with(p, ben::String("/"))) {
                shot_arg = p;
              } else {
                auto cwd = ben::or_else(env__current_dir(), ben::String("."));
                shot_arg = (ben::to_str(cwd) + ben::String("/") + ben::to_str(p));
              }
              env__set_env(ben::String("SHEAF_SCREENSHOT"), shot_arg);
              ai += static_cast<int64_t>(1LL);
            }
          }
        }
      }
    }
    ai += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(422);
  if (want_help) {
    ben::print(ben::String("sheaf\n\nScan documents and photos. Press F1 in the window for help and shortcuts.\n\nUsage:\n  sheaf                    open the window\n  sheaf --screenshot FILE  grab the window and quit (SHEAF_TEST=... runs steps)\n  sheaf --audit-ui         run UI hit-test and state audit\n  sheaf --bench-ui         run 30-frame BenUI render benchmark\n  sheaf --help, -h         show this help\n  sheaf --version          show version"));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(425);
  if (want_ver) {
    ben::print(ben::String("sheaf 0.1.0"));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(429);
  init_hearth_env();
  BEN_TRACE_LINE(431);
  if (want_audit) {
    auto ctl = controller__new_fast();
    auto t0 = main_window__render(ctl, static_cast<int64_t>(1180LL), static_cast<int64_t>(820LL));
    auto sb_act = ui__hit_test(t0, static_cast<int64_t>(26LL), static_cast<int64_t>(29LL));
    ben::print((ben::String("hit(sidebar 26,29)    = ") + ben::to_str(sb_act)));
    bridge__dispatch(ctl, sb_act);
    ben::print((ben::String("sidebar after toggle  = ") + ben::to_str(ctl.sidebar_shown)));
    bridge__dispatch(ctl, sb_act);
    auto menu_act = ui__hit_test(t0, static_cast<int64_t>(1032LL), static_cast<int64_t>(29LL));
    ben::print((ben::String("hit(app_menu 1032,29) = ") + ben::to_str(menu_act)));
    bridge__dispatch(ctl, menu_act);
    ben::print((ben::String("open_menu             = ") + ben::to_str(ctl.open_menu)));
    bridge__dispatch(ctl, ben::String("popup:close"));
    auto help_act = ui__hit_test(t0, static_cast<int64_t>(1069LL), static_cast<int64_t>(29LL));
    ben::print((ben::String("hit(help 1069,29)     = ") + ben::to_str(help_act)));
    bridge__dispatch(ctl, help_act);
    ben::print((ben::String("active_sheet          = ") + ben::to_str(ctl.active_sheet)));
    SheafController__close_sheet(ctl);
    ben::print((ben::String("active_sheet closed   = ") + ben::to_str(ctl.active_sheet)));
    bridge__dispatch(ctl, ben::String("set:resolution:600 dpi"));
    ben::print((ben::String("dpi after 600 select  = ") + ben::to_str(ctl.scanner.dpi_val)));
    ben::print((ben::String("pixels_text           = ") + ben::to_str(ScannerSession__pixels_text(ctl.scanner))));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(455);
  if (want_bench) {
    auto ctl = controller__new_fast();
    auto c = ui__canvas_new(static_cast<int64_t>(1180LL), static_cast<int64_t>(820LL));
    int64_t build_total = static_cast<int64_t>(0LL);
    int64_t render_total = static_cast<int64_t>(0LL);
    int64_t fi = static_cast<int64_t>(0LL);
    while ((fi < static_cast<int64_t>(30LL))) {
      auto t0 = ben::os_monotonic_ms(ben::Unit{});
      auto tree = main_window__render(ctl, static_cast<int64_t>(1180LL), static_cast<int64_t>(820LL));
      auto t1 = ben::os_monotonic_ms(ben::Unit{});
      ui__render_tree_hovered(c, tree, ben::String(""));
      auto t2 = ben::os_monotonic_ms(ben::Unit{});
      build_total += (t1 - t0);
      render_total += (t2 - t1);
      fi += static_cast<int64_t>(1LL);
    }
    auto total = (build_total + render_total);
    ben::print((ben::String("BENCH_UI: 30 frames in ") + ben::to_str(total) + ben::String("ms (avg ") + ben::to_str((total / static_cast<int64_t>(30LL))) + ben::String("ms/frame: build=") + ben::to_str((build_total / static_cast<int64_t>(30LL))) + ben::String("ms render=") + ben::to_str((render_total / static_cast<int64_t>(30LL))) + ben::String("ms) gpu=") + ben::to_str(ui__ui_gpu_name())));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(474);
  auto env_shot = ben::or_else(ben::env_get(ben::String("BENUI_SCREENSHOT")), ben::String(""));
  BEN_TRACE_LINE(475);
  if (env_shot.empty()) {
    env_shot = ben::or_else(ben::env_get(ben::String("SHEAF_SCREENSHOT")), ben::String(""));
  }
  BEN_TRACE_LINE(477);
  if (env_shot.empty()) {
    env_shot = ben::move(shot_arg);
  }
  BEN_TRACE_LINE(479);
  auto test_spec = ben::or_else(ben::env_get(ben::String("SHEAF_TEST")), ben::String(""));
  BEN_TRACE_LINE(481);
  auto ctl = controller__new_fast();
  BEN_TRACE_LINE(482);
  int64_t win_w = static_cast<int64_t>(1180LL);
  BEN_TRACE_LINE(483);
  int64_t win_h = static_cast<int64_t>(820LL);
  BEN_TRACE_LINE(485);
  if (((!env_shot.empty()) || (!test_spec.empty()))) {
    auto canvas = ui__canvas_new(win_w, win_h);
    if ((!test_spec.empty())) {
      ScannerSession__refresh(ctl.scanner);
      run_test_steps(ctl, canvas, win_w, win_h, env_shot, test_spec);
    }
    if ((!env_shot.empty())) {
      auto tree = main_window__render(ctl, win_w, win_h);
      (void)(save_shot_to(canvas, tree, env_shot));
    }
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(495);
  if (ui__window_open_app(ben::String("Sheaf"), ben::String("sheaf"), true)) {
    SheafController__recover_session(ctl);
    if (((!ctl.settings.welcomed) && ctl.store.pages.empty())) {
      SheafController__open_sheet(ctl, ben::String("welcome"));
    }
    auto disc_flag = [&]() { auto p = ben::ffi_alloc(static_cast<int64_t>(8LL));
ben::ffi_write_i64(p, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
return p;
}();
    auto disc_done = false;
    auto disc_task = ben::spawn_task([=]() mutable { auto devs = sane__sane_get_devices();
{
  ben::ffi_write_i64(disc_flag, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
}
ui__ui_wake_ui();
return devs;
});
    auto init_w = ui__window_width();
    auto init_h = ui__window_height();
    if (((init_w >= static_cast<int64_t>(640LL)) && (init_h >= static_cast<int64_t>(480LL)))) {
      win_w = ben::move(init_w);
      win_h = ben::move(init_h);
    }
    auto canvas = ui__canvas_new(win_w, win_h);
    auto dirty = true;
    auto hovered = ben::String("");
    auto last_click_act = ben::String("");
    int64_t last_click_ms = static_cast<int64_t>(0LL);
    auto tree = main_window__render(ctl, win_w, win_h);
    while ((!ctl.should_quit)) {
      if ((!disc_done)) {
        auto is_rdy = [&]() { return ben::ffi_read_i64(disc_flag, static_cast<int64_t>(0LL));
}();
        if ((is_rdy == static_cast<int64_t>(1LL))) {
          disc_done = true;
          auto devs = disc_task.join();
          ctl.scanner.devices = devs;
          ctl.scanner.searching = false;
          if (devs.empty()) {
            ctl.scanner.status = ben::String("No scanner chosen");
          } else {
            auto matched = false;
            if ((!ctl.settings.last_device.empty())) {
              { auto __ben_iter = devs;
              for (const auto& d : __ben_iter) {
                if ((d.name == ctl.settings.last_device)) {
                  ScannerSession__open_device(ctl.scanner, d.name);
                  matched = true;
                  break;
                }
              } }
            }
            if (((!matched) && (__ben_field_or_len(devs) == static_cast<int64_t>(1LL)))) {
              ScannerSession__open_device(ctl.scanner, ben::get_idx<0>(devs).name);
            } else {
              if ((!matched)) {
                ctl.scanner.status = ben::String("No scanner chosen");
              }
            }
          }
          dirty = true;
        }
      }
      if (((ctl.toast_until_ms > static_cast<int64_t>(0LL)) && (ben::os_monotonic_ms(ben::Unit{}) >= ctl.toast_until_ms))) {
        SheafController__clear_toast(ctl);
        dirty = true;
      }
      if (dirty) {
        tree = main_window__render(ctl, win_w, win_h);
        ui__render_tree_hovered(canvas, tree, hovered);
        (void)(ui__window_present(canvas));
        dirty = false;
      }
      int64_t ev = static_cast<int64_t>(0LL);
      if ((ctl.toast_until_ms > static_cast<int64_t>(0LL))) {
        ev = ui__window_wait_event_timeout(static_cast<int64_t>(250LL));
      } else {
        ev = ui__window_wait_event();
      }
      if ((ev < static_cast<int64_t>(0LL))) {
        ctl.should_quit = true;
      } else {
        if ((ev == static_cast<int64_t>(1LL))) {
          if ((!ctl.drag_mode.empty())) {
            ctl.drag_mode = ben::String("");
            dirty = true;
            continue;
          }
          auto act = ui__hit_test(tree, ui__mouse_x(), ui__mouse_y());
          if ((act == ben::String("window:drag"))) {
            ui__window_start_move();
          } else {
            if ((act == ben::String("window:minimize"))) {
              ui__window_minimize();
            } else {
              if ((act == ben::String("window:maximize"))) {
                ui__window_toggle_maximize();
              } else {
                if ((act == ben::String("menu:close"))) {
                  bridge__dispatch(ctl, ben::String("popup:close"));
                  dirty = true;
                } else {
                  if (((((((act == ben::String("selbox:canvas")) || (act == ben::String("selbox:move"))) || ben::str_starts_with(act, ben::String("selbox:h:"))) || (act == ben::String("pagecrop:canvas"))) || (act == ben::String("pagecrop:move"))) || ben::str_starts_with(act, ben::String("pagecrop:h:")))) {
                    _begin_drag(ctl, act, ui__mouse_x(), ui__mouse_y(), win_w, win_h);
                    dirty = true;
                  } else {
                    if ((!act.empty())) {
                      auto now_c = ben::os_monotonic_ms(ben::Unit{});
                      auto eff_act = act;
                      if (((ben::str_starts_with(act, ben::String("page:select:")) && (act == last_click_act)) && ((now_c - last_click_ms) <= static_cast<int64_t>(450LL)))) {
                        eff_act = (ben::String("page:open:") + ben::to_str(ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size()))));
                      }
                      last_click_act = act;
                      last_click_ms = now_c;
                      bridge__dispatch(ctl, eff_act);
                      dirty = true;
                    }
                  }
                }
              }
            }
          }
        } else {
          if ((ev == static_cast<int64_t>(2LL))) {
            auto nw = ui__window_width();
            auto nh = ui__window_height();
            if (((nw >= static_cast<int64_t>(640LL)) && (nh >= static_cast<int64_t>(480LL)))) {
              win_w = nw;
              win_h = nh;
              ui__canvas_resize(canvas, win_w, win_h);
              dirty = true;
            }
          } else {
            if ((ev == static_cast<int64_t>(3LL))) {
              if ((!ctl.active_sheet.empty())) {
                auto sd = ui__ui_scroll_dy();
                ctl.sheet_scroll += (sd * static_cast<int64_t>(12LL));
                if ((ctl.sheet_scroll < static_cast<int64_t>(0LL))) {
                  ctl.sheet_scroll = static_cast<int64_t>(0LL);
                }
                dirty = true;
              }
            } else {
              if ((ev == static_cast<int64_t>(4LL))) {
                if (handle_key(ctl, ui__key_code(), ui__key_char())) {
                  dirty = true;
                }
              } else {
                if ((ev == static_cast<int64_t>(5LL))) {
                  if ((!ctl.drag_mode.empty())) {
                    _update_drag(ctl, ui__mouse_x(), ui__mouse_y(), win_w, win_h);
                    dirty = true;
                  } else {
                    auto nhov = ui__hit_test(tree, ui__mouse_x(), ui__mouse_y());
                    if ((nhov != hovered)) {
                      hovered = nhov;
                      ctl.hover_action = nhov;
                      ctl.tooltip_text = tooltip_for_action(nhov);
                      if (((ctl.open_menu == ben::String("app")) && ben::str_starts_with(nhov, ben::String("menu:cat:")))) {
                        ctl.open_submenu = ben::ben_slice(nhov, static_cast<int64_t>(9LL), static_cast<int64_t>(nhov.size()));
                      }
                      dirty = true;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    if (((ctl.store.dirty && (!ctl.store.pages.empty())) && (!ctl.really_close))) {
      pages__page_store_keep(ctl.store);
    } else {
      pages__page_store_clear_disk(ctl.store);
    }
  } else {
    ScannerSession__refresh(ctl.scanner);
    ben::print((ben::String("sheaf-ben: ") + ben::to_str(__ben_field_or_len(ctl.scanner.devices)) + ben::String(" scanner(s) discovered via libsane.so.1; settings=") + ben::to_str(settings__settings_path())));
  }
  BEN_TRACE_LINE(628);
  return static_cast<int64_t>(0LL);
}

