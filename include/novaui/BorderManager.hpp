#pragma once

#include "FontManagerData.hpp"
#include "style/BorderStyle.hpp"
namespace NovaUI {
class BorderManager {
public:
  explicit BorderManager(RasterizedCanvas canvas, BorderStyle style);

  RasterizedCanvas Rasterize();

private:
  RasterizedCanvas m_canvas;
  BorderStyle m_style;
};
} // namespace NovaUI
