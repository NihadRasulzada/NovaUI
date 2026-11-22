#pragma once

#include "Node.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <memory>
#include <vector>

namespace NovaUI {
class ColumnNode final : public Node {
public:
  explicit ColumnNode(std::vector<std::shared_ptr<Node>> children);

  void Render(Display *display, Window window, GC gc) override;

  Rect Layout(Display *display, GC gc) override;

private:
  std::vector<std::shared_ptr<Node>> m_children;
};

inline std::shared_ptr<Node>
Column(std::vector<std::shared_ptr<Node>> children) {
  return std::make_shared<ColumnNode>(children);
}
} // namespace NovaUI
