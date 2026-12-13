#include "ben_common.hpp"

ben::String settings__home_dir() {
  BEN_TRACE_FN("settings__home_dir", "src/settings.ben", 7);
  BEN_TRACE_LINE(8);
  return ben::or_else(ben::env_get(ben::String("HOME")), ben::String("/"));
}

ben::String settings__config_home() {
  BEN_TRACE_FN("settings__config_home", "src/settings.ben", 10);
  BEN_TRACE_LINE(11);
  auto xdg = ben::or_else(ben::env_get(ben::String("XDG_CONFIG_HOME")), ben::String(""));
  BEN_TRACE_LINE(12);
  if (((!xdg.empty()) && ben::str_starts_with(xdg, ben::String("/")))) {
    return xdg;
  }
  BEN_TRACE_LINE(14);
  return (ben::to_str(settings__home_dir()) + ben::String("/.config"));
}

ben::String settings__cache_home() {
  BEN_TRACE_FN("settings__cache_home", "src/settings.ben", 16);
  BEN_TRACE_LINE(17);
  auto xdg = ben::or_else(ben::env_get(ben::String("XDG_CACHE_HOME")), ben::String(""));
  BEN_TRACE_LINE(18);
  if (((!xdg.empty()) && ben::str_starts_with(xdg, ben::String("/")))) {
    return xdg;
  }
  BEN_TRACE_LINE(20);
  return (ben::to_str(settings__home_dir()) + ben::String("/.cache"));
}

ben::String settings__user_dir(const ben::String& key) {
  BEN_TRACE_FN("settings__user_dir", "src/settings.ben", 23);
  BEN_TRACE_LINE(24);
  auto h = settings__home_dir();
  BEN_TRACE_LINE(25);
  auto raw = ben::or_else(fs__read_text((ben::to_str(settings__config_home()) + ben::String("/user-dirs.dirs"))), ben::String(""));
  BEN_TRACE_LINE(26);
  auto pfx = (ben::String("XDG_") + ben::to_str(key) + ben::String("_DIR="));
  BEN_TRACE_LINE(27);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& line : __ben_iter) {
    if (ben::str_starts_with(line, pfx)) {
      auto rest = ben::ben_slice(line, __ben_field_or_len(pfx), static_cast<int64_t>(line.size())).trim();
      auto unq = string__replace(rest, ben::make_arr_or_tup(ben::String("\""), ben::String("")));
      auto resolved = string__replace(unq, ben::make_arr_or_tup(ben::String("$HOME"), h));
      if ((!resolved.empty())) {
        return resolved;
      }
    }
  } }
  BEN_TRACE_LINE(34);
  return [&]() -> ben::String { auto __m = (key); if (__m == ben::String("PICTURES")) { return (ben::to_str(h) + ben::String("/Pictures"));
} else if (__m == ben::String("DESKTOP")) { return (ben::to_str(h) + ben::String("/Desktop"));
} else if (__m == ben::String("DOWNLOAD")) { return (ben::to_str(h) + ben::String("/Downloads"));
} else { return (ben::to_str(h) + ben::String("/Documents"));
} }();
}

Settings settings__settings_default() {
  BEN_TRACE_FN("settings__settings_default", "src/settings.ben", 55);
  BEN_TRACE_LINE(56);
  return Settings{ben::String("auto"), ben::String(""), ben::String("pdf"), static_cast<int64_t>(85LL), false, ben::String("eng"), settings__user_dir(ben::String("DOCUMENTS")), ben::String("Scan {date} at {time}"), ben::String("grove"), false, false, false, false};
}

ben::String settings__settings_path() {
  BEN_TRACE_FN("settings__settings_path", "src/settings.ben", 71);
  BEN_TRACE_LINE(72);
  return (ben::to_str(settings__config_home()) + ben::String("/sheaf/settings.json"));
}

ben::String settings__settings_to_json(const Settings& s) {
  BEN_TRACE_FN("settings__settings_to_json", "src/settings.ben", 74);
  BEN_TRACE_LINE(75);
  ben::Array<ben::String> f;
  BEN_TRACE_LINE(76);
  f.push_back(json__kv(ben::String("appearance"), s.appearance));
  BEN_TRACE_LINE(77);
  f.push_back(json__kv(ben::String("last_device"), s.last_device));
  BEN_TRACE_LINE(78);
  f.push_back(json__kv_int(ben::String("jpeg_quality"), s.jpeg_quality));
  BEN_TRACE_LINE(79);
  f.push_back(json__kv(ben::String("format"), s.format));
  BEN_TRACE_LINE(80);
  f.push_back(json__kv_bool(ben::String("ocr"), s.ocr));
  BEN_TRACE_LINE(81);
  f.push_back(json__kv(ben::String("ocr_language"), s.ocr_language));
  BEN_TRACE_LINE(82);
  f.push_back(json__kv(ben::String("save_folder"), s.save_folder));
  BEN_TRACE_LINE(83);
  f.push_back(json__kv(ben::String("name_pattern"), s.name_pattern));
  BEN_TRACE_LINE(84);
  f.push_back(json__kv(ben::String("after_save"), s.after_save));
  BEN_TRACE_LINE(85);
  f.push_back(json__kv_bool(ben::String("auto_straighten"), s.auto_straighten));
  BEN_TRACE_LINE(86);
  f.push_back(json__kv_bool(ben::String("auto_crop"), s.auto_crop));
  BEN_TRACE_LINE(87);
  f.push_back(json__kv_bool(ben::String("show_advanced"), s.show_advanced));
  BEN_TRACE_LINE(88);
  f.push_back(json__kv_bool(ben::String("welcomed"), s.welcomed));
  BEN_TRACE_LINE(89);
  return json__obj(f);
}

Settings settings__settings_load() {
  BEN_TRACE_FN("settings__settings_load", "src/settings.ben", 91);
  BEN_TRACE_LINE(92);
  auto d = settings__settings_default();
  BEN_TRACE_LINE(93);
  auto raw = ben::or_else(fs__read_text(settings__settings_path()), ben::String(""));
  BEN_TRACE_LINE(94);
  if (raw.empty()) {
    return d;
  }
  BEN_TRACE_LINE(96);
  auto j = json__parse(raw);
  BEN_TRACE_LINE(97);
  return Settings{ben::or_else(Json__as_str(Json__get(j, ben::String("appearance"))), d.appearance), ben::or_else(Json__as_str(Json__get(j, ben::String("last_device"))), d.last_device), ben::or_else(Json__as_str(Json__get(j, ben::String("format"))), d.format), ben::or_else(Json__as_i64(Json__get(j, ben::String("jpeg_quality"))), d.jpeg_quality), ben::or_else(Json__as_bool(Json__get(j, ben::String("ocr"))), d.ocr), ben::or_else(Json__as_str(Json__get(j, ben::String("ocr_language"))), d.ocr_language), ben::or_else(Json__as_str(Json__get(j, ben::String("save_folder"))), d.save_folder), ben::or_else(Json__as_str(Json__get(j, ben::String("name_pattern"))), d.name_pattern), ben::or_else(Json__as_str(Json__get(j, ben::String("after_save"))), d.after_save), ben::or_else(Json__as_bool(Json__get(j, ben::String("auto_straighten"))), d.auto_straighten), ben::or_else(Json__as_bool(Json__get(j, ben::String("auto_crop"))), d.auto_crop), ben::or_else(Json__as_bool(Json__get(j, ben::String("show_advanced"))), d.show_advanced), ben::or_else(Json__as_bool(Json__get(j, ben::String("welcomed"))), d.welcomed)};
}

void settings__settings_save(const Settings& s) {
  BEN_TRACE_FN("settings__settings_save", "src/settings.ben", 112);
  BEN_TRACE_LINE(113);
  auto p = settings__settings_path();
  BEN_TRACE_LINE(114);
  (void)(fs__mkdir_p(fs__parent_dir(p)));
  BEN_TRACE_LINE(115);
  (void)(fs__write_text(p, settings__settings_to_json(s)));
}

