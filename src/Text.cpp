#include "novaui/Text.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <cstddef>
#include <cstdint>
#include <freetype/fttypes.h>
#include <ft2build.h>
#include <iostream>
#include <string>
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

    std::cout << 0x7F << std::endl;
    std::cout << c << std::endl << m_text[i] << std::endl;
    i++;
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
