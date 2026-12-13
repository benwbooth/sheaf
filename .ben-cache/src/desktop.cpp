#include "ben_common.hpp"

void desktop__open_file(const ben::String& path) {
  BEN_TRACE_FN("desktop__open_file", "src/desktop.ben", 10);
  BEN_TRACE_LINE(11);
  if (path.empty()) {
    return;
  }
  BEN_TRACE_LINE(13);
  (void)(process__run_cmd(ben::String("xdg-open"), [&]() { auto _v0 = path; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  BEN_TRACE_LINE(14);
  ben::Unit{};
}

void desktop__show_in_file_manager(const ben::String& path) {
  BEN_TRACE_FN("desktop__show_in_file_manager", "src/desktop.ben", 16);
  BEN_TRACE_LINE(17);
  if (path.empty()) {
    return;
  }
  BEN_TRACE_LINE(19);
  auto r = process__run_cmd(ben::String("grove"), ben::make_arr_or_tup(ben::String("--select"), path));
  BEN_TRACE_LINE(20);
  if (static_cast<bool>(r)) {
    return;
  }
  BEN_TRACE_LINE(22);
  auto dir = fs__parent_dir(path);
  BEN_TRACE_LINE(23);
  if ((!dir.empty())) {
    (void)(process__run_cmd(ben::String("xdg-open"), [&]() { auto _v0 = ben::move(dir); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  }
  BEN_TRACE_LINE(25);
  ben::Unit{};
}

ben::String desktop__hearth_mode() {
  BEN_TRACE_FN("desktop__hearth_mode", "src/desktop.ben", 27);
  BEN_TRACE_LINE(28);
  auto raw = ben::or_else(ben::env_get(ben::String("SHEAF_HEARTH")), ben::String(""));
  BEN_TRACE_LINE(29);
  if (ben::contains_any(raw, ben::String("light"))) {
    return ben::String("light");
  }
  BEN_TRACE_LINE(31);
  if (ben::contains_any(raw, ben::String("dark"))) {
    return ben::String("dark");
  }
  BEN_TRACE_LINE(33);
  auto hp = (ben::to_str(settings__config_home()) + ben::String("/hearth/settings.json"));
  BEN_TRACE_LINE(34);
  if (fs__path_exists(hp)) {
    auto hraw = ben::or_else(fs__read_text(hp), ben::String(""));
    if (ben::contains_any(hraw, ben::String("\"light\""))) {
      return ben::String("light");
    }
  }
  BEN_TRACE_LINE(38);
  return ben::String("dark");
}

int64_t desktop___find_dbus_lib() {
  BEN_TRACE_FN("desktop___find_dbus_lib", "src/desktop.ben", 40);
  BEN_TRACE_LINE(41);
  {
    auto h = ben::ffi_dlopen(ben::String("libdbus-1.so.3"));
    if ((h != static_cast<int64_t>(0LL))) {
      return h;
    }
    if (fs__path_exists(ben::String("/nix/store"))) {
      { auto __ben_iter = fs__list_dir(ben::String("/nix/store"));
      for (const auto& e : __ben_iter) {
        if ((ben::contains_any(e, ben::String("-dbus-")) && ben::contains_any(e, ben::String("-lib")))) {
          auto cand = (ben::String("/nix/store/") + ben::to_str(e) + ben::String("/lib/libdbus-1.so.3"));
          if (fs__path_exists(cand)) {
            auto h2 = ben::ffi_dlopen(cand);
            if ((h2 != static_cast<int64_t>(0LL))) {
              return h2;
            }
          }
        }
      } }
    }
  }
  BEN_TRACE_LINE(53);
  return static_cast<int64_t>(0LL);
}

ben::String desktop__choose_folder(const ben::String& current) {
  BEN_TRACE_FN("desktop__choose_folder", "src/desktop.ben", 56);
  BEN_TRACE_LINE(57);
  auto h = desktop___find_dbus_lib();
  BEN_TRACE_LINE(58);
  if ((h == static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(60);
  auto chosen = ben::String("");
  BEN_TRACE_LINE(61);
  {
    auto fn_bus_get = ben::ffi_dlsym(h, ben::String("dbus_bus_get"));
    auto fn_add_match = ben::ffi_dlsym(h, ben::String("dbus_bus_add_match"));
    auto fn_uniq = ben::ffi_dlsym(h, ben::String("dbus_bus_get_unique_name"));
    auto fn_new_call = ben::ffi_dlsym(h, ben::String("dbus_message_new_method_call"));
    auto fn_unref = ben::ffi_dlsym(h, ben::String("dbus_message_unref"));
    auto fn_send_rep = ben::ffi_dlsym(h, ben::String("dbus_connection_send_with_reply_and_block"));
    auto fn_rw = ben::ffi_dlsym(h, ben::String("dbus_connection_read_write"));
    auto fn_pop = ben::ffi_dlsym(h, ben::String("dbus_connection_pop_message"));
    auto fn_msg_type = ben::ffi_dlsym(h, ben::String("dbus_message_get_type"));
    auto fn_msg_member = ben::ffi_dlsym(h, ben::String("dbus_message_get_member"));
    auto fn_it_init = ben::ffi_dlsym(h, ben::String("dbus_message_iter_init"));
    auto fn_it_type = ben::ffi_dlsym(h, ben::String("dbus_message_iter_get_arg_type"));
    auto fn_it_next = ben::ffi_dlsym(h, ben::String("dbus_message_iter_next"));
    auto fn_it_rec = ben::ffi_dlsym(h, ben::String("dbus_message_iter_recurse"));
    auto fn_it_basic = ben::ffi_dlsym(h, ben::String("dbus_message_iter_get_basic"));
    auto fn_it_app = ben::ffi_dlsym(h, ben::String("dbus_message_iter_init_append"));
    auto fn_it_ab = ben::ffi_dlsym(h, ben::String("dbus_message_iter_append_basic"));
    auto fn_it_open = ben::ffi_dlsym(h, ben::String("dbus_message_iter_open_container"));
    auto fn_it_close = ben::ffi_dlsym(h, ben::String("dbus_message_iter_close_container"));
    if ((((fn_bus_get == static_cast<int64_t>(0LL)) || (fn_new_call == static_cast<int64_t>(0LL))) || (fn_send_rep == static_cast<int64_t>(0LL)))) {
      return ben::String("");
    }
    auto ebuf = ben::ffi_alloc(static_cast<int64_t>(64LL));
    ben::ffi_memset(ebuf, static_cast<int64_t>(0LL), static_cast<int64_t>(64LL));
    auto conn = ben::ffi_call2(fn_bus_get, static_cast<int64_t>(0LL), ebuf);
    if (((conn != static_cast<int64_t>(0LL)) && (fn_uniq != static_cast<int64_t>(0LL)))) {
      auto uname_p = ben::ffi_call1(fn_uniq, conn);
      auto uname = ben::ffi_read_cstr(uname_p);
      auto u0 = string__replace(uname, ben::make_arr_or_tup(ben::String(":"), ben::String("")));
      auto clean_u = string__replace(u0, ben::make_arr_or_tup(ben::String("."), ben::String("_")));
      auto tok = (ben::String("sheaf_") + ben::to_str((ben::time_unix_millis() % static_cast<int64_t>(100000LL))));
      auto req_path = (ben::String("/org/freedesktop/portal/desktop/request/") + ben::to_str(clean_u) + ben::String("/") + ben::to_str(tok));
      if ((fn_add_match != static_cast<int64_t>(0LL))) {
        auto rule = (ben::String("type='signal',interface='org.freedesktop.portal.Request',member='Response',path='") + ben::to_str(req_path) + ben::String("'"));
        (void)(ben::ffi_call3(fn_add_match, conn, ben::ffi_cstr(rule), ebuf));
      }
      auto msg = ben::ffi_call4(fn_new_call, ben::ffi_cstr(ben::String("org.freedesktop.portal.Desktop")), ben::ffi_cstr(ben::String("/org/freedesktop/portal/desktop")), ben::ffi_cstr(ben::String("org.freedesktop.portal.FileChooser")), ben::ffi_cstr(ben::String("OpenFile")));
      if ((msg != static_cast<int64_t>(0LL))) {
        auto it = ben::ffi_alloc(static_cast<int64_t>(128LL));
        auto dict_it = ben::ffi_alloc(static_cast<int64_t>(128LL));
        auto ent_it = ben::ffi_alloc(static_cast<int64_t>(128LL));
        auto var_it = ben::ffi_alloc(static_cast<int64_t>(128LL));
        (void)(ben::ffi_call2(fn_it_app, msg, it));
        auto pw = ben::ffi_alloc(static_cast<int64_t>(8LL));
        ben::ffi_write_i64(pw, static_cast<int64_t>(0LL), ben::ffi_cstr(ben::String("")));
        (void)(ben::ffi_call3(fn_it_ab, it, static_cast<int64_t>(115LL), pw));
        ben::ffi_write_i64(pw, static_cast<int64_t>(0LL), ben::ffi_cstr(ben::String("Choose Where to Save Scans")));
        (void)(ben::ffi_call3(fn_it_ab, it, static_cast<int64_t>(115LL), pw));
        (void)(ben::ffi_call4(fn_it_open, it, static_cast<int64_t>(97LL), ben::ffi_cstr(ben::String("{sv}")), dict_it));
        (void)(ben::ffi_call4(fn_it_open, dict_it, static_cast<int64_t>(101LL), static_cast<int64_t>(0LL), ent_it));
        ben::ffi_write_i64(pw, static_cast<int64_t>(0LL), ben::ffi_cstr(ben::String("handle_token")));
        (void)(ben::ffi_call3(fn_it_ab, ent_it, static_cast<int64_t>(115LL), pw));
        (void)(ben::ffi_call4(fn_it_open, ent_it, static_cast<int64_t>(118LL), ben::ffi_cstr(ben::String("s")), var_it));
        ben::ffi_write_i64(pw, static_cast<int64_t>(0LL), ben::ffi_cstr(tok));
        (void)(ben::ffi_call3(fn_it_ab, var_it, static_cast<int64_t>(115LL), pw));
        (void)(ben::ffi_call2(fn_it_close, ent_it, var_it));
        (void)(ben::ffi_call2(fn_it_close, dict_it, ent_it));
        (void)(ben::ffi_call4(fn_it_open, dict_it, static_cast<int64_t>(101LL), static_cast<int64_t>(0LL), ent_it));
        ben::ffi_write_i64(pw, static_cast<int64_t>(0LL), ben::ffi_cstr(ben::String("directory")));
        (void)(ben::ffi_call3(fn_it_ab, ent_it, static_cast<int64_t>(115LL), pw));
        (void)(ben::ffi_call4(fn_it_open, ent_it, static_cast<int64_t>(118LL), ben::ffi_cstr(ben::String("b")), var_it));
        auto bb = ben::ffi_alloc(static_cast<int64_t>(8LL));
        ben::ffi_write_i32(bb, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
        (void)(ben::ffi_call3(fn_it_ab, var_it, static_cast<int64_t>(98LL), bb));
        ben::ffi_free(bb);
        (void)(ben::ffi_call2(fn_it_close, ent_it, var_it));
        (void)(ben::ffi_call2(fn_it_close, dict_it, ent_it));
        (void)(ben::ffi_call2(fn_it_close, it, dict_it));
        auto rep = ben::ffi_call4(fn_send_rep, conn, msg, static_cast<int64_t>(3000LL), ebuf);
        if ((rep != static_cast<int64_t>(0LL))) {
          (void)(ben::ffi_call1(fn_unref, rep));
          auto tries = static_cast<int64_t>(0LL);
          while (((tries < static_cast<int64_t>(200LL)) && chosen.empty())) {
            (void)(ben::ffi_call2(fn_rw, conn, static_cast<int64_t>(50LL)));
            auto smsg = ben::ffi_call1(fn_pop, conn);
            if ((smsg != static_cast<int64_t>(0LL))) {
              auto mt = ben::ffi_call1(fn_msg_type, smsg);
              if (((mt == static_cast<int64_t>(4LL)) && (fn_msg_member != static_cast<int64_t>(0LL)))) {
                auto mem = ben::ffi_read_cstr(ben::ffi_call1(fn_msg_member, smsg));
                if ((mem == ben::String("Response"))) {
                  auto rit = ben::ffi_alloc(static_cast<int64_t>(128LL));
                  if ((ben::ffi_call2(fn_it_init, smsg, rit) != static_cast<int64_t>(0LL))) {
                    auto rc_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
                    (void)(ben::ffi_call2(fn_it_basic, rit, rc_box));
                    auto rc_v = ben::ffi_read_i32(rc_box, static_cast<int64_t>(0LL));
                    ben::ffi_free(rc_box);
                    if (((rc_v == static_cast<int64_t>(0LL)) && (ben::ffi_call1(fn_it_next, rit) != static_cast<int64_t>(0LL)))) {
                      auto dit = ben::ffi_alloc(static_cast<int64_t>(128LL));
                      (void)(ben::ffi_call2(fn_it_rec, rit, dit));
                      while ((ben::ffi_call1(fn_it_type, dit) == static_cast<int64_t>(101LL))) {
                        auto eit = ben::ffi_alloc(static_cast<int64_t>(128LL));
                        (void)(ben::ffi_call2(fn_it_rec, dit, eit));
                        auto kbox = ben::ffi_alloc(static_cast<int64_t>(8LL));
                        (void)(ben::ffi_call2(fn_it_basic, eit, kbox));
                        auto kname = ben::ffi_read_cstr(ben::ffi_read_ptr(kbox, static_cast<int64_t>(0LL)));
                        ben::ffi_free(kbox);
                        if (((kname == ben::String("uris")) && (ben::ffi_call1(fn_it_next, eit) != static_cast<int64_t>(0LL)))) {
                          auto vit = ben::ffi_alloc(static_cast<int64_t>(128LL));
                          auto ait = ben::ffi_alloc(static_cast<int64_t>(128LL));
                          (void)(ben::ffi_call2(fn_it_rec, eit, vit));
                          (void)(ben::ffi_call2(fn_it_rec, vit, ait));
                          if ((ben::ffi_call1(fn_it_type, ait) == static_cast<int64_t>(115LL))) {
                            auto ubox = ben::ffi_alloc(static_cast<int64_t>(8LL));
                            (void)(ben::ffi_call2(fn_it_basic, ait, ubox));
                            auto uri = ben::ffi_read_cstr(ben::ffi_read_ptr(ubox, static_cast<int64_t>(0LL)));
                            ben::ffi_free(ubox);
                            if (ben::str_starts_with(uri, ben::String("file://"))) {
                              chosen = ben::ben_slice(uri, static_cast<int64_t>(7LL), static_cast<int64_t>(uri.size()));
                            } else {
                              chosen = uri;
                            }
                          }
                          ben::ffi_free(vit);
                          ben::ffi_free(ait);
                        }
                        ben::ffi_free(eit);
                        (void)(ben::ffi_call1(fn_it_next, dit));
                      }
                      ben::ffi_free(dit);
                    }
                  }
                  ben::ffi_free(rit);
                }
              }
              (void)(ben::ffi_call1(fn_unref, smsg));
              if ((!chosen.empty())) {
                break;
              }
            }
            tries += static_cast<int64_t>(1LL);
          }
        }
        ben::ffi_free(pw);
        ben::ffi_free(it);
        ben::ffi_free(dict_it);
        ben::ffi_free(ent_it);
        ben::ffi_free(var_it);
        (void)(ben::ffi_call1(fn_unref, msg));
      }
    }
    ben::ffi_free(ebuf);
  }
  BEN_TRACE_LINE(192);
  return chosen;
}

