#pragma once

#include "Node.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <memory>
#include <string>

namespace NovaUI {
class TextNode final : public Node {
public:
  explicit TextNode(std::string text, int x, int y);

  void Render(Display *display, Window window, GC gc) override;

private:
  std::string m_text;
  int m_x;
  int m_y;
};

inline std::shared_ptr<Node> Text(std::string text, int x = 50, int y = 50) {
  return std::make_shared<TextNode>(std::move(text), x, y);
}
} // namespace NovaUI
