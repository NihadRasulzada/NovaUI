#include "novaui/Text.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <novaui/FontManager.hpp>
#include <string>

namespace NovaUI {

TextNode::TextNode(std::string text)
    : m_text(text), m_manager(m_text, m_font, m_font_size) {}

void TextNode::Render(INodeRenderPort &renderer) {
  RasterizedCanvas canvas = m_manager.Rasterize();
  renderer.DrawText(m_x, m_y, m_bounds.ascent, canvas);
}

Rect TextNode::Layout() {
  m_bounds = m_manager.Measure();
  return m_bounds;
}
} // namespace NovaUI
