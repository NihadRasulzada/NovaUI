#include "novaui/Text.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <cstddef>
#include <cstdint>
#include <freetype/fttypes.h>
#include <ft2build.h>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include FT_FREETYPE_H
#include FT_SYNTHESIS_H

namespace NovaUI {

TextNode::TextNode(std::string text, TextOptions options)
    : m_text(text), m_font_family(options.font_family),
      m_font_size(options.font_size) {}

void TextNode::Render(Display *display, Window window, GC gc) {
  // Constructor
  const std::string font_path = "assets/fonts/Roboto-Regular.ttf";

  FT_Library library = nullptr;
  FT_Face face = nullptr;

  if (FT_Init_FreeType(&library))
    throw std::runtime_error("Failed to initialize FreeType");

  if (FT_New_Face(library, font_path.c_str(), 0, &face)) {
    FT_Done_FreeType(library);

    throw std::runtime_error("Failed to load font: " + font_path);
  }

  // Sizing
  FT_Error error = FT_Set_Pixel_Sizes(face, 0, m_font_size);

  if (error)
    throw std::runtime_error("Failed to set font size");

  const FT_Size_Metrics &metrics = face->size->metrics;

  const int ascender = (metrics.ascender + 63) / 64;

  int lineHeight = (metrics.height + 63) / 64;

  if (lineHeight <= 0) {
    lineHeight = m_font_size;
  }

  // Decode UTF-8
  std::vector<uint32_t> result;

  for (size_t i = 0; i < m_text.size();) {
    uint8_t c = static_cast<uint8_t>(m_text[i]);

    uint32_t codepoint = 0;
    uint32_t minimum = 0;
    size_t length = 0;

    if (c <= 0x7F) {
      codepoint = c;
      length = 1;
    } else if ((c & 0xE0) == 0xC0) {
      codepoint = c & 0x1F;
      minimum = 0x80;
      length = 2;
    } else if ((c & 0xF0) == 0xE0) {
      codepoint = c & 0x0F;
      minimum = 0x800;
      length = 3;
    } else if ((c & 0xF8) == 0xF0) {
      codepoint = c & 0x07;
      minimum = 0x10000;
      length = 4;
    } else {
      result.push_back(0xFFFD);
      ++i;
      continue;
    }

    bool valid = i + length <= m_text.size();

    if (valid) {
      for (size_t j = 1; j < length; ++j) {
        uint8_t next = static_cast<uint8_t>(m_text[i + j]);

        if ((next & 0xC0) != 0x80) {
          valid = false;
          break;
        }
        codepoint = (codepoint << 6) | (next & 0x3F);
      }
    }

    if (!valid || codepoint < minimum || codepoint > 0x10FFFF ||
        (codepoint >= 0xD800 && codepoint <= 0xDFFF)) {

      result.push_back(0xFFFD);
      ++i;
      continue;
    }

    result.push_back(codepoint);
    i += length;
  }

  std::vector<uint32_t> codepoints = std::move(result);

  // Convert UTF-8 text into Unicode codepoints.
  struct GlyphBitmap {
    int x = 0;
    int y = 0;

    unsigned int width = 0;
    unsigned int height = 0;

    std::vector<uint8_t> pixels;
  };

  std::vector<GlyphBitmap> glyphs;

  FT_Pos penX = 0;

  FT_UInt previousGlyph = 0;

  int line = 0;

  // --------------------------------------------------
  // Glyph loading and layout
  // --------------------------------------------------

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

    FT_Vector kerning{};

    if (previousGlyph != 0 && glyphIndex != 0 && FT_HAS_KERNING(face))
      FT_Get_Kerning(face, previousGlyph, glyphIndex, FT_KERNING_DEFAULT,
                     &kerning);

    error =
        FT_Load_Glyph(face, glyphIndex, FT_LOAD_DEFAULT | FT_LOAD_NO_BITMAP);

    if (error)
      continue;

    FT_GlyphSlot slot = face->glyph;

    // if (options.bold) {
    //   FT_GlyphSlot_Embolden(slot);
    // }
    //
    // if (options.italic) {
    //   FT_GlyphSlot_Oblique(slot);
    // }

    error = FT_Render_Glyph(slot, FT_RENDER_MODE_NORMAL);

    if (error)
      continue;
  }

  // Destructor
  if (face)
    FT_Done_Face(face);

  if (library)
    FT_Done_FreeType(library);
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
