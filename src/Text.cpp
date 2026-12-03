#include "novaui/nodes/Text.hpp"

#include "novaui/BorderManager.hpp"
#include "novaui/PaddingManager.hpp"

namespace NovaUI {

TextNode::TextNode(std::string text)
    : m_text(std::move(text)), m_manager(m_text, font, font_size) {}

void TextNode::Render(INodeRenderPort &renderer) {
  m_manager.SetForegroundColor(m_foregroundColor);
  m_manager.SetBackgroundColor(m_backgroundColor);

  // 1. Text content rasterization.
  RasterizedCanvas canvas = m_manager.Rasterize();

  // 2. Padding tətbiqi.
  PaddingManager paddingManager(std::move(canvas), GetPadding(),
                                m_backgroundColor);

  canvas = paddingManager.Rasterize();

  // 3. Border tətbiqi.
  BorderManager borderManager(canvas, m_borderStyle);

  canvas = borderManager.Rasterize();

  // 4. Final canvas render.
  renderer.DrawText(m_x, m_y, canvas);
}

LayoutMetrics TextNode::Layout() {
  const LayoutMetrics content = m_manager.Measure();

  return ApplyBoxModel(content, m_borderStyle.width);
}

} // namespace NovaUI
