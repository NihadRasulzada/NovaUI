#pragma once

#include "novaui/FontManagerData.hpp"
#include "novaui/NodeData.hpp"
#include <freetype/fttypes.h>
#include <ft2build.h>
#include <string>
#include FT_FREETYPE_H
#include FT_SYNTHESIS_H

namespace NovaUI {

class FontManager {
public:
  explicit FontManager(std::string text, std::string font,
                       unsigned int font_size);
  ~FontManager();

  RasterizedCanvas Rasterize();
  LayoutMetrics Measure();

  void SetForegroundColor(Color color);
  void SetBackgroundColor(Color color);

private:
  FT_Library m_library{};
  FT_Face m_face{};
  TextOptions m_options;
  std::string m_text;
};
} // namespace NovaUI
