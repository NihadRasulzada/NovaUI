#include "novaui/Column.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <algorithm>
#include <memory>
#include <utility>
#include <vector>

namespace NovaUI {
ColumnNode::ColumnNode(std::vector<std::shared_ptr<Node>> children) {
  for (auto &child : children) {
    m_children.push_back(std::make_pair(std::move(child), Rect{}));
  }
}

void ColumnNode::Render(Display *display, Window window, GC gc) {
  for (const auto &child : m_children) {
    child.first->Render(display, window, gc);
  }
}

Rect ColumnNode::Layout(Display *display, GC gc) {
  if (m_children.empty())
    return Rect{0, 0, 0};
  int width = 0;
  int ascent = 0;
  int descent = 0;

  Rect bound;

  for (auto &child : m_children) {
    bound = child.first->Layout(display, gc);
    child.second = bound;
    width = std::max(width, bound.width);
    ascent += bound.ascent + bound.descent;
    descent = bound.descent;
  }

  ascent -= bound.descent;

  return Rect{width, ascent, descent};
}

void ColumnNode::Arrange(int x, int baseLineY) {
  if (m_children.empty())
    return;

  int totalHeight = 0;

  for (const auto &child : m_children) {
    totalHeight += child.second.ascent + child.second.descent;
  }

  int baseLine = baseLineY - totalHeight + m_children.back().second.descent;

  for (auto &child : m_children) {
    baseLine += child.second.ascent;
    child.first->Arrange(x, baseLine);
    baseLine += child.second.descent;
  }
}
} // namespace NovaUI
