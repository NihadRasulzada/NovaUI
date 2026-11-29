#pragma once

#include "FontManager.hpp"
#include "INodeRenderPort.hpp"
#include "Node.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <ft2build.h>
#include <memory>
#include <string>
#include <utility>
#include FT_FREETYPE_H
#include FT_SYNTHESIS_H

namespace NovaUI {

class TextNode final : public Node {
public:
  explicit TextNode(std::string text);
  void Render(INodeRenderPort &renderer) override;
  Rect Layout() override;

private:
  std::string m_text;
  std::string m_font = "Roboto";
  int m_font_size = 24;
  FontManager m_manager;
  Rect m_bounds{};
};

inline std::shared_ptr<Node> Text(std::string text) {
  return std::make_shared<TextNode>(std::move(text));
}
} // namespace NovaUI
