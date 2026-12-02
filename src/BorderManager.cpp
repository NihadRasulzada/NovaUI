#include "novaui/BorderManager.hpp"
#include <algorithm>
#include <stdexcept>

namespace NovaUI {
BorderManager::BorderManager(RasterizedCanvas canvas, BorderStyle style)
    : m_canvas(canvas), m_style(style) {
  if (m_style.width < 0) {
    throw std::invalid_argument("Border width cannot be negative.");
  }
}

RasterizedCanvas BorderManager::Rasterize() {
  const int borderWidth = m_style.width;

  if (borderWidth == 0) {
    return m_canvas;
  }

  RasterizedCanvas result;

  result.width = m_canvas.width + (borderWidth * 2);
  result.height = m_canvas.height + (borderWidth * 2);
  result.ascent = m_canvas.ascent + borderWidth;

  result.pixels.assign(static_cast<size_t>(result.width) * result.height,
                       m_style.color);

  for (int y = 0; y < m_canvas.height; ++y) {
    const size_t sourceOffset = static_cast<size_t>(y) * m_canvas.width;

    const size_t destinationOffset =
        static_cast<size_t>(y + borderWidth) * result.width + borderWidth;

    std::copy_n(m_canvas.pixels.begin() + sourceOffset, m_canvas.width,
                result.pixels.begin() + destinationOffset);
  }

  return result;
}
} // namespace NovaUI
