#include "novaui/nodes/Button.hpp"

#include "novaui/BorderManager.hpp"
#include "novaui/PaddingManager.hpp"

#include <stdexcept>
#include <utility>

namespace NovaUI {

ButtonNode::ButtonNode(std::string text)
    : m_text(std::move(text)), m_manager(m_text, "Roboto", 24) {}

void ButtonNode::Render(INodeRenderPort &renderer) {
  m_manager.SetForegroundColor(m_foregroundColor);
  m_manager.SetBackgroundColor(m_backgroundColor);

  // 1. Content.
  RasterizedCanvas canvas = m_manager.Rasterize();

  // 2. Padding.
  PaddingManager paddingManager(std::move(canvas), GetPadding(),
                                m_backgroundColor);

  canvas = paddingManager.Rasterize();

  // 3. Border.
  BorderManager borderManager(canvas, m_borderStyle);

  canvas = borderManager.Rasterize();

  // 4. Render.
  renderer.DrawText(m_x, m_y, canvas);
}

LayoutMetrics ButtonNode::Layout() {
  const LayoutMetrics content = m_manager.Measure();

  return ApplyBoxModel(content, m_borderStyle.width);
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
  if (border.width < 0)
    throw std::invalid_argument("Border width cannot be negative.");

  m_borderStyle = border;
  return *this;
}

ButtonNode &ButtonNode::SetOnClick(std::function<void()> callback) {
  m_onClick = std::move(callback);
  return *this;
}

bool ButtonNode::HandleMouseClick(int x, int y) {
  const LayoutMetrics metrics = Layout();

  const int left = m_x;
  const int top = m_y - metrics.ascent;

  const bool inside = x >= left && x < left + metrics.width && y >= top &&
                      y < top + metrics.height;

  if (!inside)
    return false;

  if (m_onClick)
    m_onClick();

  return true;
}

} // namespace NovaUI
