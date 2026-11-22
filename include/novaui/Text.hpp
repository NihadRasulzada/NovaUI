#pragma once

#include "Node.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <memory>
#include <string>

namespace NovaUI {
class TextNode final : public Node {
public:
  explicit TextNode(std::string text);

  void Render(Display *display, Window window, GC gc) override;

  Rect Layout(Display *display, GC gc) override;

private:
  std::string m_text;
};

inline std::shared_ptr<Node> Text(std::string text) {
  return std::make_shared<TextNode>(std::move(text));
}
} // namespace NovaUI
