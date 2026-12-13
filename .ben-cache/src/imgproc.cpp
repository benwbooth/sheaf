#include "ben_common.hpp"

RgbImage imgproc__rgb_new(int64_t w, int64_t h, int64_t dpi) {
  BEN_TRACE_FN("imgproc__rgb_new", "src/imgproc.ben", 20);
  BEN_TRACE_LINE(21);
  ben::Array<int64_t> px;
  BEN_TRACE_LINE(22);
  auto total = ((w * h) * static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(23);
  auto i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(24);
  while ((i < total)) {
    px.push_back(static_cast<int64_t>(255LL));
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(27);
  return RgbImage{w, h, dpi, ben::move(px)};
}

int64_t imgproc__rgb_get_luma(const RgbImage& img, int64_t x, int64_t y) {
  BEN_TRACE_FN("imgproc__rgb_get_luma", "src/imgproc.ben", 33);
  BEN_TRACE_LINE(34);
  if (((((x < static_cast<int64_t>(0LL)) || (y < static_cast<int64_t>(0LL))) || (x >= img.width)) || (y >= img.height))) {
    return static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(36);
  auto idx = (((y * img.width) + x) * static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(37);
  if (((idx + static_cast<int64_t>(2LL)) >= __ben_field_or_len(img.data))) {
    return static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(39);
  auto r = img.data[idx];
  BEN_TRACE_LINE(40);
  auto g = img.data[(idx + static_cast<int64_t>(1LL))];
  BEN_TRACE_LINE(41);
  auto b = img.data[(idx + static_cast<int64_t>(2LL))];
  BEN_TRACE_LINE(42);
  return ((((r * static_cast<int64_t>(299LL)) + (g * static_cast<int64_t>(587LL))) + (b * static_cast<int64_t>(114LL))) / static_cast<int64_t>(1000LL));
}

bool imgproc__is_bilevel(const RgbImage& img) {
  BEN_TRACE_FN("imgproc__is_bilevel", "src/imgproc.ben", 44);
  BEN_TRACE_LINE(45);
  auto n = __ben_field_or_len(img.data);
  BEN_TRACE_LINE(46);
  auto i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(47);
  while ((i < n)) {
    auto v = img.data[i];
    if (((v > static_cast<int64_t>(20LL)) && (v < static_cast<int64_t>(235LL)))) {
      return false;
    }
    i += static_cast<int64_t>(17LL);
  }
  BEN_TRACE_LINE(52);
  return true;
}

bool imgproc___is_ws(int64_t b) {
  BEN_TRACE_FN("imgproc___is_ws", "src/imgproc.ben", 54);
  BEN_TRACE_LINE(55);
  return ((((b == static_cast<int64_t>(32LL)) || (b == static_cast<int64_t>(10LL))) || (b == static_cast<int64_t>(13LL))) || (b == static_cast<int64_t>(9LL)));
}

int64_t imgproc___skip_ws(int64_t ptr, int64_t sz, int64_t pos_in) {
  BEN_TRACE_FN("imgproc___skip_ws", "src/imgproc.ben", 57);
  BEN_TRACE_LINE(58);
  auto pos = pos_in;
  BEN_TRACE_LINE(59);
  {
    while ((pos < sz)) {
      auto b = ben::ffi_read_u8(ptr, pos);
      if (imgproc___is_ws(b)) {
        pos += static_cast<int64_t>(1LL);
      } else {
        if ((b == static_cast<int64_t>(35LL))) {
          while ((pos < sz)) {
            auto c = ben::ffi_read_u8(ptr, pos);
            pos += static_cast<int64_t>(1LL);
            if ((c == static_cast<int64_t>(10LL))) {
              break;
            }
          }
        } else {
          break;
        }
      }
    }
  }
  BEN_TRACE_LINE(72);
  return pos;
}

ben::Array<int64_t> imgproc___parse_int(int64_t ptr, int64_t sz, int64_t pos_in) {
  BEN_TRACE_FN("imgproc___parse_int", "src/imgproc.ben", 74);
  BEN_TRACE_LINE(75);
  auto pos = imgproc___skip_ws(ptr, sz, pos_in);
  BEN_TRACE_LINE(76);
  int64_t val = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(77);
  int64_t digits = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(78);
  {
    while ((pos < sz)) {
      auto b = ben::ffi_read_u8(ptr, pos);
      if (((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL)))) {
        val = ((val * static_cast<int64_t>(10LL)) + (b - static_cast<int64_t>(48LL)));
        digits += static_cast<int64_t>(1LL);
        pos += static_cast<int64_t>(1LL);
      } else {
        break;
      }
    }
  }
  BEN_TRACE_LINE(87);
  if ((digits == static_cast<int64_t>(0LL))) {
    return ben::make_arr_or_tup((-static_cast<int64_t>(1LL)), pos);
  }
  BEN_TRACE_LINE(89);
  return ben::make_arr_or_tup(val, ben::move(pos));
}

RgbImage imgproc__ppm_load(const ben::String& path, int64_t dpi) {
  BEN_TRACE_FN("imgproc__ppm_load", "src/imgproc.ben", 92);
  BEN_TRACE_LINE(93);
  if ((path.empty() || (!fs__path_exists(path)))) {
    return RgbImage{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), dpi, {}};
  }
  BEN_TRACE_LINE(95);
  int64_t ptr = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(96);
  int64_t sz = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(97);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_open = ben::ffi_dlsym(h, ben::String("open"));
    auto fn_lseek = ben::ffi_dlsym(h, ben::String("lseek"));
    auto fn_read = ben::ffi_dlsym(h, ben::String("read"));
    auto fn_close = ben::ffi_dlsym(h, ben::String("close"));
    if (((((fn_open != static_cast<int64_t>(0LL)) && (fn_lseek != static_cast<int64_t>(0LL))) && (fn_read != static_cast<int64_t>(0LL))) && (fn_close != static_cast<int64_t>(0LL)))) {
      auto fd_raw = ben::ffi_call3(fn_open, ben::ffi_cstr(path), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
      auto fd_u = (fd_raw & static_cast<int64_t>(4294967295LL));
      auto fd = fd_u;
      if ((fd_u >= static_cast<int64_t>(2147483648LL))) {
        fd = (fd_u - static_cast<int64_t>(4294967296LL));
      }
      if ((fd >= static_cast<int64_t>(0LL))) {
        auto fsz = ben::ffi_call3(fn_lseek, fd, static_cast<int64_t>(0LL), static_cast<int64_t>(2LL));
        (void)(ben::ffi_call3(fn_lseek, fd, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
        if ((fsz > static_cast<int64_t>(12LL))) {
          auto buf = ben::ffi_alloc(fsz);
          if ((buf != static_cast<int64_t>(0LL))) {
            int64_t off = static_cast<int64_t>(0LL);
            while ((off < fsz)) {
              auto n = ben::ffi_call3(fn_read, fd, (buf + off), (fsz - off));
              if ((n <= static_cast<int64_t>(0LL))) {
                break;
              }
              off += n;
            }
            if ((off == fsz)) {
              ptr = buf;
              sz = off;
            } else {
              ben::ffi_free(buf);
            }
          }
        }
        (void)(ben::ffi_call1(fn_close, fd));
      }
    }
  }
  BEN_TRACE_LINE(127);
  if (((ptr == static_cast<int64_t>(0LL)) || (sz < static_cast<int64_t>(12LL)))) {
    return RgbImage{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), dpi, {}};
  }
  BEN_TRACE_LINE(129);
  int64_t b0 = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(130);
  int64_t b1 = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(131);
  {
    b0 = ben::ffi_read_u8(ptr, static_cast<int64_t>(0LL));
    b1 = ben::ffi_read_u8(ptr, static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(134);
  if (((b0 != static_cast<int64_t>(80LL)) || (b1 != static_cast<int64_t>(54LL)))) {
    {
      ben::ffi_free(ptr);
    }
    return RgbImage{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), dpi, {}};
  }
  BEN_TRACE_LINE(138);
  auto rw = imgproc___parse_int(ptr, sz, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(139);
  auto w = ben::get_idx<0>(rw);
  BEN_TRACE_LINE(140);
  auto rh = imgproc___parse_int(ptr, sz, ben::get_idx<1>(rw));
  BEN_TRACE_LINE(141);
  auto h = ben::get_idx<0>(rh);
  BEN_TRACE_LINE(142);
  auto rm = imgproc___parse_int(ptr, sz, ben::get_idx<1>(rh));
  BEN_TRACE_LINE(143);
  auto maxv = ben::get_idx<0>(rm);
  BEN_TRACE_LINE(144);
  auto pos = ben::get_idx<1>(rm);
  BEN_TRACE_LINE(145);
  if ((pos < sz)) {
    pos += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(147);
  if (((((w <= static_cast<int64_t>(0LL)) || (h <= static_cast<int64_t>(0LL))) || (maxv != static_cast<int64_t>(255LL))) || ((pos + ((w * h) * static_cast<int64_t>(3LL))) > sz))) {
    {
      ben::ffi_free(ptr);
    }
    return RgbImage{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), dpi, {}};
  }
  BEN_TRACE_LINE(151);
  ben::Array<int64_t> data;
  BEN_TRACE_LINE(152);
  auto total = ((w * h) * static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(153);
  {
    auto base = (ptr + pos);
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < total)) {
      data.push_back(ben::ffi_read_u8(base, i));
      i += static_cast<int64_t>(1LL);
    }
    ben::ffi_free(ptr);
  }
  BEN_TRACE_LINE(160);
  return RgbImage{ben::move(w), ben::move(h), dpi, ben::move(data)};
}

bool imgproc__ppm_save_opt(const RgbImage& img, const ben::String& path, bool nul_safe) {
  BEN_TRACE_FN("imgproc__ppm_save_opt", "src/imgproc.ben", 163);
  BEN_TRACE_LINE(164);
  if ((((img.width <= static_cast<int64_t>(0LL)) || (img.height <= static_cast<int64_t>(0LL))) || path.empty())) {
    return false;
  }
  BEN_TRACE_LINE(166);
  auto n = ((img.width * img.height) * static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(167);
  if ((__ben_field_or_len(img.data) < n)) {
    return false;
  }
  BEN_TRACE_LINE(169);
  auto ok = false;
  BEN_TRACE_LINE(170);
  {
    auto buf = ben::ffi_alloc(n);
    if ((buf != static_cast<int64_t>(0LL))) {
      int64_t i = static_cast<int64_t>(0LL);
      while ((i < n)) {
        auto v = img.data[i];
        if ((v < static_cast<int64_t>(0LL))) {
          v = static_cast<int64_t>(0LL);
        }
        if ((v > static_cast<int64_t>(255LL))) {
          v = static_cast<int64_t>(255LL);
        }
        if ((nul_safe && (v == static_cast<int64_t>(0LL)))) {
          v = static_cast<int64_t>(1LL);
        }
        ben::ffi_write_u8(buf, i, v);
        i += static_cast<int64_t>(1LL);
      }
      ok = ffi__write_ppm(path, img.width, img.height, buf, n, static_cast<int64_t>(1LL), (img.width * static_cast<int64_t>(3LL)));
      ben::ffi_free(buf);
    }
  }
  BEN_TRACE_LINE(186);
  return ok;
}

bool imgproc__ppm_save(const RgbImage& img, const ben::String& path) {
  BEN_TRACE_FN("imgproc__ppm_save", "src/imgproc.ben", 188);
  BEN_TRACE_LINE(189);
  return imgproc__ppm_save_opt(img, path, false);
}

RgbImage imgproc__shrink(const RgbImage& img, int64_t max_side) {
  BEN_TRACE_FN("imgproc__shrink", "src/imgproc.ben", 192);
  BEN_TRACE_LINE(193);
  if (((img.width <= max_side) && (img.height <= max_side))) {
    return img;
  }
  BEN_TRACE_LINE(195);
  if ((((img.width <= static_cast<int64_t>(0LL)) || (img.height <= static_cast<int64_t>(0LL))) || (max_side <= static_cast<int64_t>(0LL)))) {
    return img;
  }
  BEN_TRACE_LINE(197);
  auto nw = max_side;
  BEN_TRACE_LINE(198);
  auto nh = ((img.height * max_side) / img.width);
  BEN_TRACE_LINE(199);
  if ((img.height > img.width)) {
    nh = max_side;
    nw = ((img.width * max_side) / img.height);
  }
  BEN_TRACE_LINE(202);
  if ((nw < static_cast<int64_t>(1LL))) {
    nw = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(204);
  if ((nh < static_cast<int64_t>(1LL))) {
    nh = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(206);
  ben::Array<int64_t> out;
  BEN_TRACE_LINE(207);
  auto y = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(208);
  while ((y < nh)) {
    auto sy = ((y * img.height) / nh);
    auto x = static_cast<int64_t>(0LL);
    while ((x < nw)) {
      auto sx = ((x * img.width) / nw);
      auto oi = (((sy * img.width) + sx) * static_cast<int64_t>(3LL));
      out.push_back(img.data[oi]);
      out.push_back(img.data[(oi + static_cast<int64_t>(1LL))]);
      out.push_back(img.data[(oi + static_cast<int64_t>(2LL))]);
      x += static_cast<int64_t>(1LL);
    }
    y += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(219);
  return RgbImage{ben::move(nw), ben::move(nh), img.dpi, ben::move(out)};
}

RgbImage imgproc__rotate_90(const RgbImage& img) {
  BEN_TRACE_FN("imgproc__rotate_90", "src/imgproc.ben", 221);
  BEN_TRACE_LINE(222);
  auto nw = img.height;
  BEN_TRACE_LINE(223);
  auto nh = img.width;
  BEN_TRACE_LINE(224);
  ben::Array<int64_t> out;
  BEN_TRACE_LINE(225);
  auto ny = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(226);
  while ((ny < nh)) {
    auto nx = static_cast<int64_t>(0LL);
    while ((nx < nw)) {
      auto ox = ny;
      auto oy = ((img.height - static_cast<int64_t>(1LL)) - nx);
      auto oi = (((oy * img.width) + ox) * static_cast<int64_t>(3LL));
      out.push_back(img.data[oi]);
      out.push_back(img.data[(oi + static_cast<int64_t>(1LL))]);
      out.push_back(img.data[(oi + static_cast<int64_t>(2LL))]);
      nx += static_cast<int64_t>(1LL);
    }
    ny += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(237);
  return RgbImage{ben::move(nw), ben::move(nh), img.dpi, ben::move(out)};
}

RgbImage imgproc__rotate_neg90(const RgbImage& img) {
  BEN_TRACE_FN("imgproc__rotate_neg90", "src/imgproc.ben", 243);
  BEN_TRACE_LINE(244);
  auto nw = img.height;
  BEN_TRACE_LINE(245);
  auto nh = img.width;
  BEN_TRACE_LINE(246);
  ben::Array<int64_t> out;
  BEN_TRACE_LINE(247);
  auto ny = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(248);
  while ((ny < nh)) {
    auto nx = static_cast<int64_t>(0LL);
    while ((nx < nw)) {
      auto ox = ((img.width - static_cast<int64_t>(1LL)) - ny);
      auto oy = nx;
      auto oi = (((oy * img.width) + ox) * static_cast<int64_t>(3LL));
      out.push_back(img.data[oi]);
      out.push_back(img.data[(oi + static_cast<int64_t>(1LL))]);
      out.push_back(img.data[(oi + static_cast<int64_t>(2LL))]);
      nx += static_cast<int64_t>(1LL);
    }
    ny += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(259);
  return RgbImage{ben::move(nw), ben::move(nh), img.dpi, ben::move(out)};
}

RgbImage imgproc__rotate_image(const RgbImage& img, int64_t degrees) {
  BEN_TRACE_FN("imgproc__rotate_image", "src/imgproc.ben", 265);
  BEN_TRACE_LINE(266);
  if ((degrees == static_cast<int64_t>(90LL))) {
    return imgproc__rotate_90(img);
  }
  BEN_TRACE_LINE(268);
  if (((degrees == (-static_cast<int64_t>(90LL))) || (degrees == static_cast<int64_t>(270LL)))) {
    return imgproc__rotate_neg90(img);
  }
  BEN_TRACE_LINE(270);
  if (((degrees == static_cast<int64_t>(180LL)) || (degrees == (-static_cast<int64_t>(180LL))))) {
    return imgproc__rotate_90(imgproc__rotate_90(img));
  }
  BEN_TRACE_LINE(272);
  return img;
}

ben::Array<int64_t> imgproc___sort_i64_small(const ben::Array<int64_t>& xs) {
  BEN_TRACE_FN("imgproc___sort_i64_small", "src/imgproc.ben", 274);
  BEN_TRACE_LINE(275);
  auto a = xs;
  BEN_TRACE_LINE(276);
  auto n = __ben_field_or_len(a);
  BEN_TRACE_LINE(277);
  auto i = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(278);
  while ((i < n)) {
    auto key = a[i];
    auto j = (i - static_cast<int64_t>(1LL));
    while (((j >= static_cast<int64_t>(0LL)) && (a[j] > key))) {
      a.set((j + static_cast<int64_t>(1LL)), a[j]);
      j -= static_cast<int64_t>(1LL);
    }
    a.set((j + static_cast<int64_t>(1LL)), key);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(286);
  return a;
}

int64_t imgproc__border_level(const RgbImage& img) {
  BEN_TRACE_FN("imgproc__border_level", "src/imgproc.ben", 289);
  BEN_TRACE_LINE(290);
  if (((img.width <= static_cast<int64_t>(0LL)) || (img.height <= static_cast<int64_t>(0LL)))) {
    return static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(292);
  ben::Array<int64_t> vals;
  BEN_TRACE_LINE(293);
  auto step_x = (img.width / static_cast<int64_t>(32LL));
  BEN_TRACE_LINE(294);
  if ((step_x < static_cast<int64_t>(1LL))) {
    step_x = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(296);
  auto x = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(297);
  while ((x < img.width)) {
    vals.push_back(imgproc__rgb_get_luma(img, x, static_cast<int64_t>(0LL)));
    vals.push_back(imgproc__rgb_get_luma(img, x, (img.height - static_cast<int64_t>(1LL))));
    x += step_x;
  }
  BEN_TRACE_LINE(301);
  auto step_y = (img.height / static_cast<int64_t>(32LL));
  BEN_TRACE_LINE(302);
  if ((step_y < static_cast<int64_t>(1LL))) {
    step_y = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(304);
  auto y = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(305);
  while ((y < img.height)) {
    vals.push_back(imgproc__rgb_get_luma(img, static_cast<int64_t>(0LL), y));
    vals.push_back(imgproc__rgb_get_luma(img, (img.width - static_cast<int64_t>(1LL)), y));
    y += step_y;
  }
  BEN_TRACE_LINE(309);
  auto sorted = imgproc___sort_i64_small(vals);
  BEN_TRACE_LINE(310);
  return sorted[(__ben_field_or_len(sorted) / static_cast<int64_t>(2LL))];
}

ben::Array<int64_t> imgproc__border_rgb(const RgbImage& img) {
  BEN_TRACE_FN("imgproc__border_rgb", "src/imgproc.ben", 313);
  BEN_TRACE_LINE(314);
  if (((img.width <= static_cast<int64_t>(0LL)) || (img.height <= static_cast<int64_t>(0LL)))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
  }
  BEN_TRACE_LINE(316);
  ben::Array<int64_t> rs;
  BEN_TRACE_LINE(317);
  ben::Array<int64_t> gs;
  BEN_TRACE_LINE(318);
  ben::Array<int64_t> bs;
  BEN_TRACE_LINE(319);
  auto step_x = (img.width / static_cast<int64_t>(24LL));
  BEN_TRACE_LINE(320);
  if ((step_x < static_cast<int64_t>(1LL))) {
    step_x = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(322);
  auto x = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(323);
  while ((x < img.width)) {
    auto i0 = (x * static_cast<int64_t>(3LL));
    auto i1 = ((((img.height - static_cast<int64_t>(1LL)) * img.width) + x) * static_cast<int64_t>(3LL));
    rs.push_back(img.data[i0]);
    gs.push_back(img.data[(i0 + static_cast<int64_t>(1LL))]);
    bs.push_back(img.data[(i0 + static_cast<int64_t>(2LL))]);
    rs.push_back(img.data[i1]);
    gs.push_back(img.data[(i1 + static_cast<int64_t>(1LL))]);
    bs.push_back(img.data[(i1 + static_cast<int64_t>(2LL))]);
    x += step_x;
  }
  BEN_TRACE_LINE(333);
  auto s_r = imgproc___sort_i64_small(rs);
  BEN_TRACE_LINE(334);
  auto s_g = imgproc___sort_i64_small(gs);
  BEN_TRACE_LINE(335);
  auto s_b = imgproc___sort_i64_small(bs);
  BEN_TRACE_LINE(336);
  auto mid = (__ben_field_or_len(s_r) / static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(337);
  return ben::make_arr_or_tup(s_r[mid], s_g[mid], s_b[mid]);
}

double imgproc__to_f64(int64_t x) {
  BEN_TRACE_FN("imgproc__to_f64", "src/imgproc.ben", 340);
  BEN_TRACE_LINE(340);
  return static_cast<double>(x);
}

int64_t imgproc__to_i64(double v) {
  BEN_TRACE_FN("imgproc__to_i64", "src/imgproc.ben", 342);
  BEN_TRACE_LINE(343);
  if ((v < 0.0)) {
    return (static_cast<int64_t>(0LL) - imgproc__to_i64((0.0 - v)));
  }
  BEN_TRACE_LINE(345);
  if ((v < 1.0)) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(347);
  int64_t hi = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(348);
  while (((static_cast<double>(hi) <= v) && (hi < static_cast<int64_t>(1073741824LL)))) {
    hi = (hi * static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(350);
  int64_t lo = (hi / static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(351);
  int64_t ans = lo;
  BEN_TRACE_LINE(352);
  while ((lo <= hi)) {
    auto mid = (lo + ((hi - lo) / static_cast<int64_t>(2LL)));
    if ((static_cast<double>(mid) <= v)) {
      ans = mid;
      lo = (mid + static_cast<int64_t>(1LL));
    } else {
      hi = (mid - static_cast<int64_t>(1LL));
    }
  }
  BEN_TRACE_LINE(359);
  return ans;
}

int64_t imgproc__otsu_threshold(const RgbImage& img) {
  BEN_TRACE_FN("imgproc__otsu_threshold", "src/imgproc.ben", 361);
  BEN_TRACE_LINE(362);
  ben::Array<int64_t> hist;
  BEN_TRACE_LINE(363);
  auto hi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(364);
  while ((hi < static_cast<int64_t>(256LL))) {
    hist.push_back(static_cast<int64_t>(0LL));
    hi += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(367);
  int64_t total = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(368);
  double sum = 0.0;
  BEN_TRACE_LINE(369);
  auto y = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(370);
  while ((y < img.height)) {
    auto x = static_cast<int64_t>(0LL);
    while ((x < img.width)) {
      auto l = imgproc__rgb_get_luma(img, x, y);
      hist.set(l, (hist[l] + static_cast<int64_t>(1LL)));
      total += static_cast<int64_t>(1LL);
      sum += imgproc__to_f64(l);
      x += static_cast<int64_t>(1LL);
    }
    y += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(379);
  if ((total == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(128LL);
  }
  BEN_TRACE_LINE(381);
  double sum_b = 0.0;
  BEN_TRACE_LINE(382);
  int64_t w_b = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(383);
  double best = 0.0;
  BEN_TRACE_LINE(384);
  int64_t level = static_cast<int64_t>(128LL);
  BEN_TRACE_LINE(385);
  auto t = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(386);
  while ((t < static_cast<int64_t>(256LL))) {
    auto c = hist[t];
    w_b += c;
    if ((w_b > static_cast<int64_t>(0LL))) {
      auto w_f = (total - w_b);
      if ((w_f == static_cast<int64_t>(0LL))) {
        break;
      }
      sum_b += (imgproc__to_f64(t) * imgproc__to_f64(c));
      auto m_b = (sum_b / imgproc__to_f64(w_b));
      auto m_f = ((sum - sum_b) / imgproc__to_f64(w_f));
      auto diff = (m_b - m_f);
      auto between = (((imgproc__to_f64(w_b) * imgproc__to_f64(w_f)) * diff) * diff);
      if ((between > best)) {
        best = between;
        level = t;
      }
    }
    t += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(402);
  return level;
}

double imgproc___proj_score(const ben::Array<double>& ink_x, const ben::Array<double>& ink_y, double diag, int64_t bins, double deg) {
  BEN_TRACE_FN("imgproc___proj_score", "src/imgproc.ben", 404);
  BEN_TRACE_LINE(405);
  auto rad = (deg * 0.017453292519943295);
  BEN_TRACE_LINE(406);
  auto s = math__sin(rad);
  BEN_TRACE_LINE(407);
  auto c = math__cos(rad);
  BEN_TRACE_LINE(408);
  ben::Array<int64_t> hist;
  BEN_TRACE_LINE(409);
  auto bi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(410);
  while ((bi < bins)) {
    hist.push_back(static_cast<int64_t>(0LL));
    bi += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(413);
  auto n = __ben_field_or_len(ink_x);
  BEN_TRACE_LINE(414);
  auto i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(415);
  while ((i < n)) {
    auto r = (((ink_y[i] * c) - (ink_x[i] * s)) + diag);
    auto idx = imgproc__to_i64(r);
    if (((idx >= static_cast<int64_t>(0LL)) && (idx < bins))) {
      hist.set(idx, (hist[idx] + static_cast<int64_t>(1LL)));
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(421);
  double sc = 0.0;
  BEN_TRACE_LINE(422);
  auto k = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(423);
  while (((k + static_cast<int64_t>(1LL)) < bins)) {
    auto d = imgproc__to_f64((hist[(k + static_cast<int64_t>(1LL))] - hist[k]));
    sc += (d * d);
    k += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(427);
  return sc;
}

double imgproc__skew_angle(const RgbImage& img) {
  BEN_TRACE_FN("imgproc__skew_angle", "src/imgproc.ben", 430);
  BEN_TRACE_LINE(431);
  if (((img.width < static_cast<int64_t>(16LL)) || (img.height < static_cast<int64_t>(16LL)))) {
    return 0.0;
  }
  BEN_TRACE_LINE(433);
  auto small = imgproc__shrink(img, static_cast<int64_t>(600LL));
  BEN_TRACE_LINE(434);
  auto level = imgproc__otsu_threshold(small);
  BEN_TRACE_LINE(435);
  if ((level > static_cast<int64_t>(200LL))) {
    level = static_cast<int64_t>(200LL);
  }
  BEN_TRACE_LINE(437);
  ben::Array<double> ink_x;
  BEN_TRACE_LINE(438);
  ben::Array<double> ink_y;
  BEN_TRACE_LINE(439);
  auto y = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(440);
  while ((y < small.height)) {
    auto x = static_cast<int64_t>(0LL);
    while ((x < small.width)) {
      if ((imgproc__rgb_get_luma(small, x, y) <= level)) {
        ink_x.push_back(imgproc__to_f64(x));
        ink_y.push_back(imgproc__to_f64(y));
      }
      x += static_cast<int64_t>(1LL);
    }
    y += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(448);
  auto total_px = (small.width * small.height);
  BEN_TRACE_LINE(449);
  if (((__ben_field_or_len(ink_x) < static_cast<int64_t>(150LL)) || (imgproc__to_f64(__ben_field_or_len(ink_x)) > (0.5 * imgproc__to_f64(total_px))))) {
    return 0.0;
  }
  BEN_TRACE_LINE(451);
  auto diag = math__sqrt_f64(imgproc__to_f64(((small.width * small.width) + (small.height * small.height))));
  BEN_TRACE_LINE(452);
  auto bins = (imgproc__to_i64((diag * 2.0)) + static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(453);
  auto base_sc = imgproc___proj_score(ink_x, ink_y, diag, bins, 0.0);
  BEN_TRACE_LINE(454);
  auto best_deg = 0.0;
  BEN_TRACE_LINE(455);
  auto best_sc = base_sc;
  BEN_TRACE_LINE(456);
  auto a = (-10.0);
  BEN_TRACE_LINE(457);
  while ((a <= 10.01)) {
    auto sc = imgproc___proj_score(ink_x, ink_y, diag, bins, a);
    if ((sc > best_sc)) {
      best_sc = sc;
      best_deg = a;
    }
    a += 0.5;
  }
  BEN_TRACE_LINE(463);
  auto centre = best_deg;
  BEN_TRACE_LINE(464);
  a = (centre - 0.5);
  BEN_TRACE_LINE(465);
  while ((a <= (centre + 0.501))) {
    auto sc = imgproc___proj_score(ink_x, ink_y, diag, bins, a);
    if ((sc > best_sc)) {
      best_sc = sc;
      best_deg = a;
    }
    a += 0.05;
  }
  BEN_TRACE_LINE(471);
  if (((math__fabs(best_deg) < 0.1) || (best_sc < (base_sc * 1.02)))) {
    return 0.0;
  }
  BEN_TRACE_LINE(473);
  return best_deg;
}

RgbImage imgproc__rotate_free(const RgbImage& img, double degrees) {
  BEN_TRACE_FN("imgproc__rotate_free", "src/imgproc.ben", 476);
  BEN_TRACE_LINE(477);
  if ((((math__fabs(degrees) < 0.01) || (img.width <= static_cast<int64_t>(0LL))) || (img.height <= static_cast<int64_t>(0LL)))) {
    return img;
  }
  BEN_TRACE_LINE(479);
  auto fill = imgproc__border_rgb(img);
  BEN_TRACE_LINE(480);
  auto rad = ((0.0 - degrees) * 0.017453292519943295);
  BEN_TRACE_LINE(481);
  auto s = math__sin(rad);
  BEN_TRACE_LINE(482);
  auto c = math__cos(rad);
  BEN_TRACE_LINE(483);
  auto w = img.width;
  BEN_TRACE_LINE(484);
  auto h = img.height;
  BEN_TRACE_LINE(485);
  auto cx = (imgproc__to_f64(w) / 2.0);
  BEN_TRACE_LINE(486);
  auto cy = (imgproc__to_f64(h) / 2.0);
  BEN_TRACE_LINE(487);
  auto max_sx = imgproc__to_f64((w - static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(488);
  auto max_sy = imgproc__to_f64((h - static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(489);
  ben::Array<int64_t> out;
  BEN_TRACE_LINE(490);
  auto y = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(491);
  while ((y < h)) {
    auto dy = ((imgproc__to_f64(y) + 0.5) - cy);
    auto x = static_cast<int64_t>(0LL);
    while ((x < w)) {
      auto dx = ((imgproc__to_f64(x) + 0.5) - cx);
      auto sx = ((((dx * c) - (dy * s)) + cx) - 0.5);
      auto sy = ((((dx * s) + (dy * c)) + cy) - 0.5);
      if (((((sx < 0.0) || (sy < 0.0)) || (sx > max_sx)) || (sy > max_sy))) {
        out.push_back(ben::get_idx<0>(fill));
        out.push_back(ben::get_idx<1>(fill));
        out.push_back(ben::get_idx<2>(fill));
      } else {
        auto x0 = imgproc__to_i64(sx);
        auto y0 = imgproc__to_i64(sy);
        if ((x0 < static_cast<int64_t>(0LL))) {
          x0 = static_cast<int64_t>(0LL);
        }
        if ((y0 < static_cast<int64_t>(0LL))) {
          y0 = static_cast<int64_t>(0LL);
        }
        auto x1 = (x0 + static_cast<int64_t>(1LL));
        auto y1 = (y0 + static_cast<int64_t>(1LL));
        if ((x1 >= w)) {
          x1 = (w - static_cast<int64_t>(1LL));
        }
        if ((y1 >= h)) {
          y1 = (h - static_cast<int64_t>(1LL));
        }
        auto fx = (sx - imgproc__to_f64(x0));
        auto fy = (sy - imgproc__to_f64(y0));
        auto i00 = (((y0 * w) + x0) * static_cast<int64_t>(3LL));
        auto i10 = (((y0 * w) + x1) * static_cast<int64_t>(3LL));
        auto i01 = (((y1 * w) + x0) * static_cast<int64_t>(3LL));
        auto i11 = (((y1 * w) + x1) * static_cast<int64_t>(3LL));
        auto k = static_cast<int64_t>(0LL);
        while ((k < static_cast<int64_t>(3LL))) {
          auto a0 = ((imgproc__to_f64(img.data[(i00 + k)]) * (1.0 - fx)) + (imgproc__to_f64(img.data[(i10 + k)]) * fx));
          auto b0 = ((imgproc__to_f64(img.data[(i01 + k)]) * (1.0 - fx)) + (imgproc__to_f64(img.data[(i11 + k)]) * fx));
          auto val = imgproc__to_i64((((a0 * (1.0 - fy)) + (b0 * fy)) + 0.5));
          out.push_back(val);
          k += static_cast<int64_t>(1LL);
        }
      }
      x += static_cast<int64_t>(1LL);
    }
    y += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(530);
  return RgbImage{ben::move(w), ben::move(h), img.dpi, ben::move(out)};
}

RgbImage imgproc__deskew(const RgbImage& img) {
  BEN_TRACE_FN("imgproc__deskew", "src/imgproc.ben", 533);
  BEN_TRACE_LINE(534);
  auto ang = imgproc__skew_angle(img);
  BEN_TRACE_LINE(535);
  if ((math__fabs(ang) < 0.1)) {
    return img;
  }
  BEN_TRACE_LINE(537);
  return imgproc__rotate_free(img, (0.0 - ang));
}

CropBounds imgproc__content_bounds(const RgbImage& img) {
  BEN_TRACE_FN("imgproc__content_bounds", "src/imgproc.ben", 540);
  BEN_TRACE_LINE(541);
  if (((img.width < static_cast<int64_t>(16LL)) || (img.height < static_cast<int64_t>(16LL)))) {
    return CropBounds{0.0, 0.0, 1.0, 1.0, false};
  }
  BEN_TRACE_LINE(543);
  auto small = imgproc__shrink(img, static_cast<int64_t>(600LL));
  BEN_TRACE_LINE(544);
  auto bg = imgproc__border_level(small);
  BEN_TRACE_LINE(545);
  auto w = small.width;
  BEN_TRACE_LINE(546);
  auto h = small.height;
  BEN_TRACE_LINE(547);
  auto mx = (w / static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(548);
  if ((mx < static_cast<int64_t>(1LL))) {
    mx = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(550);
  auto my = (h / static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(551);
  if ((my < static_cast<int64_t>(1LL))) {
    my = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(553);
  auto min_row = (((w - (static_cast<int64_t>(2LL) * mx)) * static_cast<int64_t>(4LL)) / static_cast<int64_t>(1000LL));
  BEN_TRACE_LINE(554);
  if ((min_row < static_cast<int64_t>(2LL))) {
    min_row = static_cast<int64_t>(2LL);
  }
  BEN_TRACE_LINE(556);
  auto min_col = (((h - (static_cast<int64_t>(2LL) * my)) * static_cast<int64_t>(4LL)) / static_cast<int64_t>(1000LL));
  BEN_TRACE_LINE(557);
  if ((min_col < static_cast<int64_t>(2LL))) {
    min_col = static_cast<int64_t>(2LL);
  }
  BEN_TRACE_LINE(559);
  auto first_y = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(560);
  auto last_y = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(561);
  auto y = my;
  BEN_TRACE_LINE(562);
  while ((y < (h - my))) {
    auto cnt = static_cast<int64_t>(0LL);
    auto x = mx;
    while ((x < (w - mx))) {
      auto d = (imgproc__rgb_get_luma(small, x, y) - bg);
      if (((d > static_cast<int64_t>(28LL)) || (d < (-static_cast<int64_t>(28LL))))) {
        cnt += static_cast<int64_t>(1LL);
        if ((cnt >= min_row)) {
          break;
        }
      }
      x += static_cast<int64_t>(1LL);
    }
    if ((cnt >= min_row)) {
      if ((first_y < static_cast<int64_t>(0LL))) {
        first_y = y;
      }
      last_y = y;
    }
    y += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(577);
  if ((first_y < static_cast<int64_t>(0LL))) {
    return CropBounds{0.0, 0.0, 1.0, 1.0, false};
  }
  BEN_TRACE_LINE(579);
  auto first_x = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(580);
  auto last_x = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(581);
  auto x = mx;
  BEN_TRACE_LINE(582);
  while ((x < (w - mx))) {
    auto cnt = static_cast<int64_t>(0LL);
    auto yy = my;
    while ((yy < (h - my))) {
      auto d = (imgproc__rgb_get_luma(small, x, yy) - bg);
      if (((d > static_cast<int64_t>(28LL)) || (d < (-static_cast<int64_t>(28LL))))) {
        cnt += static_cast<int64_t>(1LL);
        if ((cnt >= min_col)) {
          break;
        }
      }
      yy += static_cast<int64_t>(1LL);
    }
    if ((cnt >= min_col)) {
      if ((first_x < static_cast<int64_t>(0LL))) {
        first_x = x;
      }
      last_x = x;
    }
    x += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(597);
  if ((first_x < static_cast<int64_t>(0LL))) {
    return CropBounds{0.0, 0.0, 1.0, 1.0, false};
  }
  BEN_TRACE_LINE(599);
  auto min_wh = w;
  BEN_TRACE_LINE(600);
  if ((h < min_wh)) {
    min_wh = h;
  }
  BEN_TRACE_LINE(602);
  auto pad = (imgproc__to_f64(min_wh) * 0.012);
  BEN_TRACE_LINE(603);
  auto fx0 = ((imgproc__to_f64(first_x) - pad) / imgproc__to_f64(w));
  BEN_TRACE_LINE(604);
  auto fy0 = ((imgproc__to_f64(first_y) - pad) / imgproc__to_f64(h));
  BEN_TRACE_LINE(605);
  auto fx1 = ((imgproc__to_f64((last_x + static_cast<int64_t>(1LL))) + pad) / imgproc__to_f64(w));
  BEN_TRACE_LINE(606);
  auto fy1 = ((imgproc__to_f64((last_y + static_cast<int64_t>(1LL))) + pad) / imgproc__to_f64(h));
  BEN_TRACE_LINE(607);
  if ((fx0 < 0.0)) {
    fx0 = 0.0;
  }
  BEN_TRACE_LINE(609);
  if ((fy0 < 0.0)) {
    fy0 = 0.0;
  }
  BEN_TRACE_LINE(611);
  if ((fx1 > 1.0)) {
    fx1 = 1.0;
  }
  BEN_TRACE_LINE(613);
  if ((fy1 > 1.0)) {
    fy1 = 1.0;
  }
  BEN_TRACE_LINE(615);
  auto area = ((fx1 - fx0) * (fy1 - fy0));
  BEN_TRACE_LINE(616);
  if (((area > 0.96) || (area < 0.002))) {
    return CropBounds{0.0, 0.0, 1.0, 1.0, false};
  }
  BEN_TRACE_LINE(618);
  return CropBounds{ben::move(fx0), ben::move(fy0), ben::move(fx1), ben::move(fy1), true};
}

RgbImage imgproc__crop_fraction(const RgbImage& img, const CropBounds& b) {
  BEN_TRACE_FN("imgproc__crop_fraction", "src/imgproc.ben", 620);
  BEN_TRACE_LINE(621);
  if ((!b.valid)) {
    return img;
  }
  BEN_TRACE_LINE(623);
  auto x0 = imgproc__to_i64((b.x0 * imgproc__to_f64(img.width)));
  BEN_TRACE_LINE(624);
  auto y0 = imgproc__to_i64((b.y0 * imgproc__to_f64(img.height)));
  BEN_TRACE_LINE(625);
  auto x1 = imgproc__to_i64((b.x1 * imgproc__to_f64(img.width)));
  BEN_TRACE_LINE(626);
  auto y1 = imgproc__to_i64((b.y1 * imgproc__to_f64(img.height)));
  BEN_TRACE_LINE(627);
  if ((x0 < static_cast<int64_t>(0LL))) {
    x0 = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(629);
  if ((y0 < static_cast<int64_t>(0LL))) {
    y0 = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(631);
  if ((x1 > img.width)) {
    x1 = img.width;
  }
  BEN_TRACE_LINE(633);
  if ((y1 > img.height)) {
    y1 = img.height;
  }
  BEN_TRACE_LINE(635);
  auto nw = (x1 - x0);
  BEN_TRACE_LINE(636);
  auto nh = (y1 - y0);
  BEN_TRACE_LINE(637);
  if (((nw <= static_cast<int64_t>(1LL)) || (nh <= static_cast<int64_t>(1LL)))) {
    return img;
  }
  BEN_TRACE_LINE(639);
  ben::Array<int64_t> out;
  BEN_TRACE_LINE(640);
  auto y = ben::move(y0);
  BEN_TRACE_LINE(641);
  while ((y < y1)) {
    auto x = x0;
    while ((x < x1)) {
      auto oi = (((y * img.width) + x) * static_cast<int64_t>(3LL));
      out.push_back(img.data[oi]);
      out.push_back(img.data[(oi + static_cast<int64_t>(1LL))]);
      out.push_back(img.data[(oi + static_cast<int64_t>(2LL))]);
      x += static_cast<int64_t>(1LL);
    }
    y += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(650);
  return RgbImage{ben::move(nw), ben::move(nh), img.dpi, ben::move(out)};
}

RgbImage imgproc__autocrop(const RgbImage& img) {
  BEN_TRACE_FN("imgproc__autocrop", "src/imgproc.ben", 657);
  BEN_TRACE_LINE(658);
  auto b = imgproc__content_bounds(img);
  BEN_TRACE_LINE(659);
  if ((!b.valid)) {
    return img;
  }
  BEN_TRACE_LINE(661);
  return imgproc__crop_fraction(img, b);
}

