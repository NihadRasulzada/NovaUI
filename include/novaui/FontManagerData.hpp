#pragma once

#include <cstdint>
#include <vector>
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
  int ascent;
  int width;
  int height;
  std::vector<Color> pixels;
};
} // namespace NovaUI
