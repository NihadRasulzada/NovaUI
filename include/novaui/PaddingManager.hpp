#pragma once

#include "novaui/FontManagerData.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace NovaUI {

class PaddingManager {
public:
  PaddingManager(RasterizedCanvas canvas, int padding, Color backgroundColor)
      : m_canvas(std::move(canvas)), m_padding(padding),
        m_backgroundColor(backgroundColor) {

    if (padding < 0)
      throw std::invalid_argument("Padding cannot be negative.");
  }

  RasterizedCanvas Rasterize() const {
    if (m_padding == 0)
      return m_canvas;

    RasterizedCanvas result{};

    result.width = m_canvas.width + m_padding * 2;
    result.height = m_canvas.height + m_padding * 2;
    result.ascent = m_canvas.ascent + m_padding;

    result.pixels.assign(static_cast<std::size_t>(result.width) * result.height,
                         m_backgroundColor);

    for (int y = 0; y < m_canvas.height; ++y) {
      const std::size_t sourceOffset =
          static_cast<std::size_t>(y) * m_canvas.width;

      const std::size_t destinationOffset =
          static_cast<std::size_t>(y + m_padding) * result.width + m_padding;

      std::copy_n(m_canvas.pixels.begin() + sourceOffset, m_canvas.width,
                  result.pixels.begin() + destinationOffset);
    }

    return result;
  }

private:
  RasterizedCanvas m_canvas;
  int m_padding;
  Color m_backgroundColor;
};

} // namespace NovaUI
