#include "novaui/Row.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <algorithm>
#include <memory>
#include <vector>

namespace NovaUI {
RowNode::RowNode(std::vector<std::shared_ptr<Node>> children) {
  for (auto &child : children) {
    m_children.push_back(std::make_pair(std::move(child), Rect{}));
  }
}
void RowNode::Render(Display *display, Window window, GC gc) {
  for (const auto &child : m_children) {
    child.first->Render(display, window, gc);
  }
}

Rect RowNode::Layout(Display *display, GC gc) {
  int width = 0;
  int ascent = 0;
  int descent = 0;

  Rect bound;

  for (auto &child : m_children) {
    bound = child.first->Layout(display, gc);
    child.second = bound;
    width += bound.width;
    ascent = std::max(ascent, bound.ascent);
    descent = std::max(descent, bound.descent);
  }

  return Rect{width, ascent, descent};
}

void RowNode::Arrange(int x, int baseLineY) {
  for (auto &child : m_children) {
    child.first->Arrange(x, baseLineY);
    x += child.second.width;
  }
}

} // namespace NovaUI
