#pragma once

#include "Node.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <cstdint>
#include <freetype/fttypes.h>
#include <ft2build.h>
#include <string>
#include <vector>
#include FT_FREETYPE_H
#include FT_SYNTHESIS_H

namespace NovaUI {
struct GlyphBitmap {
  int x = 0;
  int y = 0;

  unsigned int width = 0;
  unsigned int height = 0;

  std::vector<uint8_t> pixels;
};

struct Color {
  uint8_t r = 20;
  uint8_t g = 20;
  uint8_t b = 20;
};

struct TextOptions {
  unsigned int pixelWidth = 0;
  unsigned int pixelHeight = 12;

  int maxWidth = 1600;

  Color foreground{20, 20, 20};
  Color background{255, 255, 255};
};

struct RasterizedCanvas {
  int width;
  int height;
  std::vector<Color> pixels;
};

class FontManager {
public:
  explicit FontManager(std::string text, std::string font,
                       unsigned int font_size);
  ~FontManager();

  RasterizedCanvas Rasterize();
  Rect Measure();

private:
  FT_Library m_library{};
  FT_Face m_face{};
  TextOptions m_options;
  std::string m_text;
};
} // namespace NovaUI
