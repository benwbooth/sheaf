#include "ben_common.hpp"

ben::String export__unique_path(const ben::String& dir, const ben::String& base_name, const ben::String& ext) {
  BEN_TRACE_FN("export__unique_path", "src/export.ben", 15);
  BEN_TRACE_LINE(16);
  auto first = (ben::to_str(dir) + ben::String("/") + ben::to_str(base_name) + ben::String(".") + ben::to_str(ext));
  BEN_TRACE_LINE(17);
  if ((!fs__path_exists(first))) {
    return first;
  }
  BEN_TRACE_LINE(19);
  auto n = static_cast<int64_t>(2LL);
  BEN_TRACE_LINE(20);
  while ((n < static_cast<int64_t>(1000LL))) {
    auto cand = (ben::to_str(dir) + ben::String("/") + ben::to_str(base_name) + ben::String(" (") + ben::to_str(n) + ben::String(").") + ben::to_str(ext));
    if ((!fs__path_exists(cand))) {
      return cand;
    }
    n += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(25);
  return (ben::to_str(dir) + ben::String("/") + ben::to_str(base_name) + ben::String("-new.") + ben::to_str(ext));
}

ben::String export__sanitize_name(const ben::String& name) {
  BEN_TRACE_FN("export__sanitize_name", "src/export.ben", 27);
  BEN_TRACE_LINE(28);
  auto trimmed = name.trim();
  BEN_TRACE_LINE(29);
  auto s = string__replace(trimmed, ben::make_arr_or_tup(ben::String("/"), ben::String("-")));
  BEN_TRACE_LINE(30);
  if (((s.empty() || (s == ben::String("."))) || (s == ben::String("..")))) {
    return ben::String("Scan");
  }
  BEN_TRACE_LINE(32);
  return s;
}

ben::String export___find_nix_lib(const ben::String& pkg_sub, const ben::String& rel_lib) {
  BEN_TRACE_FN("export___find_nix_lib", "src/export.ben", 34);
  BEN_TRACE_LINE(35);
  if ((!fs__path_exists(ben::String("/nix/store")))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(37);
  { auto __ben_iter = fs__list_dir(ben::String("/nix/store"));
  for (const auto& e : __ben_iter) {
    if (ben::contains_any(e, pkg_sub)) {
      auto cand = (ben::String("/nix/store/") + ben::to_str(e) + ben::String("/") + ben::to_str(rel_lib));
      if (fs__path_exists(cand)) {
        return cand;
      }
    }
  } }
  BEN_TRACE_LINE(42);
  return ben::String("");
}

int64_t export___dlopen_smart(const ben::String& name, const ben::String& pkg_sub, const ben::String& rel_lib) {
  BEN_TRACE_FN("export___dlopen_smart", "src/export.ben", 44);
  BEN_TRACE_LINE(45);
  {
    auto h = ben::ffi_dlopen(name);
    if ((h != static_cast<int64_t>(0LL))) {
      return h;
    }
    auto alt = export___find_nix_lib(pkg_sub, rel_lib);
    if ((!alt.empty())) {
      return ben::ffi_dlopen(alt);
    }
  }
  BEN_TRACE_LINE(52);
  return static_cast<int64_t>(0LL);
}

ben::String export__tessdata_dir() {
  BEN_TRACE_FN("export__tessdata_dir", "src/export.ben", 54);
  BEN_TRACE_LINE(55);
  auto e1 = ben::or_else(ben::env_get(ben::String("SHEAF_TESSDATA")), ben::String(""));
  BEN_TRACE_LINE(56);
  if (((!e1.empty()) && fs__path_exists(e1))) {
    return e1;
  }
  BEN_TRACE_LINE(58);
  auto e2 = ben::or_else(ben::env_get(ben::String("TESSDATA_PREFIX")), ben::String(""));
  BEN_TRACE_LINE(59);
  if (((!e2.empty()) && fs__path_exists(e2))) {
    return e2;
  }
  BEN_TRACE_LINE(61);
  if (fs__path_exists(ben::String("/usr/share/tessdata"))) {
    return ben::String("/usr/share/tessdata");
  }
  BEN_TRACE_LINE(63);
  return export___find_nix_lib(ben::String("-tesseract-"), ben::String("share/tessdata"));
}

ben::Array<ben::String> export__ocr_languages() {
  BEN_TRACE_FN("export__ocr_languages", "src/export.ben", 65);
  BEN_TRACE_LINE(66);
  auto dir = export__tessdata_dir();
  BEN_TRACE_LINE(67);
  if ((dir.empty() || (!fs__path_exists(dir)))) {
    return {};
  }
  BEN_TRACE_LINE(69);
  ben::Array<ben::String> langs;
  BEN_TRACE_LINE(70);
  { auto __ben_iter = fs__list_dir(dir);
  for (const auto& name : __ben_iter) {
    if (ben::str_ends_with(name, ben::String(".traineddata"))) {
      auto code = ben::ben_slice(name, static_cast<int64_t>(0LL), (__ben_field_or_len(name) - static_cast<int64_t>(12LL)));
      if ((((code != ben::String("osd")) && (code != ben::String("equ"))) && (!code.empty()))) {
        langs.push_back(code);
      }
    }
  } }
  BEN_TRACE_LINE(75);
  return langs;
}

int64_t export___zlib_compress(int64_t src_ptr, int64_t src_len, int64_t out_len_ptr) {
  BEN_TRACE_FN("export___zlib_compress", "src/export.ben", 77);
  BEN_TRACE_LINE(78);
  {
    auto z = export___dlopen_smart(ben::String("libz.so.1"), ben::String("-zlib-"), ben::String("lib/libz.so.1"));
    if ((z == static_cast<int64_t>(0LL))) {
      return static_cast<int64_t>(0LL);
    }
    auto fn_comp = ben::ffi_dlsym(z, ben::String("compress2"));
    if ((fn_comp == static_cast<int64_t>(0LL))) {
      return static_cast<int64_t>(0LL);
    }
    auto cap = ((src_len + (src_len / static_cast<int64_t>(100LL))) + static_cast<int64_t>(64LL));
    auto dst = ben::ffi_alloc(cap);
    if ((dst == static_cast<int64_t>(0LL))) {
      return static_cast<int64_t>(0LL);
    }
    ben::ffi_write_i64(out_len_ptr, static_cast<int64_t>(0LL), cap);
    auto rc = (ben::ffi_call5(fn_comp, dst, out_len_ptr, src_ptr, src_len, static_cast<int64_t>(6LL)) & static_cast<int64_t>(4294967295LL));
    if ((rc == static_cast<int64_t>(0LL))) {
      return dst;
    }
    ben::ffi_free(dst);
  }
  BEN_TRACE_LINE(94);
  return static_cast<int64_t>(0LL);
}

void export___write_u32_be(int64_t ptr, int64_t off, int64_t val) {
  BEN_TRACE_FN("export___write_u32_be", "src/export.ben", 96);
  BEN_TRACE_LINE(97);
  {
    ben::ffi_write_u8(ptr, off, ((val / static_cast<int64_t>(16777216LL)) % static_cast<int64_t>(256LL)));
    ben::ffi_write_u8(ptr, (off + static_cast<int64_t>(1LL)), ((val / static_cast<int64_t>(65536LL)) % static_cast<int64_t>(256LL)));
    ben::ffi_write_u8(ptr, (off + static_cast<int64_t>(2LL)), ((val / static_cast<int64_t>(256LL)) % static_cast<int64_t>(256LL)));
    ben::ffi_write_u8(ptr, (off + static_cast<int64_t>(3LL)), (val % static_cast<int64_t>(256LL)));
  }
  BEN_TRACE_LINE(102);
  ben::Unit{};
}

int64_t export___crc32(int64_t ptr, int64_t len) {
  BEN_TRACE_FN("export___crc32", "src/export.ben", 104);
  BEN_TRACE_LINE(105);
  int64_t crc = static_cast<int64_t>(4294967295LL);
  BEN_TRACE_LINE(106);
  {
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < len)) {
      auto b = ben::ffi_read_u8(ptr, i);
      crc = (crc ^ b);
      int64_t k = static_cast<int64_t>(0LL);
      while ((k < static_cast<int64_t>(8LL))) {
        if (((crc & static_cast<int64_t>(1LL)) != static_cast<int64_t>(0LL))) {
          crc = ((crc >> static_cast<int64_t>(1LL)) ^ static_cast<int64_t>(3988292384LL));
        } else {
          crc = (crc >> static_cast<int64_t>(1LL));
        }
        k += static_cast<int64_t>(1LL);
      }
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(119);
  return (crc ^ static_cast<int64_t>(4294967295LL));
}

bool export___write_fd(int64_t fd, int64_t fn_write, int64_t ptr, int64_t len) {
  BEN_TRACE_FN("export___write_fd", "src/export.ben", 121);
  BEN_TRACE_LINE(122);
  int64_t off = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(123);
  {
    while ((off < len)) {
      auto n = ben::ffi_call3(fn_write, fd, (ptr + off), (len - off));
      if ((n <= static_cast<int64_t>(0LL))) {
        return false;
      }
      off += n;
    }
  }
  BEN_TRACE_LINE(129);
  return true;
}

bool export___write_png_chunk(int64_t fd, int64_t fn_write, const ben::String& tag, int64_t data_ptr, int64_t data_len) {
  BEN_TRACE_FN("export___write_png_chunk", "src/export.ben", 131);
  BEN_TRACE_LINE(132);
  {
    auto hdr = ben::ffi_alloc(static_cast<int64_t>(8LL));
    export___write_u32_be(hdr, static_cast<int64_t>(0LL), data_len);
    ben::ffi_write_u8(hdr, static_cast<int64_t>(4LL), ben::str_byte_at(tag, static_cast<int64_t>(0LL)));
    ben::ffi_write_u8(hdr, static_cast<int64_t>(5LL), ben::str_byte_at(tag, static_cast<int64_t>(1LL)));
    ben::ffi_write_u8(hdr, static_cast<int64_t>(6LL), ben::str_byte_at(tag, static_cast<int64_t>(2LL)));
    ben::ffi_write_u8(hdr, static_cast<int64_t>(7LL), ben::str_byte_at(tag, static_cast<int64_t>(3LL)));
    auto crc_buf = ben::ffi_alloc((static_cast<int64_t>(4LL) + data_len));
    ben::ffi_memcpy(crc_buf, (hdr + static_cast<int64_t>(4LL)), static_cast<int64_t>(4LL));
    if (((data_ptr != static_cast<int64_t>(0LL)) && (data_len > static_cast<int64_t>(0LL)))) {
      int64_t ci = static_cast<int64_t>(0LL);
      while ((ci < data_len)) {
        ben::ffi_write_u8(crc_buf, (static_cast<int64_t>(4LL) + ci), ben::ffi_read_u8(data_ptr, ci));
        ci += static_cast<int64_t>(1LL);
      }
    }
    auto crc = export___crc32(crc_buf, (static_cast<int64_t>(4LL) + data_len));
    ben::ffi_free(crc_buf);
    auto ok1 = export___write_fd(fd, fn_write, hdr, static_cast<int64_t>(8LL));
    ben::ffi_free(hdr);
    auto ok2 = true;
    if (((data_len > static_cast<int64_t>(0LL)) && (data_ptr != static_cast<int64_t>(0LL)))) {
      ok2 = export___write_fd(fd, fn_write, data_ptr, data_len);
    }
    auto cb = ben::ffi_alloc(static_cast<int64_t>(4LL));
    export___write_u32_be(cb, static_cast<int64_t>(0LL), crc);
    auto ok3 = export___write_fd(fd, fn_write, cb, static_cast<int64_t>(4LL));
    ben::ffi_free(cb);
    return ((ok1 && ok2) && ok3);
  }
  BEN_TRACE_LINE(158);
  return false;
}

bool export__write_png(const RgbImage& img, const ben::String& dest) {
  BEN_TRACE_FN("export__write_png", "src/export.ben", 161);
  BEN_TRACE_LINE(162);
  if (((img.width <= static_cast<int64_t>(0LL)) || (img.height <= static_cast<int64_t>(0LL)))) {
    return false;
  }
  BEN_TRACE_LINE(164);
  auto w = img.width;
  BEN_TRACE_LINE(165);
  auto h = img.height;
  BEN_TRACE_LINE(166);
  auto stride = ((w * static_cast<int64_t>(3LL)) + static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(167);
  auto raw_len = (stride * h);
  BEN_TRACE_LINE(168);
  auto ok = false;
  BEN_TRACE_LINE(169);
  {
    auto raw = ben::ffi_alloc(raw_len);
    if ((raw != static_cast<int64_t>(0LL))) {
      auto y = static_cast<int64_t>(0LL);
      while ((y < h)) {
        auto row_off = (y * stride);
        ben::ffi_write_u8(raw, row_off, static_cast<int64_t>(0LL));
        auto x = static_cast<int64_t>(0LL);
        while ((x < w)) {
          auto si = (((y * w) + x) * static_cast<int64_t>(3LL));
          auto di = ((row_off + static_cast<int64_t>(1LL)) + (x * static_cast<int64_t>(3LL)));
          ben::ffi_write_u8(raw, di, img.data[si]);
          ben::ffi_write_u8(raw, (di + static_cast<int64_t>(1LL)), img.data[(si + static_cast<int64_t>(1LL))]);
          ben::ffi_write_u8(raw, (di + static_cast<int64_t>(2LL)), img.data[(si + static_cast<int64_t>(2LL))]);
          x += static_cast<int64_t>(1LL);
        }
        y += static_cast<int64_t>(1LL);
      }
      auto zlen_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
      auto zbuf = export___zlib_compress(raw, raw_len, zlen_box);
      auto zlen = ben::ffi_read_i64(zlen_box, static_cast<int64_t>(0LL));
      ben::ffi_free(zlen_box);
      ben::ffi_free(raw);
      if (((zbuf != static_cast<int64_t>(0LL)) && (zlen > static_cast<int64_t>(0LL)))) {
        auto libc = ben::ffi_dlopen(ben::String(""));
        auto fn_open = ben::ffi_dlsym(libc, ben::String("open"));
        auto fn_write = ben::ffi_dlsym(libc, ben::String("write"));
        auto fn_close = ben::ffi_dlsym(libc, ben::String("close"));
        auto fd_raw = ben::ffi_call3(fn_open, ben::ffi_cstr(dest), static_cast<int64_t>(577LL), static_cast<int64_t>(420LL));
        auto fd_u = (fd_raw & static_cast<int64_t>(4294967295LL));
        auto fd = fd_u;
        if ((fd_u >= static_cast<int64_t>(2147483648LL))) {
          fd = (fd_u - static_cast<int64_t>(4294967296LL));
        }
        if ((fd >= static_cast<int64_t>(0LL))) {
          auto sig = ben::ffi_alloc(static_cast<int64_t>(8LL));
          ben::ffi_write_u8(sig, static_cast<int64_t>(0LL), static_cast<int64_t>(137LL));
          ben::ffi_write_u8(sig, static_cast<int64_t>(1LL), static_cast<int64_t>(80LL));
          ben::ffi_write_u8(sig, static_cast<int64_t>(2LL), static_cast<int64_t>(78LL));
          ben::ffi_write_u8(sig, static_cast<int64_t>(3LL), static_cast<int64_t>(71LL));
          ben::ffi_write_u8(sig, static_cast<int64_t>(4LL), static_cast<int64_t>(13LL));
          ben::ffi_write_u8(sig, static_cast<int64_t>(5LL), static_cast<int64_t>(10LL));
          ben::ffi_write_u8(sig, static_cast<int64_t>(6LL), static_cast<int64_t>(26LL));
          ben::ffi_write_u8(sig, static_cast<int64_t>(7LL), static_cast<int64_t>(10LL));
          (void)(export___write_fd(fd, fn_write, sig, static_cast<int64_t>(8LL)));
          ben::ffi_free(sig);
          auto ihdr = ben::ffi_alloc(static_cast<int64_t>(13LL));
          export___write_u32_be(ihdr, static_cast<int64_t>(0LL), w);
          export___write_u32_be(ihdr, static_cast<int64_t>(4LL), h);
          ben::ffi_write_u8(ihdr, static_cast<int64_t>(8LL), static_cast<int64_t>(8LL));
          ben::ffi_write_u8(ihdr, static_cast<int64_t>(9LL), static_cast<int64_t>(2LL));
          ben::ffi_write_u8(ihdr, static_cast<int64_t>(10LL), static_cast<int64_t>(0LL));
          ben::ffi_write_u8(ihdr, static_cast<int64_t>(11LL), static_cast<int64_t>(0LL));
          ben::ffi_write_u8(ihdr, static_cast<int64_t>(12LL), static_cast<int64_t>(0LL));
          (void)(export___write_png_chunk(fd, fn_write, ben::String("IHDR"), ihdr, static_cast<int64_t>(13LL)));
          ben::ffi_free(ihdr);
          auto dpi = img.dpi;
          if ((dpi <= static_cast<int64_t>(0LL))) {
            dpi = static_cast<int64_t>(300LL);
          }
          auto ppm_m = ((dpi * static_cast<int64_t>(10000LL)) / static_cast<int64_t>(254LL));
          auto phys = ben::ffi_alloc(static_cast<int64_t>(9LL));
          export___write_u32_be(phys, static_cast<int64_t>(0LL), ppm_m);
          export___write_u32_be(phys, static_cast<int64_t>(4LL), ppm_m);
          ben::ffi_write_u8(phys, static_cast<int64_t>(8LL), static_cast<int64_t>(1LL));
          (void)(export___write_png_chunk(fd, fn_write, ben::String("pHYs"), phys, static_cast<int64_t>(9LL)));
          ben::ffi_free(phys);
          (void)(export___write_png_chunk(fd, fn_write, ben::String("IDAT"), zbuf, zlen));
          ok = export___write_png_chunk(fd, fn_write, ben::String("IEND"), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
          (void)(ben::ffi_call1(fn_close, fd));
        }
        ben::ffi_free(zbuf);
      }
    }
  }
  BEN_TRACE_LINE(236);
  return ok;
}

bool export__write_jpeg_from_ppm(const ben::String& src_ppm, const ben::String& dest, int64_t quality, int64_t dpi) {
  BEN_TRACE_FN("export__write_jpeg_from_ppm", "src/export.ben", 239);
  BEN_TRACE_LINE(240);
  auto q = quality;
  BEN_TRACE_LINE(241);
  if ((q < static_cast<int64_t>(1LL))) {
    q = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(243);
  if ((q > static_cast<int64_t>(100LL))) {
    q = static_cast<int64_t>(100LL);
  }
  BEN_TRACE_LINE(245);
  auto ok = false;
  BEN_TRACE_LINE(246);
  {
    auto lep = export___dlopen_smart(ben::String("libleptonica.so.6"), ben::String("-leptonica-"), ben::String("lib/libleptonica.so.6"));
    if ((lep != static_cast<int64_t>(0LL))) {
      auto fn_read = ben::ffi_dlsym(lep, ben::String("pixRead"));
      auto fn_res = ben::ffi_dlsym(lep, ben::String("pixSetResolution"));
      auto fn_wjpg = ben::ffi_dlsym(lep, ben::String("pixWriteJpeg"));
      auto fn_dest = ben::ffi_dlsym(lep, ben::String("pixDestroy"));
      if ((((fn_read != static_cast<int64_t>(0LL)) && (fn_wjpg != static_cast<int64_t>(0LL))) && (fn_dest != static_cast<int64_t>(0LL)))) {
        auto pix = ben::ffi_call1(fn_read, ben::ffi_cstr(src_ppm));
        if ((pix != static_cast<int64_t>(0LL))) {
          if (((fn_res != static_cast<int64_t>(0LL)) && (dpi > static_cast<int64_t>(0LL)))) {
            (void)(ben::ffi_call3(fn_res, pix, dpi, dpi));
          }
          auto rc = (ben::ffi_call4(fn_wjpg, ben::ffi_cstr(dest), pix, q, static_cast<int64_t>(0LL)) & static_cast<int64_t>(4294967295LL));
          ok = (rc == static_cast<int64_t>(0LL));
          auto pbox = ben::ffi_alloc(static_cast<int64_t>(8LL));
          ben::ffi_write_i64(pbox, static_cast<int64_t>(0LL), pix);
          (void)(ben::ffi_call1(fn_dest, pbox));
          ben::ffi_free(pbox);
        }
      }
    }
  }
  BEN_TRACE_LINE(264);
  return ok;
}

int64_t export___encode_jpeg_mem(const ben::String& src_ppm, int64_t quality, int64_t dpi, int64_t out_len_ptr) {
  BEN_TRACE_FN("export___encode_jpeg_mem", "src/export.ben", 266);
  BEN_TRACE_LINE(267);
  auto q = quality;
  BEN_TRACE_LINE(268);
  if ((q < static_cast<int64_t>(1LL))) {
    q = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(270);
  if ((q > static_cast<int64_t>(100LL))) {
    q = static_cast<int64_t>(100LL);
  }
  BEN_TRACE_LINE(272);
  int64_t data_ptr = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(273);
  {
    auto lep = export___dlopen_smart(ben::String("libleptonica.so.6"), ben::String("-leptonica-"), ben::String("lib/libleptonica.so.6"));
    if ((lep != static_cast<int64_t>(0LL))) {
      auto fn_read = ben::ffi_dlsym(lep, ben::String("pixRead"));
      auto fn_res = ben::ffi_dlsym(lep, ben::String("pixSetResolution"));
      auto fn_wmjpg = ben::ffi_dlsym(lep, ben::String("pixWriteMemJpeg"));
      auto fn_dest = ben::ffi_dlsym(lep, ben::String("pixDestroy"));
      if ((((fn_read != static_cast<int64_t>(0LL)) && (fn_wmjpg != static_cast<int64_t>(0LL))) && (fn_dest != static_cast<int64_t>(0LL)))) {
        auto pix = ben::ffi_call1(fn_read, ben::ffi_cstr(src_ppm));
        if ((pix != static_cast<int64_t>(0LL))) {
          if (((fn_res != static_cast<int64_t>(0LL)) && (dpi > static_cast<int64_t>(0LL)))) {
            (void)(ben::ffi_call3(fn_res, pix, dpi, dpi));
          }
          auto dbox = ben::ffi_alloc(static_cast<int64_t>(8LL));
          auto sbox = ben::ffi_alloc(static_cast<int64_t>(8LL));
          ben::ffi_write_i64(dbox, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
          ben::ffi_write_i64(sbox, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
          auto rc = (ben::ffi_call5(fn_wmjpg, dbox, sbox, pix, q, static_cast<int64_t>(0LL)) & static_cast<int64_t>(4294967295LL));
          if ((rc == static_cast<int64_t>(0LL))) {
            data_ptr = ben::ffi_read_ptr(dbox, static_cast<int64_t>(0LL));
            auto sz = ben::ffi_read_i64(sbox, static_cast<int64_t>(0LL));
            ben::ffi_write_i64(out_len_ptr, static_cast<int64_t>(0LL), sz);
          }
          ben::ffi_free(dbox);
          ben::ffi_free(sbox);
          auto pbox = ben::ffi_alloc(static_cast<int64_t>(8LL));
          ben::ffi_write_i64(pbox, static_cast<int64_t>(0LL), pix);
          (void)(ben::ffi_call1(fn_dest, pbox));
          ben::ffi_free(pbox);
        }
      }
    }
  }
  BEN_TRACE_LINE(300);
  return data_ptr;
}

int64_t export___pdf_write_str(int64_t fd, int64_t fn_write, int64_t off_in, const ben::String& s) {
  BEN_TRACE_FN("export___pdf_write_str", "src/export.ben", 302);
  BEN_TRACE_LINE(303);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(304);
  if ((n <= static_cast<int64_t>(0LL))) {
    return off_in;
  }
  BEN_TRACE_LINE(306);
  {
    (void)(export___write_fd(fd, fn_write, ben::ffi_cstr(s), n));
  }
  BEN_TRACE_LINE(308);
  return (off_in + n);
}

ben::String export___pad10(int64_t n) {
  BEN_TRACE_FN("export___pad10", "src/export.ben", 310);
  BEN_TRACE_LINE(311);
  auto s = ben::to_str(n);
  BEN_TRACE_LINE(312);
  while ((__ben_field_or_len(s) < static_cast<int64_t>(10LL))) {
    s = (ben::String("0") + ben::to_str(s));
  }
  BEN_TRACE_LINE(314);
  return s;
}

ben::String export___fmt_pt(int64_t num, int64_t den) {
  BEN_TRACE_FN("export___fmt_pt", "src/export.ben", 316);
  BEN_TRACE_LINE(317);
  auto tenths = ((num * static_cast<int64_t>(10LL)) / den);
  BEN_TRACE_LINE(318);
  auto w = (tenths / static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(319);
  auto f = (tenths % static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(320);
  return (ben::to_str(w) + ben::String(".") + ben::to_str(f));
}

ben::String export___pdf_escape(const ben::String& s) {
  BEN_TRACE_FN("export___pdf_escape", "src/export.ben", 322);
  BEN_TRACE_LINE(323);
  auto r = string__replace(s, ben::make_arr_or_tup(ben::String("\\"), ben::String("\\\\")));
  BEN_TRACE_LINE(324);
  r = string__replace(r, ben::make_arr_or_tup(ben::String("("), ben::String("\\(")));
  BEN_TRACE_LINE(325);
  r = string__replace(r, ben::make_arr_or_tup(ben::String(")"), ben::String("\\)")));
  BEN_TRACE_LINE(326);
  return r;
}

bool export__build_image_pdf(const ben::Array<PageInfo>& pages, const ben::String& dest, const ben::String& title, int64_t quality) {
  BEN_TRACE_FN("export__build_image_pdf", "src/export.ben", 329);
  BEN_TRACE_LINE(330);
  if (pages.empty()) {
    return false;
  }
  BEN_TRACE_LINE(332);
  auto ok = false;
  BEN_TRACE_LINE(333);
  {
    auto libc = ben::ffi_dlopen(ben::String(""));
    auto fn_open = ben::ffi_dlsym(libc, ben::String("open"));
    auto fn_write = ben::ffi_dlsym(libc, ben::String("write"));
    auto fn_close = ben::ffi_dlsym(libc, ben::String("close"));
    auto fn_free_c = ben::ffi_dlsym(libc, ben::String("free"));
    auto fd_raw = ben::ffi_call3(fn_open, ben::ffi_cstr(dest), static_cast<int64_t>(577LL), static_cast<int64_t>(420LL));
    auto fd_u = (fd_raw & static_cast<int64_t>(4294967295LL));
    auto fd = fd_u;
    if ((fd_u >= static_cast<int64_t>(2147483648LL))) {
      fd = (fd_u - static_cast<int64_t>(4294967296LL));
    }
    if ((fd < static_cast<int64_t>(0LL))) {
      return false;
    }
    ben::Array<int64_t> offsets;
    auto pos = export___pdf_write_str(fd, fn_write, static_cast<int64_t>(0LL), ben::String("%PDF-1.4\n"));
    offsets.push_back(pos);
    pos = export___pdf_write_str(fd, fn_write, pos, ben::String("1 0 obj\n<< /Type /Catalog /Pages 2 0 R >>\nendobj\n"));
    ben::Array<ben::String> kids;
    auto ki = static_cast<int64_t>(0LL);
    while ((ki < __ben_field_or_len(pages))) {
      kids.push_back((ben::to_str((static_cast<int64_t>(4LL) + (ki * static_cast<int64_t>(3LL)))) + ben::String(" 0 R")));
      ki += static_cast<int64_t>(1LL);
    }
    offsets.push_back(pos);
    pos = export___pdf_write_str(fd, fn_write, pos, (ben::String("2 0 obj\n<< /Type /Pages /Count ") + ben::to_str(__ben_field_or_len(pages)) + ben::String(" /Kids [") + ben::to_str(ben::str_join(kids, ben::String(" "))) + ben::String("] >>\nendobj\n")));
    offsets.push_back(pos);
    pos = export___pdf_write_str(fd, fn_write, pos, (ben::String("3 0 obj\n<< /Title (") + ben::to_str(export___pdf_escape(title)) + ben::String(") /Creator (sheaf) /Producer (sheaf) >>\nendobj\n")));
    auto sz_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
    auto i = static_cast<int64_t>(0LL);
    while ((i < __ben_field_or_len(pages))) {
      auto p = pages[i];
      auto pw = p.width;
      auto ph = p.height;
      auto dpi = p.dpi;
      if ((dpi <= static_cast<int64_t>(0LL))) {
        dpi = static_cast<int64_t>(300LL);
      }
      auto img = imgproc__ppm_load(p.path, dpi);
      if (((img.width > static_cast<int64_t>(0LL)) && (img.height > static_cast<int64_t>(0LL)))) {
        pw = img.width;
        ph = img.height;
      }
      if ((pw <= static_cast<int64_t>(0LL))) {
        pw = static_cast<int64_t>(800LL);
      }
      if ((ph <= static_cast<int64_t>(0LL))) {
        ph = static_cast<int64_t>(1100LL);
      }
      auto wpt = export___fmt_pt((pw * static_cast<int64_t>(72LL)), dpi);
      auto hpt = export___fmt_pt((ph * static_cast<int64_t>(72LL)), dpi);
      auto obj_page = (static_cast<int64_t>(4LL) + (i * static_cast<int64_t>(3LL)));
      auto obj_cont = (static_cast<int64_t>(5LL) + (i * static_cast<int64_t>(3LL)));
      auto obj_xobj = (static_cast<int64_t>(6LL) + (i * static_cast<int64_t>(3LL)));
      offsets.push_back(pos);
      pos = export___pdf_write_str(fd, fn_write, pos, (ben::to_str(obj_page) + ben::String(" 0 obj\n<< /Type /Page /Parent 2 0 R /MediaBox [0 0 ") + ben::to_str(wpt) + ben::String(" ") + ben::to_str(hpt) + ben::String("] /Resources << /XObject << /Im0 ") + ben::to_str(obj_xobj) + ben::String(" 0 R >> >> /Contents ") + ben::to_str(obj_cont) + ben::String(" 0 R >>\nendobj\n")));
      auto cstream = (ben::String("q ") + ben::to_str(wpt) + ben::String(" 0 0 ") + ben::to_str(hpt) + ben::String(" 0 0 cm /Im0 Do Q"));
      offsets.push_back(pos);
      pos = export___pdf_write_str(fd, fn_write, pos, (ben::to_str(obj_cont) + ben::String(" 0 obj\n<< /Length ") + ben::to_str(__ben_field_or_len(cstream)) + ben::String(" >>\nstream\n") + ben::to_str(cstream) + ben::String("\nendstream\nendobj\n")));
      auto wrote_xobj = false;
      if ((((img.width > static_cast<int64_t>(0LL)) && (img.height > static_cast<int64_t>(0LL))) && imgproc__is_bilevel(img))) {
        auto row_b = ((pw + static_cast<int64_t>(7LL)) / static_cast<int64_t>(8LL));
        auto bits_len = (row_b * ph);
        auto bits = ben::ffi_alloc(bits_len);
        if ((bits != static_cast<int64_t>(0LL))) {
          ben::ffi_memset(bits, static_cast<int64_t>(0LL), bits_len);
          auto py = static_cast<int64_t>(0LL);
          while ((py < ph)) {
            auto px = static_cast<int64_t>(0LL);
            while ((px < pw)) {
              if ((imgproc__rgb_get_luma(img, px, py) > static_cast<int64_t>(127LL))) {
                auto off_b = ((py * row_b) + (px / static_cast<int64_t>(8LL)));
                auto cur_b = ben::ffi_read_u8(bits, off_b);
                ben::ffi_write_u8(bits, off_b, (cur_b | (static_cast<int64_t>(128LL) >> (px % static_cast<int64_t>(8LL)))));
              }
              px += static_cast<int64_t>(1LL);
            }
            py += static_cast<int64_t>(1LL);
          }
          auto zbuf = export___zlib_compress(bits, bits_len, sz_box);
          auto zlen = ben::ffi_read_i64(sz_box, static_cast<int64_t>(0LL));
          ben::ffi_free(bits);
          if (((zbuf != static_cast<int64_t>(0LL)) && (zlen > static_cast<int64_t>(0LL)))) {
            offsets.push_back(pos);
            pos = export___pdf_write_str(fd, fn_write, pos, (ben::to_str(obj_xobj) + ben::String(" 0 obj\n<< /Type /XObject /Subtype /Image /Width ") + ben::to_str(pw) + ben::String(" /Height ") + ben::to_str(ph) + ben::String(" /ColorSpace /DeviceGray /BitsPerComponent 1 /Filter /FlateDecode /Length ") + ben::to_str(zlen) + ben::String(" >>\nstream\n")));
            (void)(export___write_fd(fd, fn_write, zbuf, zlen));
            pos += zlen;
            pos = export___pdf_write_str(fd, fn_write, pos, ben::String("\nendstream\nendobj\n"));
            ben::ffi_free(zbuf);
            wrote_xobj = true;
          }
        }
      }
      if ((!wrote_xobj)) {
        ben::ffi_write_i64(sz_box, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
        auto jptr = export___encode_jpeg_mem(p.path, quality, dpi, sz_box);
        auto jlen = ben::ffi_read_i64(sz_box, static_cast<int64_t>(0LL));
        if (((jptr != static_cast<int64_t>(0LL)) && (jlen > static_cast<int64_t>(0LL)))) {
          offsets.push_back(pos);
          pos = export___pdf_write_str(fd, fn_write, pos, (ben::to_str(obj_xobj) + ben::String(" 0 obj\n<< /Type /XObject /Subtype /Image /Width ") + ben::to_str(pw) + ben::String(" /Height ") + ben::to_str(ph) + ben::String(" /ColorSpace /DeviceRGB /BitsPerComponent 8 /Filter /DCTDecode /Length ") + ben::to_str(jlen) + ben::String(" >>\nstream\n")));
          (void)(export___write_fd(fd, fn_write, jptr, jlen));
          pos += jlen;
          pos = export___pdf_write_str(fd, fn_write, pos, ben::String("\nendstream\nendobj\n"));
          if ((fn_free_c != static_cast<int64_t>(0LL))) {
            (void)(ben::ffi_call1(fn_free_c, jptr));
          }
          wrote_xobj = true;
        }
      }
      if ((((!wrote_xobj) && (img.width > static_cast<int64_t>(0LL))) && (img.height > static_cast<int64_t>(0LL)))) {
        auto raw_len = ((pw * ph) * static_cast<int64_t>(3LL));
        auto rbuf = ben::ffi_alloc(raw_len);
        if ((rbuf != static_cast<int64_t>(0LL))) {
          auto ri = static_cast<int64_t>(0LL);
          while (((ri < raw_len) && (ri < __ben_field_or_len(img.data)))) {
            ben::ffi_write_u8(rbuf, ri, img.data[ri]);
            ri += static_cast<int64_t>(1LL);
          }
          auto zbuf = export___zlib_compress(rbuf, raw_len, sz_box);
          auto zlen = ben::ffi_read_i64(sz_box, static_cast<int64_t>(0LL));
          ben::ffi_free(rbuf);
          if (((zbuf != static_cast<int64_t>(0LL)) && (zlen > static_cast<int64_t>(0LL)))) {
            offsets.push_back(pos);
            pos = export___pdf_write_str(fd, fn_write, pos, (ben::to_str(obj_xobj) + ben::String(" 0 obj\n<< /Type /XObject /Subtype /Image /Width ") + ben::to_str(pw) + ben::String(" /Height ") + ben::to_str(ph) + ben::String(" /ColorSpace /DeviceRGB /BitsPerComponent 8 /Filter /FlateDecode /Length ") + ben::to_str(zlen) + ben::String(" >>\nstream\n")));
            (void)(export___write_fd(fd, fn_write, zbuf, zlen));
            pos += zlen;
            pos = export___pdf_write_str(fd, fn_write, pos, ben::String("\nendstream\nendobj\n"));
            ben::ffi_free(zbuf);
            wrote_xobj = true;
          }
        }
      }
      if ((!wrote_xobj)) {
        offsets.push_back(pos);
        pos = export___pdf_write_str(fd, fn_write, pos, (ben::to_str(obj_xobj) + ben::String(" 0 obj\n<< /Type /XObject /Subtype /Image /Width 1 /Height 1 /ColorSpace /DeviceGray /BitsPerComponent 8 /Length 1 >>\nstream\nxff\nendstream\nendobj\n")));
      }
      i += static_cast<int64_t>(1LL);
    }
    ben::ffi_free(sz_box);
    auto xref_pos = pos;
    auto total_objs = (__ben_field_or_len(offsets) + static_cast<int64_t>(1LL));
    pos = export___pdf_write_str(fd, fn_write, pos, (ben::String("xref\n0 ") + ben::to_str(total_objs) + ben::String("\n0000000000 65535 f \n")));
    { auto __ben_iter = offsets;
    for (const auto& off : __ben_iter) {
      pos = export___pdf_write_str(fd, fn_write, pos, (ben::to_str(export___pad10(off)) + ben::String(" 00000 n \n")));
    } }
    (void)(export___pdf_write_str(fd, fn_write, pos, (ben::String("trailer\n<< /Size ") + ben::to_str(total_objs) + ben::String(" /Root 1 0 R /Info 3 0 R >>\nstartxref\n") + ben::to_str(xref_pos) + ben::String("\n%%EOF\n"))));
    (void)(ben::ffi_call1(fn_close, fd));
    ok = true;
  }
  BEN_TRACE_LINE(476);
  return ok;
}

bool export__build_ocr_pdf(const ben::Array<PageInfo>& pages, const ben::String& dest, const ben::String& title, const ben::String& lang) {
  BEN_TRACE_FN("export__build_ocr_pdf", "src/export.ben", 479);
  BEN_TRACE_LINE(480);
  auto tdir = export__tessdata_dir();
  BEN_TRACE_LINE(481);
  if ((tdir.empty() || pages.empty())) {
    return false;
  }
  BEN_TRACE_LINE(483);
  auto ok = false;
  BEN_TRACE_LINE(484);
  {
    auto tess = export___dlopen_smart(ben::String("libtesseract.so.5"), ben::String("-tesseract-"), ben::String("lib/libtesseract.so.5"));
    auto lep = export___dlopen_smart(ben::String("libleptonica.so.6"), ben::String("-leptonica-"), ben::String("lib/libleptonica.so.6"));
    if (((tess == static_cast<int64_t>(0LL)) || (lep == static_cast<int64_t>(0LL)))) {
      return false;
    }
    auto fn_create = ben::ffi_dlsym(tess, ben::String("TessBaseAPICreate"));
    auto fn_del = ben::ffi_dlsym(tess, ben::String("TessBaseAPIDelete"));
    auto fn_end = ben::ffi_dlsym(tess, ben::String("TessBaseAPIEnd"));
    auto fn_init3 = ben::ffi_dlsym(tess, ben::String("TessBaseAPIInit3"));
    auto fn_rcreate = ben::ffi_dlsym(tess, ben::String("TessPDFRendererCreate"));
    auto fn_rdel = ben::ffi_dlsym(tess, ben::String("TessDeleteResultRenderer"));
    auto fn_rbegin = ben::ffi_dlsym(tess, ben::String("TessResultRendererBeginDocument"));
    auto fn_rend = ben::ffi_dlsym(tess, ben::String("TessResultRendererEndDocument"));
    auto fn_proc = ben::ffi_dlsym(tess, ben::String("TessBaseAPIProcessPage"));
    auto fn_pixread = ben::ffi_dlsym(lep, ben::String("pixRead"));
    auto fn_pixres = ben::ffi_dlsym(lep, ben::String("pixSetResolution"));
    auto fn_pixdest = ben::ffi_dlsym(lep, ben::String("pixDestroy"));
    if (((((((((fn_create == static_cast<int64_t>(0LL)) || (fn_init3 == static_cast<int64_t>(0LL))) || (fn_rcreate == static_cast<int64_t>(0LL))) || (fn_rbegin == static_cast<int64_t>(0LL))) || (fn_rend == static_cast<int64_t>(0LL))) || (fn_proc == static_cast<int64_t>(0LL))) || (fn_pixread == static_cast<int64_t>(0LL))) || (fn_pixdest == static_cast<int64_t>(0LL)))) {
      return false;
    }
    auto outbase = ben::ben_slice(dest, static_cast<int64_t>(0LL), (__ben_field_or_len(dest) - static_cast<int64_t>(4LL)));
    auto api = ben::ffi_call0(fn_create);
    if ((api != static_cast<int64_t>(0LL))) {
      auto use_lang = lang;
      auto rc_init = (ben::ffi_call3(fn_init3, api, ben::ffi_cstr(tdir), ben::ffi_cstr(use_lang)) & static_cast<int64_t>(4294967295LL));
      if ((rc_init == static_cast<int64_t>(0LL))) {
        auto renderer = ben::ffi_call3(fn_rcreate, ben::ffi_cstr(outbase), ben::ffi_cstr(tdir), static_cast<int64_t>(0LL));
        if ((renderer != static_cast<int64_t>(0LL))) {
          (void)(ben::ffi_call2(fn_rbegin, renderer, ben::ffi_cstr(title)));
          auto all_ok = true;
          auto i = static_cast<int64_t>(0LL);
          while ((i < __ben_field_or_len(pages))) {
            auto p = pages[i];
            auto pix = ben::ffi_call1(fn_pixread, ben::ffi_cstr(p.path));
            if ((pix == static_cast<int64_t>(0LL))) {
              all_ok = false;
              break;
            }
            if (((fn_pixres != static_cast<int64_t>(0LL)) && (p.dpi > static_cast<int64_t>(0LL)))) {
              (void)(ben::ffi_call3(fn_pixres, pix, p.dpi, p.dpi));
            }
            auto rc_p = (ben::ffi_call7(fn_proc, api, pix, i, ben::ffi_cstr(p.path), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), renderer) & static_cast<int64_t>(4294967295LL));
            auto pbox = ben::ffi_alloc(static_cast<int64_t>(8LL));
            ben::ffi_write_i64(pbox, static_cast<int64_t>(0LL), pix);
            (void)(ben::ffi_call1(fn_pixdest, pbox));
            ben::ffi_free(pbox);
            if ((rc_p == static_cast<int64_t>(0LL))) {
              all_ok = false;
              break;
            }
            i += static_cast<int64_t>(1LL);
          }
          (void)(ben::ffi_call1(fn_rend, renderer));
          if ((fn_rdel != static_cast<int64_t>(0LL))) {
            (void)(ben::ffi_call1(fn_rdel, renderer));
          }
          ok = (all_ok && fs__path_exists(dest));
        }
      }
      if ((fn_end != static_cast<int64_t>(0LL))) {
        (void)(ben::ffi_call1(fn_end, api));
      }
      if ((fn_del != static_cast<int64_t>(0LL))) {
        (void)(ben::ffi_call1(fn_del, api));
      }
    }
  }
  BEN_TRACE_LINE(540);
  return ok;
}

ben::String export__export_save(const ben::Array<PageInfo>& pages, const ben::String& dir, const ben::String& name, const ExportOptions& opts) {
  BEN_TRACE_FN("export__export_save", "src/export.ben", 542);
  BEN_TRACE_LINE(543);
  if (pages.empty()) {
    return ben::String("");
  }
  BEN_TRACE_LINE(545);
  (void)(fs__mkdir_p(dir));
  BEN_TRACE_LINE(546);
  auto clean = export__sanitize_name(name);
  BEN_TRACE_LINE(547);
  if ((opts.format == ben::String("pdf"))) {
    auto dest = export__unique_path(dir, clean, ben::String("pdf"));
    if (opts.ocr) {
      auto lang = opts.ocr_language;
      if (lang.empty()) {
        lang = ben::String("eng");
      }
      if (export__build_ocr_pdf(pages, dest, clean, lang)) {
        return dest;
      }
    }
    if (export__build_image_pdf(pages, dest, clean, opts.jpeg_quality)) {
      return dest;
    }
    return ben::String("");
  } else {
    if ((opts.format == ben::String("png"))) {
      auto first_out = ben::String("");
      auto i = static_cast<int64_t>(0LL);
      while ((i < __ben_field_or_len(pages))) {
        auto pname = clean;
        if ((__ben_field_or_len(pages) > static_cast<int64_t>(1LL))) {
          pname = (ben::to_str(clean) + ben::String(" ") + ben::to_str((i + static_cast<int64_t>(1LL))));
        }
        auto dest = export__unique_path(dir, pname, ben::String("png"));
        auto p = pages[i];
        auto img = imgproc__ppm_load(p.path, p.dpi);
        if (export__write_png(img, dest)) {
          if (first_out.empty()) {
            first_out = dest;
          }
        }
        i += static_cast<int64_t>(1LL);
      }
      return first_out;
    } else {
      if ((opts.format == ben::String("jpeg"))) {
        auto first_out = ben::String("");
        auto i = static_cast<int64_t>(0LL);
        while ((i < __ben_field_or_len(pages))) {
          auto pname = clean;
          if ((__ben_field_or_len(pages) > static_cast<int64_t>(1LL))) {
            pname = (ben::to_str(clean) + ben::String(" ") + ben::to_str((i + static_cast<int64_t>(1LL))));
          }
          auto dest = export__unique_path(dir, pname, ben::String("jpg"));
          auto p = pages[i];
          if (export__write_jpeg_from_ppm(p.path, dest, opts.jpeg_quality, p.dpi)) {
            if (first_out.empty()) {
              first_out = dest;
            }
          }
          i += static_cast<int64_t>(1LL);
        }
        return first_out;
      }
    }
  }
  BEN_TRACE_LINE(587);
  return ben::String("");
}

