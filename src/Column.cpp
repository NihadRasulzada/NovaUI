#include "novaui/Column.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <memory>
#include <vector>

namespace NovaUI {
ColumnNode::ColumnNode(std::vector<std::shared_ptr<Node>> children)
    : m_children(children) {}

void ColumnNode::Render(Display *display, Window window, GC gc) {
  for (auto child : m_children) {
    child->Render(display, window, gc);
  }
}

// helelik bo formada qalmaginin terefdariyam, her bir childin oz width ve
// height i olsun, column qeder olmasin.
Rect ColumnNode::Layout(Display *display, GC gc) {
  int x = 0;
  int width = 0;
  int height = 0;

  for (auto &child : m_children) {
    Rect bound = child->Layout(display, gc);
    child->m_x = x;
    child->m_y = bound.ascent + height;
    if (bound.width > width)
      width = bound.width;
    height += bound.ascent + bound.descent;
  }

  return Rect{width};
}
} // namespace NovaUI
