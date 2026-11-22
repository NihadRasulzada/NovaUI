#include "novaui/Row.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <memory>
#include <vector>

namespace NovaUI {
RowNode::RowNode(std::vector<std::shared_ptr<Node>> children)
    : m_children(children) {}

void RowNode::Render(Display *display, Window window, GC gc) {
  for (auto child : m_children) {
    child->Render(display, window, gc);
  }
}

Rect RowNode::Layout(Display *display, GC gc) {
  int x = 0;
  int width = 0;

  for (auto &child : m_children) {
    Rect bound = child->Layout(display, gc);
    child->m_x = x + width;
    width += bound.width;
    child->m_y = bound.ascent;
  }

  return Rect{width};
}

} // namespace NovaUI
