#include "novaui/Text.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <cstddef>
#include <cstdint>
#include <freetype/ftimage.h>
#include <freetype/fttypes.h>
#include <ft2build.h>
#include <string>
#include <vector>
#include FT_FREETYPE_H
#include FT_SYNTHESIS_H

namespace NovaUI {

TextNode::TextNode(std::string text) : m_text(text) {}

void FT_Init(FT_Library &library, FT_Face &face) {
  // Font faylının diskdə yerləşdiyi yolu müəyyən edirik.
  const std::string font_path = "assets/fonts/Roboto-Regular.ttf";

  // FreeType kitabxanasını initialize edirik.
  // Bu əməliyyat uğursuz olarsa, font əməliyyatlarına davam edə bilmərik.
  if (FT_Init_FreeType(&library))
    throw std::runtime_error("Failed to initialize FreeType");

  // Font faylını yükləyərək FT_Face obyekti yaradırıq.
  // 0 — font faylındakı ilk face/index deməkdir.
  if (FT_New_Face(library, font_path.c_str(), 0, &face)) {
    // Font yüklənə bilmədiyi üçün əvvəlcə initialize edilmiş
    // FreeType resursunu azad edirik.
    FT_Done_FreeType(library);

    throw std::runtime_error("Failed to load font: " + font_path);
  }
}

std::vector<uint32_t> Utf8Decoder(std::string &text) {
  // UTF-8 mətnindəki baytları Unicode codepoint-lərə çevirəcəyik.
  // UTF-8-də bir Unicode simvolu 1, 2, 3 və ya 4 bayt ola bilər.
  std::vector<uint32_t> result;

  for (size_t i = 0; i < text.size();) {
    // Cari UTF-8 baytını unsigned 8-bit integer kimi oxuyuruq.
    // uint8_t istifadə etməyimizin səbəbi baytın bit əməliyyatlarını
    // mənfi qiymətlər olmadan həyata keçirməkdir.
    uint8_t c = static_cast<uint8_t>(text[i]);

    // Hazırda oxuduğumuz UTF-8 ardıcıllığından Unicode codepoint yaradacağıq.
    uint32_t codepoint = 0;

    // UTF-8 ardıcıllığının minimum etibarlı codepoint dəyərini saxlayır.
    // Bu, overlong encoding hallarını aşkar etmək üçün istifadə olunur.
    uint32_t minimum = 0;

    // Cari Unicode simvolunun UTF-8 formatında neçə baytdan
    // ibarət olduğunu müəyyən edəcəyik.
    size_t length = 0;

    // 0xxxxxxx — 1 baytlıq UTF-8 ardıcıllığıdır.
    // ASCII simvolları bu formata daxildir.
    if (c <= 0x7F) {
      codepoint = c;
      length = 1;

      // 110xxxxx 10xxxxxx — 2 baytlıq UTF-8 ardıcıllığıdır.
    } else if ((c & 0xE0) == 0xC0) {
      codepoint = c & 0x1F;
      minimum = 0x80;
      length = 2;

      // 1110xxxx 10xxxxxx 10xxxxxx — 3 baytlıq UTF-8 ardıcıllığıdır.
    } else if ((c & 0xF0) == 0xE0) {
      codepoint = c & 0x0F;
      minimum = 0x800;
      length = 3;

      // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx — 4 baytlıq UTF-8 ardıcıllığıdır.
    } else if ((c & 0xF8) == 0xF0) {
      codepoint = c & 0x07;
      minimum = 0x10000;
      length = 4;

      // UTF-8 başlanğıc baytının bit quruluşu heç bir formata uyğun gəlmir.
      // Əvəzləyici simvol (U+FFFD) əlavə edib bir bayt irəliləyirik.
    } else {
      result.push_back(0xFFFD);
      ++i;
      continue;
    }

    // Cari baytdan başlayaraq simvolun bütün baytlarının
    // m_text daxilində mövcud olub-olmadığını yoxlayırıq.
    bool valid = i + length <= text.size();

    if (valid) {
      // Birinci baytdan sonrakı baytları oxuyuruq.
      // UTF-8-də continuation byte həmişə 10xxxxxx formasında olur.
      for (size_t j = 1; j < length; ++j) {
        uint8_t next = static_cast<uint8_t>(text[i + j]);

        // Oxunan bayt continuation byte deyilsə,
        // UTF-8 ardıcıllığı düzgün formalaşmayıb.
        if ((next & 0xC0) != 0x80) {
          valid = false;
          break;
        }

        // Növbəti 6 bitlik məlumatı mövcud codepoint-ə əlavə edirik.
        // Əvvəlki məlumatı 6 bit sola sürüşdürərək yeni bayta yer açırıq.
        codepoint = (codepoint << 6) | (next & 0x3F);
      }
    }

    // UTF-8 ardıcıllığının əlavə etibarlılıq yoxlamaları:
    // 1. Ardıcıllıq düzgün qurulmalıdır.
    // 2. Codepoint öz formatının minimum dəyərindən kiçik olmamalıdır.
    // 3. Unicode maksimum həddini (U+10FFFF) keçməməlidir.
    // 4. UTF-16 surrogate aralığında (U+D800–U+DFFF) olmamalıdır.
    if (!valid || codepoint < minimum || codepoint > 0x10FFFF ||
        (codepoint >= 0xD800 && codepoint <= 0xDFFF)) {

      // Etibarsız UTF-8 ardıcıllığını Unicode replacement character
      // ilə əvəz edirik.
      result.push_back(0xFFFD);

      // Etibarsız ardıcıllıqla qarşılaşdığımız üçün bir bayt irəliləyirik.
      ++i;
      continue;
    }

    // Düzgün decode edilmiş Unicode codepoint-i nəticə vector-una əlavə edirik.
    result.push_back(codepoint);

    // Cari Unicode simvolunun bütün baytlarını keçirik.
    i += length;
  }

  return result;
}

void FT_Destruct(FT_Library &library, FT_Face &face) {
  if (face)
    FT_Done_Face(face);

  if (library)
    FT_Done_FreeType(library);
}

int ToPixels(FT_Pos value) { return static_cast<int>(value / 64); }

uint8_t GetBitmapPixel(const FT_Bitmap &bitmap, unsigned int x,
                       unsigned int y) {

  const unsigned char *row;

  if (bitmap.pitch >= 0) {
    row = bitmap.buffer + y * bitmap.pitch;
  } else {
    row = bitmap.buffer + (bitmap.rows - 1 - y) * (-bitmap.pitch);
  }

  if (bitmap.pixel_mode == FT_PIXEL_MODE_GRAY) {

    unsigned int maxGray = bitmap.num_grays > 1 ? bitmap.num_grays - 1 : 1;

    unsigned int value = row[x] * 255 / maxGray;

    return static_cast<uint8_t>(std::min(value, 255u));
  }

  if (bitmap.pixel_mode == FT_PIXEL_MODE_MONO) {

    return (row[x >> 3] & (0x80 >> (x & 7))) ? 255 : 0;
  }

  return 0;
}

uint8_t Blend(uint8_t background, uint8_t foreground, uint8_t alpha) {

  return static_cast<uint8_t>(
      (foreground * alpha + background * (255 - alpha) + 127) / 255);
}

unsigned long PackChannel(uint8_t value, unsigned long mask) {

  if (mask == 0) {
    return 0;
  }

  unsigned int shift = std::countr_zero(mask);

  unsigned long maxValue = mask >> shift;

  return (((static_cast<unsigned long>(value) * maxValue + 127) / 255)
          << shift) &
         mask;
}

unsigned long ToX11Pixel(Visual *visual, const Color &color) {

  return PackChannel(color.r, visual->red_mask) |
         PackChannel(color.g, visual->green_mask) |
         PackChannel(color.b, visual->blue_mask);
}

void TextNode::Render(Display *display, Window window, GC gc) {
  TextOptions options;
  FT_Library library = nullptr;

  FT_Face face = nullptr;

  FT_Init(library, face);

  FT_Error error =
      FT_Set_Pixel_Sizes(face, options.pixelWidth, options.pixelHeight);

  if (error)
    throw std::runtime_error("Failed to set font size");

  const FT_Size_Metrics &metrics = face->size->metrics;

  const int ascender = (metrics.ascender + 63) / 64;

  int lineHeight = (metrics.height + 63) / 64;

  if (lineHeight <= 0) {
    lineHeight = options.pixelHeight;
  }

  std::vector<uint32_t> codepoints = Utf8Decoder(m_text);

  std::vector<GlyphBitmap> glyphs;

  // Qelemin yeri.
  FT_Pos penX = 0;

  // Evvelki GlyphId
  FT_UInt previousGlyph = 0;

  // Setir
  int line = 0;

  for (uint32_t codepoint : codepoints) {

    if (codepoint == '\n') {
      ++line;

      penX = 0;

      previousGlyph = 0;

      continue;
    }

    if (codepoint == '\r') {
      continue;
    }

    FT_UInt glyphIndex = FT_Get_Char_Index(face, codepoint);

    // Iki hemrif arasindaki mesafe.
    FT_Vector kerning{};

    if (previousGlyph != 0 && glyphIndex != 0 && FT_HAS_KERNING(face))
      FT_Get_Kerning(face, previousGlyph, glyphIndex, FT_KERNING_DEFAULT,
                     &kerning);

    error =
        FT_Load_Glyph(face, glyphIndex, FT_LOAD_DEFAULT | FT_LOAD_NO_BITMAP);

    if (error)
      continue;

    FT_GlyphSlot slot = face->glyph;

    if (options.bold) {
      FT_GlyphSlot_Embolden(slot);
    }
    if (options.italic) {
      FT_GlyphSlot_Oblique(slot);
    }

    error = FT_Render_Glyph(slot, FT_RENDER_MODE_NORMAL);

    if (error)
      continue;

    FT_Pos candidatePen = penX + kerning.x;
    FT_Pos maxWidth26 = static_cast<FT_Pos>(options.maxWidth) * 64;

    if (penX > 0 && candidatePen + slot->advance.x > maxWidth26) {
      ++line;
      penX = 0;
      previousGlyph = 0;
      kerning.x = 0;
      candidatePen = 0;
    }

    const FT_Bitmap &bitmap = slot->bitmap;

    int baseline = ascender + (line * lineHeight);

    int glyphX = ToPixels(candidatePen) + slot->bitmap_left;

    int glyphY = baseline - slot->bitmap_top;

    // Copy glyph bitmap.
    // FT_GlyphSlot will be overwritten by the next glyph.

    if (bitmap.buffer && bitmap.width > 0 && bitmap.rows > 0) {

      GlyphBitmap result;

      result.x = glyphX;
      result.y = glyphY;

      result.width = bitmap.width;
      result.height = bitmap.rows;

      result.pixels.resize(static_cast<size_t>(bitmap.width) * bitmap.rows);

      for (unsigned int row = 0; row < bitmap.rows; ++row) {

        for (unsigned int col = 0; col < bitmap.width; ++col) {

          result.pixels[row * bitmap.width + col] =
              GetBitmapPixel(bitmap, col, row);
        }
      }

      glyphs.push_back(std::move(result));
    }

    penX = candidatePen + slot->advance.x;

    previousGlyph = glyphIndex;
  }

  int canvasWidth = options.maxWidth;

  int canvasHeight = (line + 1) * lineHeight;

  std::vector<Color> canvas(static_cast<size_t>(canvasWidth) * canvasHeight,
                            options.background);

  for (const auto &glyph : glyphs) {

    for (unsigned int gy = 0; gy < glyph.height; ++gy) {

      for (unsigned int gx = 0; gx < glyph.width; ++gx) {

        int dx = glyph.x + gx;
        int dy = glyph.y + gy;

        if (dx < 0 || dy < 0 || dx >= canvasWidth || dy >= canvasHeight) {
          continue;
        }

        uint8_t alpha = glyph.pixels[gy * glyph.width + gx];

        if (alpha == 0) {
          continue;
        }

        Color &destination = canvas[static_cast<size_t>(dy) * canvasWidth + dx];

        destination.r = Blend(destination.r, options.foreground.r, alpha);

        destination.g = Blend(destination.g, options.foreground.g, alpha);

        destination.b = Blend(destination.b, options.foreground.b, alpha);
      }
    }
  }
  Visual *visual = DefaultVisual(display, DefaultScreen(display));

  if (visual->c_class != TrueColor) {
    throw std::runtime_error("This demo requires an X11 TrueColor visual");
  }

  int depth = DefaultDepth(display, DefaultScreen(display));

  XImage *image = XCreateImage(display, visual, depth, ZPixmap, 0, nullptr,
                               canvasWidth, canvasHeight, 32, 0);

  if (!image) {
    throw std::runtime_error("Failed to create XImage");
  }

  image->data = static_cast<char *>(
      std::calloc(static_cast<size_t>(image->bytes_per_line), image->height));

  if (!image->data) {
    XDestroyImage(image);

    throw std::runtime_error("Failed to allocate XImage memory");
  }

  for (int py = 0; py < canvasHeight; ++py) {

    for (int px = 0; px < canvasWidth; ++px) {

      unsigned long pixel = ToX11Pixel(
          visual, canvas[static_cast<size_t>(py) * canvasWidth + px]);

      XPutPixel(image, px, py, pixel);
    }
  }

  XPutImage(display, window, gc, image, 0, 0, m_x, m_y, canvasWidth,
            canvasHeight);

  XDestroyImage(image);

  XFlush(display);
}

Rect TextNode::Layout(Display *display, GC gc) {
  XFontStruct *font = XQueryFont(display, XGContextFromGC(gc));

  if (!font)
    throw std::runtime_error("Failed to query font.");

  int textWidth =
      XTextWidth(font, m_text.c_str(), static_cast<int>(m_text.size()));

  Rect rect{textWidth, font->ascent, font->descent};

  XFreeFontInfo(nullptr, font, 1);

  return rect;
}
} // namespace NovaUI
