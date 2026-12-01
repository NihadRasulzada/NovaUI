#include "novaui/Text.hpp"

namespace NovaUI {

TextNode::TextNode(std::string text)
    : m_text(std::move(text)), m_manager(m_text, font, font_size) {}

void TextNode::Render(INodeRenderPort &renderer) {
  m_manager.SetForegroundColor(m_foregroundColor);
  m_manager.SetBackgroundColor(m_backgroundColor);
  RasterizedCanvas canvas = m_manager.Rasterize();
  renderer.DrawText(m_x, m_y, canvas.ascent, canvas);
}

LayoutMetrics TextNode::Layout() { return m_manager.Measure(); }

} // namespace NovaUI
