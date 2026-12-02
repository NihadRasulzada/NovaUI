#include "novaui/nodes/Text.hpp"
#include "novaui/BorderManager.hpp"
#include <iostream>

namespace NovaUI {

TextNode::TextNode(std::string text)
    : m_text(std::move(text)), m_manager(m_text, font, font_size) {}

void TextNode::Render(INodeRenderPort &renderer) {
  m_manager.SetForegroundColor(m_foregroundColor);
  m_manager.SetBackgroundColor(m_backgroundColor);
  RasterizedCanvas canvas = m_manager.Rasterize();
  BorderManager borderManager(canvas, m_borderStyle);
  canvas = borderManager.Rasterize();
  renderer.DrawText(m_x, m_y, canvas);
}

LayoutMetrics TextNode::Layout() {
  LayoutMetrics metrics = m_manager.Measure();

  const int borderWidth = m_borderStyle.width;

  if (borderWidth <= 0) {
    return metrics;
  }

  metrics.width += borderWidth * 2;
  metrics.height += borderWidth * 2;

  metrics.ascent += borderWidth;
  metrics.descent += borderWidth;

  return metrics;
}

} // namespace NovaUI
