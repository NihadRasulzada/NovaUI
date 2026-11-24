#pragma once

#include "Node.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <memory>
#include <string>
#include <utility>

namespace NovaUI {

struct TextOptions {
  std::string font_family;
  int font_size;
};

class TextNode final : public Node {
public:
  explicit TextNode(std::string text, TextOptions options = {});
  void Render(Display *display, Window window, GC gc) override;
  Rect Layout(Display *display, GC gc) override;

private:
  std::string m_text;
  std::string m_font_family;
  int m_font_size;
};

inline std::shared_ptr<Node> Text(std::string text, TextOptions options = {}) {
  return std::make_shared<TextNode>(std::move(text), std::move(options));
}
} // namespace NovaUI
