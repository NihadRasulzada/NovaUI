#include "novaui/nodes/Button.hpp"
#include "novaui/BorderManager.hpp"

#include <stdexcept>
#include <utility>

namespace NovaUI {

ButtonNode::ButtonNode(std::string text)
    : m_text(std::move(text)), m_manager(m_text, "Roboto", 24) {}

void ButtonNode::Render(INodeRenderPort &renderer) {
  m_manager.SetForegroundColor(m_foregroundColor);
  m_manager.SetBackgroundColor(m_backgroundColor);

  RasterizedCanvas canvas = m_manager.Rasterize();

  BorderManager borderManager(canvas, m_borderStyle);
  canvas = borderManager.Rasterize();

  renderer.DrawText(m_x, m_y, canvas);
}

LayoutMetrics ButtonNode::Layout() {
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

ButtonNode &ButtonNode::SetForegroundColor(Color color) {
  m_foregroundColor = color;
  return *this;
}

ButtonNode &ButtonNode::SetBackgroundColor(Color color) {
  m_backgroundColor = color;
  return *this;
}

ButtonNode &ButtonNode::SetBorder(BorderStyle border) {
  if (border.width < 0) {
    throw std::invalid_argument("Border width cannot be negative.");
  }

  m_borderStyle = border;
  return *this;
}

} // namespace NovaUI
