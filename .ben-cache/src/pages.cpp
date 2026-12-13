#include "ben_common.hpp"

PageStore pages__page_store_new() {
  BEN_TRACE_FN("pages__page_store_new", "src/pages.ben", 34);
  BEN_TRACE_LINE(35);
  ben::Array<PageInfo> empty_p;
  BEN_TRACE_LINE(36);
  ben::Array<UndoOp> empty_u;
  BEN_TRACE_LINE(37);
  auto dir = (ben::to_str(settings__cache_home()) + ben::String("/sheaf/session-ben"));
  BEN_TRACE_LINE(38);
  (void)(fs__mkdir_p(dir));
  BEN_TRACE_LINE(39);
  return PageStore{ben::move(dir), static_cast<int64_t>(1LL), ben::move(empty_p), ben::move(empty_u), (-static_cast<int64_t>(1LL)), false};
}

ben::String pages__page_info_to_json(const PageInfo& p) {
  BEN_TRACE_FN("pages__page_info_to_json", "src/pages.ben", 47);
  BEN_TRACE_LINE(48);
  ben::Array<ben::String> f;
  BEN_TRACE_LINE(49);
  f.push_back(json__kv_int(ben::String("id"), p.id));
  BEN_TRACE_LINE(50);
  f.push_back(json__kv_int(ben::String("rev"), __ben_field_or_rev(p)));
  BEN_TRACE_LINE(51);
  f.push_back(json__kv(ben::String("path"), p.path));
  BEN_TRACE_LINE(52);
  f.push_back(json__kv(ben::String("thumb"), p.thumb));
  BEN_TRACE_LINE(53);
  f.push_back(json__kv_int(ben::String("width"), p.width));
  BEN_TRACE_LINE(54);
  f.push_back(json__kv_int(ben::String("height"), p.height));
  BEN_TRACE_LINE(55);
  f.push_back(json__kv_int(ben::String("dpi"), p.dpi));
  BEN_TRACE_LINE(56);
  return json__obj(f);
}

void pages__page_store_keep(const PageStore& store) {
  BEN_TRACE_FN("pages__page_store_keep", "src/pages.ben", 58);
  BEN_TRACE_LINE(59);
  ben::Array<ben::String> items;
  BEN_TRACE_LINE(60);
  { auto __ben_iter = store.pages;
  for (const auto& p : __ben_iter) {
    items.push_back(pages__page_info_to_json(p));
  } }
  BEN_TRACE_LINE(62);
  ben::Array<ben::String> f;
  BEN_TRACE_LINE(63);
  f.push_back((ben::String("\"pages\":") + ben::to_str(json__arr(items))));
  BEN_TRACE_LINE(64);
  f.push_back(json__kv_int(ben::String("current"), store.current));
  BEN_TRACE_LINE(65);
  f.push_back(json__kv_bool(ben::String("dirty"), store.dirty));
  BEN_TRACE_LINE(66);
  (void)(fs__mkdir_p(store.dir));
  BEN_TRACE_LINE(67);
  (void)(fs__write_text((ben::to_str(store.dir) + ben::String("/pages.json")), json__obj(f)));
}

void pages__page_store_clear_disk(const PageStore& store) {
  BEN_TRACE_FN("pages__page_store_clear_disk", "src/pages.ben", 69);
  BEN_TRACE_LINE(70);
  auto p = (ben::to_str(store.dir) + ben::String("/pages.json"));
  BEN_TRACE_LINE(71);
  if (fs__path_exists(p)) {
    (void)(fs__remove_file(p));
  }
  BEN_TRACE_LINE(73);
  ben::Unit{};
}

ben::Array<ben::String> pages___split_top_objects(const ben::String& raw) {
  BEN_TRACE_FN("pages___split_top_objects", "src/pages.ben", 75);
  BEN_TRACE_LINE(76);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(77);
  auto n = __ben_field_or_len(raw);
  BEN_TRACE_LINE(78);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(79);
  auto in_str = false;
  BEN_TRACE_LINE(80);
  auto esc = false;
  BEN_TRACE_LINE(81);
  int64_t depth = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(82);
  int64_t start = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(83);
  while ((i < n)) {
    auto b = ben::str_byte_at(raw, i);
    if (esc) {
      esc = false;
      i += static_cast<int64_t>(1LL);
      continue;
    }
    if (((b == static_cast<int64_t>(92LL)) && in_str)) {
      esc = true;
      i += static_cast<int64_t>(1LL);
      continue;
    }
    if ((b == static_cast<int64_t>(34LL))) {
      in_str = (!in_str);
      i += static_cast<int64_t>(1LL);
      continue;
    }
    if ((!in_str)) {
      if ((b == static_cast<int64_t>(123LL))) {
        if ((depth == static_cast<int64_t>(0LL))) {
          start = i;
        }
        depth += static_cast<int64_t>(1LL);
      } else {
        if ((b == static_cast<int64_t>(125LL))) {
          depth -= static_cast<int64_t>(1LL);
          if (((depth == static_cast<int64_t>(0LL)) && (start >= static_cast<int64_t>(0LL)))) {
            out.push_back(ben::ben_slice(raw, start, (i + static_cast<int64_t>(1LL))));
            start = (-static_cast<int64_t>(1LL));
          }
        }
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(108);
  return out;
}

int64_t pages__page_store_recover(PageStore& store) {
  BEN_TRACE_FN("pages__page_store_recover", "src/pages.ben", 111);
  BEN_TRACE_LINE(112);
  auto jpath = (ben::to_str(store.dir) + ben::String("/pages.json"));
  BEN_TRACE_LINE(113);
  if ((!fs__path_exists(jpath))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(115);
  auto raw = ben::or_else(fs__read_text(jpath), ben::String(""));
  BEN_TRACE_LINE(116);
  if (raw.trim().empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(118);
  auto j = json__parse(raw);
  BEN_TRACE_LINE(119);
  auto arr_s = ben::or_else(Json__as_str(Json__get(j, ben::String("pages"))), ben::String(""));
  BEN_TRACE_LINE(120);
  ben::Array<PageInfo> recovered;
  BEN_TRACE_LINE(121);
  int64_t highest_id = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(122);
  int64_t highest_rev = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(123);
  if (ben::contains_any(arr_s, ben::String("{"))) {
    auto objs = pages___split_top_objects(arr_s);
    { auto __ben_iter = objs;
    for (const auto& obj_s : __ben_iter) {
      auto pj = json__parse(obj_s);
      auto pid = ben::or_else(Json__as_i64(Json__get(pj, ben::String("id"))), static_cast<int64_t>(0LL));
      auto rev = ben::or_else(Json__as_i64(Json__get(pj, ben::String("rev"))), static_cast<int64_t>(1LL));
      auto ppath = ben::or_else(Json__as_str(Json__get(pj, ben::String("path"))), ben::String(""));
      auto tpath = ben::or_else(Json__as_str(Json__get(pj, ben::String("thumb"))), ben::String(""));
      auto pw = ben::or_else(Json__as_i64(Json__get(pj, ben::String("width"))), static_cast<int64_t>(0LL));
      auto ph = ben::or_else(Json__as_i64(Json__get(pj, ben::String("height"))), static_cast<int64_t>(0LL));
      auto pdpi = ben::or_else(Json__as_i64(Json__get(pj, ben::String("dpi"))), static_cast<int64_t>(300LL));
      if ((((pid > static_cast<int64_t>(0LL)) && (!ppath.empty())) && fs__path_exists(ppath))) {
        auto use_t = tpath;
        if ((use_t.empty() || (!fs__path_exists(use_t)))) {
          use_t = ppath;
        }
        recovered.push_back(PageInfo{pid, rev, ppath, use_t, pw, ph, pdpi, false});
        if ((pid > highest_id)) {
          highest_id = pid;
        }
        if ((rev > highest_rev)) {
          highest_rev = rev;
        }
      }
    } }
  }
  BEN_TRACE_LINE(143);
  if (recovered.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(145);
  store.pages = recovered;
  BEN_TRACE_LINE(146);
  auto cur = ben::or_else(Json__as_i64(Json__get(j, ben::String("current"))), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(147);
  if ((cur < static_cast<int64_t>(0LL))) {
    cur = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(149);
  if ((cur >= __ben_field_or_len(recovered))) {
    cur = (__ben_field_or_len(recovered) - static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(151);
  store.current = ben::move(cur);
  BEN_TRACE_LINE(152);
  store.dirty = ben::or_else(Json__as_bool(Json__get(j, ben::String("dirty"))), true);
  BEN_TRACE_LINE(153);
  auto nxt = (highest_id + static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(154);
  if (((highest_rev + static_cast<int64_t>(1LL)) > nxt)) {
    nxt = (highest_rev + static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(156);
  if ((nxt > store.next_id)) {
    store.next_id = ben::move(nxt);
  }
  BEN_TRACE_LINE(158);
  return __ben_field_or_len(recovered);
}

ben::String pages___write_thumb(const ben::String& src_path, const ben::String& dst_thumb, int64_t dpi) {
  BEN_TRACE_FN("pages___write_thumb", "src/pages.ben", 160);
  BEN_TRACE_LINE(161);
  auto img = imgproc__ppm_load(src_path, dpi);
  BEN_TRACE_LINE(162);
  if (((img.width <= static_cast<int64_t>(0LL)) || (img.height <= static_cast<int64_t>(0LL)))) {
    return src_path;
  }
  BEN_TRACE_LINE(164);
  auto dst_disp = string__replace(dst_thumb, ben::make_arr_or_tup(ben::String("-thumb.ppm"), ben::String("-disp.ppm")));
  BEN_TRACE_LINE(165);
  auto disp_img = imgproc__shrink(img, static_cast<int64_t>(1600LL));
  BEN_TRACE_LINE(166);
  (void)(imgproc__ppm_save_opt(disp_img, dst_disp, true));
  BEN_TRACE_LINE(167);
  auto sm = imgproc__shrink(img, static_cast<int64_t>(220LL));
  BEN_TRACE_LINE(168);
  if (imgproc__ppm_save_opt(sm, dst_thumb, true)) {
    return dst_thumb;
  }
  BEN_TRACE_LINE(170);
  return src_path;
}

ben::String pages__page_display_path(const PageInfo& p) {
  BEN_TRACE_FN("pages__page_display_path", "src/pages.ben", 172);
  BEN_TRACE_LINE(173);
  if ((!p.thumb.empty())) {
    auto dp = string__replace(p.thumb, ben::make_arr_or_tup(ben::String("-thumb.ppm"), ben::String("-disp.ppm")));
    if (((dp != p.thumb) && fs__path_exists(dp))) {
      return dp;
    }
    return p.thumb;
  }
  BEN_TRACE_LINE(178);
  return p.path;
}

int64_t pages__page_store_add(PageStore& store, const ben::String& path, int64_t w, int64_t h, int64_t dpi) {
  BEN_TRACE_FN("pages__page_store_add", "src/pages.ben", 180);
  BEN_TRACE_LINE(181);
  auto id = store.next_id;
  BEN_TRACE_LINE(182);
  store.next_id += static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(183);
  auto thumb_cand = (ben::to_str(store.dir) + ben::String("/page-") + ben::to_str(id) + ben::String("-r1-thumb.ppm"));
  BEN_TRACE_LINE(184);
  auto thumb = pages___write_thumb(path, thumb_cand, dpi);
  BEN_TRACE_LINE(185);
  auto p = PageInfo{id, static_cast<int64_t>(1LL), path, ben::move(thumb), w, h, dpi, false};
  BEN_TRACE_LINE(186);
  store.pages.push_back(ben::move(p));
  BEN_TRACE_LINE(187);
  store.current = (__ben_field_or_len(store.pages) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(188);
  store.dirty = true;
  BEN_TRACE_LINE(189);
  ben::Array<PageInfo> empty_sp;
  BEN_TRACE_LINE(190);
  auto op = UndoOp{ben::String("add"), id, store.current, ben::move(empty_sp), [&]() { auto _v0 = id; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()};
  BEN_TRACE_LINE(191);
  store.undo_stack.push_back(ben::move(op));
  BEN_TRACE_LINE(192);
  pages__page_store_keep(store);
  BEN_TRACE_LINE(193);
  return id;
}

int64_t pages__page_store_add_batch(PageStore& store, const ben::Array<ben::String>& paths, const ben::Array<int64_t>& ws, const ben::Array<int64_t>& hs, int64_t dpi) {
  BEN_TRACE_FN("pages__page_store_add_batch", "src/pages.ben", 195);
  BEN_TRACE_LINE(196);
  if (paths.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(198);
  ben::Array<int64_t> added_pids;
  BEN_TRACE_LINE(199);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(200);
  while ((i < __ben_field_or_len(paths))) {
    auto id = store.next_id;
    store.next_id += static_cast<int64_t>(1LL);
    auto p_path = paths[i];
    auto w = ws[i];
    auto h = hs[i];
    auto thumb_cand = (ben::to_str(store.dir) + ben::String("/page-") + ben::to_str(id) + ben::String("-r1-thumb.ppm"));
    auto thumb = pages___write_thumb(p_path, thumb_cand, dpi);
    auto p = PageInfo{id, static_cast<int64_t>(1LL), p_path, thumb, w, h, dpi, false};
    store.pages.push_back(p);
    added_pids.push_back(id);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(212);
  store.current = (__ben_field_or_len(store.pages) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(213);
  store.dirty = true;
  BEN_TRACE_LINE(214);
  ben::Array<PageInfo> empty_sp;
  BEN_TRACE_LINE(215);
  auto op = UndoOp{ben::String("add"), ben::get_idx<0>(added_pids), store.current, ben::move(empty_sp), added_pids};
  BEN_TRACE_LINE(216);
  store.undo_stack.push_back(ben::move(op));
  BEN_TRACE_LINE(217);
  pages__page_store_keep(store);
  BEN_TRACE_LINE(218);
  return __ben_field_or_len(added_pids);
}

double pages___parse_f64_part(const ben::String& s) {
  BEN_TRACE_FN("pages___parse_f64_part", "src/pages.ben", 220);
  BEN_TRACE_LINE(221);
  auto import_s = s.trim();
  BEN_TRACE_LINE(222);
  if (import_s.empty()) {
    return 0.0;
  }
  BEN_TRACE_LINE(224);
  auto parts = ben::str_split(import_s, ben::String("."));
  BEN_TRACE_LINE(225);
  auto whole = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(parts))), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(226);
  if ((__ben_field_or_len(parts) == static_cast<int64_t>(1LL))) {
    return static_cast<double>(whole);
  }
  BEN_TRACE_LINE(228);
  auto fs_str = ben::get_idx<1>(parts);
  BEN_TRACE_LINE(229);
  if ((__ben_field_or_len(fs_str) > static_cast<int64_t>(4LL))) {
    fs_str = ben::ben_slice(fs_str, static_cast<int64_t>(0LL), static_cast<int64_t>(4LL));
  }
  BEN_TRACE_LINE(231);
  auto den = 1.0;
  BEN_TRACE_LINE(232);
  auto k = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(233);
  while ((k < __ben_field_or_len(fs_str))) {
    den = (den * 10.0);
    k += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(236);
  auto frac = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(fs_str)), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(237);
  return (static_cast<double>(whole) + (static_cast<double>(frac) / den));
}

ben::String pages__page_store_edit(PageStore& store, int64_t idx, const ben::String& op) {
  BEN_TRACE_FN("pages__page_store_edit", "src/pages.ben", 241);
  BEN_TRACE_LINE(242);
  if (((idx < static_cast<int64_t>(0LL)) || (idx >= __ben_field_or_len(store.pages)))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(244);
  auto old_p = store.pages[idx];
  BEN_TRACE_LINE(245);
  auto img = imgproc__ppm_load(old_p.path, old_p.dpi);
  BEN_TRACE_LINE(246);
  if (((img.width <= static_cast<int64_t>(0LL)) || (img.height <= static_cast<int64_t>(0LL)))) {
    return ben::String("Couldn't read the page");
  }
  BEN_TRACE_LINE(248);
  auto out = img;
  BEN_TRACE_LINE(249);
  auto changed = false;
  BEN_TRACE_LINE(250);
  if ((op == ben::String("rotate:90"))) {
    out = imgproc__rotate_image(img, static_cast<int64_t>(90LL));
    changed = true;
  } else {
    if (((op == ben::String("rotate:-90")) || (op == ben::String("rotate:270")))) {
      out = imgproc__rotate_image(img, (-static_cast<int64_t>(90LL)));
      changed = true;
    } else {
      if ((op == ben::String("rotate:180"))) {
        out = imgproc__rotate_image(img, static_cast<int64_t>(180LL));
        changed = true;
      } else {
        if ((op == ben::String("straighten"))) {
          auto ang = imgproc__skew_angle(img);
          if (((ang >= 0.1) || (ang <= (-0.1)))) {
            out = imgproc__rotate_free(img, (0.0 - ang));
            changed = true;
          } else {
            return ben::String("The page already looks straight.");
          }
        } else {
          if ((op == ben::String("autocrop"))) {
            auto b = imgproc__content_bounds(img);
            if (b.valid) {
              out = imgproc__crop_fraction(img, b);
              if (((out.width != img.width) || (out.height != img.height))) {
                changed = true;
              }
            }
            if ((!changed)) {
              return ben::String("There's no empty border to crop.");
            }
          } else {
            if (ben::str_starts_with(op, ben::String("crop:"))) {
              auto coords = ben::str_split(ben::ben_slice(op, static_cast<int64_t>(5LL), static_cast<int64_t>(op.size())), ben::String(","));
              if ((__ben_field_or_len(coords) == static_cast<int64_t>(4LL))) {
                auto cb = CropBounds{pages___parse_f64_part(ben::get_idx<0>(coords)), pages___parse_f64_part(ben::get_idx<1>(coords)), pages___parse_f64_part(ben::get_idx<2>(coords)), pages___parse_f64_part(ben::get_idx<3>(coords)), true};
                out = imgproc__crop_fraction(img, cb);
                if (((out.width != img.width) || (out.height != img.height))) {
                  changed = true;
                }
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(281);
  if ((!changed)) {
    return ben::String("");
  }
  BEN_TRACE_LINE(283);
  auto new_rev = store.next_id;
  BEN_TRACE_LINE(284);
  store.next_id += static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(285);
  auto new_path = (ben::to_str(store.dir) + ben::String("/page-") + ben::to_str(old_p.id) + ben::String("-r") + ben::to_str(new_rev) + ben::String(".ppm"));
  BEN_TRACE_LINE(286);
  if ((!imgproc__ppm_save(out, new_path))) {
    return ben::String("Couldn't write edited page");
  }
  BEN_TRACE_LINE(288);
  auto new_thumb_cand = (ben::to_str(store.dir) + ben::String("/page-") + ben::to_str(old_p.id) + ben::String("-r") + ben::to_str(new_rev) + ben::String("-thumb.ppm"));
  BEN_TRACE_LINE(289);
  auto new_thumb = pages___write_thumb(new_path, new_thumb_cand, old_p.dpi);
  BEN_TRACE_LINE(290);
  auto np = PageInfo{old_p.id, ben::move(new_rev), ben::move(new_path), ben::move(new_thumb), out.width, out.height, old_p.dpi, old_p.selected};
  BEN_TRACE_LINE(291);
  store.pages.set(idx, ben::move(np));
  BEN_TRACE_LINE(292);
  store.dirty = true;
  BEN_TRACE_LINE(293);
  ben::Array<int64_t> empty_pids;
  BEN_TRACE_LINE(294);
  store.undo_stack.push_back(UndoOp{ben::String("edit"), old_p.id, idx, [&]() { auto _v0 = old_p; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), ben::move(empty_pids)});
  BEN_TRACE_LINE(295);
  pages__page_store_keep(store);
  BEN_TRACE_LINE(296);
  return (ben::String("Updated page ") + ben::to_str((idx + static_cast<int64_t>(1LL))));
}

int64_t pages__page_store_delete_targets(PageStore& store) {
  BEN_TRACE_FN("pages__page_store_delete_targets", "src/pages.ben", 298);
  BEN_TRACE_LINE(299);
  if (store.pages.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(301);
  ben::Array<int64_t> del_indices;
  BEN_TRACE_LINE(302);
  auto i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(303);
  while ((i < __ben_field_or_len(store.pages))) {
    if (store.pages[i].selected) {
      del_indices.push_back(i);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(307);
  if (((del_indices.empty() && (store.current >= static_cast<int64_t>(0LL))) && (store.current < __ben_field_or_len(store.pages)))) {
    del_indices.push_back(store.current);
  }
  BEN_TRACE_LINE(309);
  if (del_indices.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(311);
  ben::Array<PageInfo> saved;
  BEN_TRACE_LINE(312);
  ben::Array<int64_t> pids;
  BEN_TRACE_LINE(313);
  ben::Array<PageInfo> next;
  BEN_TRACE_LINE(314);
  i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(315);
  while ((i < __ben_field_or_len(store.pages))) {
    auto is_del = false;
    { auto __ben_iter = del_indices;
    for (const auto& di : __ben_iter) {
      if ((di == i)) {
        is_del = true;
        break;
      }
    } }
    if (is_del) {
      saved.push_back(store.pages[i]);
      pids.push_back(i);
    } else {
      next.push_back(store.pages[i]);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(327);
  store.pages = ben::move(next);
  BEN_TRACE_LINE(328);
  if ((store.current >= __ben_field_or_len(store.pages))) {
    store.current = (__ben_field_or_len(store.pages) - static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(330);
  if (store.pages.empty()) {
    store.dirty = false;
  } else {
    store.dirty = true;
  }
  BEN_TRACE_LINE(334);
  store.undo_stack.push_back(UndoOp{ben::String("delete"), ben::get_idx<0>(saved).id, ben::get_idx<0>(pids), saved, pids});
  BEN_TRACE_LINE(335);
  pages__page_store_keep(store);
  BEN_TRACE_LINE(336);
  return __ben_field_or_len(saved);
}

bool pages__page_store_move(PageStore& store, int64_t delta) {
  BEN_TRACE_FN("pages__page_store_move", "src/pages.ben", 338);
  BEN_TRACE_LINE(339);
  auto i = store.current;
  BEN_TRACE_LINE(340);
  auto j = (i + delta);
  BEN_TRACE_LINE(341);
  if ((((i < static_cast<int64_t>(0LL)) || (j < static_cast<int64_t>(0LL))) || (j >= __ben_field_or_len(store.pages)))) {
    return false;
  }
  BEN_TRACE_LINE(343);
  auto p = store.pages[i];
  BEN_TRACE_LINE(344);
  store.pages.set(i, store.pages[j]);
  BEN_TRACE_LINE(345);
  store.pages.set(j, p);
  BEN_TRACE_LINE(346);
  store.current = ben::move(j);
  BEN_TRACE_LINE(347);
  store.dirty = true;
  BEN_TRACE_LINE(348);
  ben::Array<PageInfo> empty_sp;
  BEN_TRACE_LINE(349);
  ben::Array<int64_t> empty_pids;
  BEN_TRACE_LINE(350);
  store.undo_stack.push_back(UndoOp{ben::String("move"), p.id, ben::move(i), ben::move(empty_sp), ben::move(empty_pids)});
  BEN_TRACE_LINE(351);
  pages__page_store_keep(store);
  BEN_TRACE_LINE(352);
  return true;
}

void pages__page_store_clear(PageStore& store) {
  BEN_TRACE_FN("pages__page_store_clear", "src/pages.ben", 354);
  BEN_TRACE_LINE(355);
  if ((!store.pages.empty())) {
    ben::Array<int64_t> empty_pids;
    store.undo_stack.push_back(UndoOp{ben::String("clear"), static_cast<int64_t>(0LL), store.current, store.pages, ben::move(empty_pids)});
  }
  BEN_TRACE_LINE(358);
  ben::Array<PageInfo> empty_p;
  BEN_TRACE_LINE(359);
  store.pages = ben::move(empty_p);
  BEN_TRACE_LINE(360);
  store.current = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(361);
  store.dirty = false;
  BEN_TRACE_LINE(362);
  pages__page_store_keep(store);
}

ben::String pages__page_store_undo(PageStore& store) {
  BEN_TRACE_FN("pages__page_store_undo", "src/pages.ben", 364);
  BEN_TRACE_LINE(365);
  if (store.undo_stack.empty()) {
    return ben::String("");
  }
  BEN_TRACE_LINE(367);
  auto top_idx = (__ben_field_or_len(store.undo_stack) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(368);
  auto op = store.undo_stack[top_idx];
  BEN_TRACE_LINE(369);
  ben::Array<UndoOp> next_u;
  BEN_TRACE_LINE(370);
  auto ui = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(371);
  while ((ui < top_idx)) {
    next_u.push_back(store.undo_stack[ui]);
    ui += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(374);
  store.undo_stack = ben::move(next_u);
  BEN_TRACE_LINE(376);
  auto msg = ben::String("Undone");
  BEN_TRACE_LINE(377);
  if ((op.kind == ben::String("add"))) {
    ben::Array<PageInfo> next_p;
    { auto __ben_iter = store.pages;
    for (const auto& p : __ben_iter) {
      auto rm = false;
      { auto __ben_iter = op.pids;
      for (const auto& pid : __ben_iter) {
        if ((p.id == pid)) {
          rm = true;
          break;
        }
      } }
      if ((!rm)) {
        next_p.push_back(p);
      }
    } }
    store.pages = ben::move(next_p);
    msg = ben::String("Undid scan");
  } else {
    if ((op.kind == ben::String("edit"))) {
      if ((!op.saved_pages.empty())) {
        auto old_p = ben::get_idx<0>(op.saved_pages);
        auto i = static_cast<int64_t>(0LL);
        while ((i < __ben_field_or_len(store.pages))) {
          if ((store.pages[i].id == old_p.id)) {
            auto restored = old_p;
            restored.selected = store.pages[i].selected;
            store.pages.set(i, restored);
            break;
          }
          i += static_cast<int64_t>(1LL);
        }
      }
      msg = ben::String("Undid page change");
    } else {
      if ((op.kind == ben::String("delete"))) {
        auto restored_list = store.pages;
        auto k = static_cast<int64_t>(0LL);
        while ((k < __ben_field_or_len(op.saved_pages))) {
          auto sp = op.saved_pages[k];
          auto ins_at = (op.from_idx + k);
          if ((ins_at < static_cast<int64_t>(0LL))) {
            ins_at = static_cast<int64_t>(0LL);
          }
          if ((ins_at > __ben_field_or_len(restored_list))) {
            ins_at = __ben_field_or_len(restored_list);
          }
          ben::Array<PageInfo> next_l;
          auto pos = static_cast<int64_t>(0LL);
          while ((pos < ins_at)) {
            next_l.push_back(restored_list[pos]);
            pos += static_cast<int64_t>(1LL);
          }
          next_l.push_back(sp);
          while ((pos < __ben_field_or_len(restored_list))) {
            next_l.push_back(restored_list[pos]);
            pos += static_cast<int64_t>(1LL);
          }
          restored_list = next_l;
          k += static_cast<int64_t>(1LL);
        }
        store.pages = ben::move(restored_list);
        msg = ben::String("Undid delete");
      } else {
        if ((op.kind == ben::String("move"))) {
          auto cur_i = (-static_cast<int64_t>(1LL));
          auto i = static_cast<int64_t>(0LL);
          while ((i < __ben_field_or_len(store.pages))) {
            if ((store.pages[i].id == op.page_id)) {
              cur_i = i;
              break;
            }
            i += static_cast<int64_t>(1LL);
          }
          if ((((cur_i >= static_cast<int64_t>(0LL)) && (op.from_idx >= static_cast<int64_t>(0LL))) && (op.from_idx < __ben_field_or_len(store.pages)))) {
            auto moved = store.pages[cur_i];
            ben::Array<PageInfo> without;
            i = static_cast<int64_t>(0LL);
            while ((i < __ben_field_or_len(store.pages))) {
              if ((i != cur_i)) {
                without.push_back(store.pages[i]);
              }
              i += static_cast<int64_t>(1LL);
            }
            ben::Array<PageInfo> final_p;
            i = static_cast<int64_t>(0LL);
            while (((i < op.from_idx) && (i < __ben_field_or_len(without)))) {
              final_p.push_back(without[i]);
              i += static_cast<int64_t>(1LL);
            }
            final_p.push_back(ben::move(moved));
            while ((i < __ben_field_or_len(without))) {
              final_p.push_back(without[i]);
              i += static_cast<int64_t>(1LL);
            }
            store.pages = ben::move(final_p);
            store.current = op.from_idx;
          }
          msg = ben::String("Undid move");
        } else {
          if ((op.kind == ben::String("clear"))) {
            store.pages = op.saved_pages;
            store.current = op.from_idx;
            msg = ben::String("Restored pages");
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(457);
  if ((store.current >= __ben_field_or_len(store.pages))) {
    store.current = (__ben_field_or_len(store.pages) - static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(459);
  if (((store.current < static_cast<int64_t>(0LL)) && (!store.pages.empty()))) {
    store.current = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(461);
  store.dirty = (!store.pages.empty());
  BEN_TRACE_LINE(462);
  pages__page_store_keep(store);
  BEN_TRACE_LINE(463);
  return msg;
}

