#pragma once

#include "../FontManager.hpp"
#include "../FontManagerData.hpp"
#include "../INodeRenderPort.hpp"
#include "../Node.hpp"
#include "../NodeData.hpp"
#include "../style/BorderStyle.hpp"
#include <string>

namespace NovaUI {

class TextNode final : public Node {
public:
  explicit TextNode(std::string text);
  void Render(INodeRenderPort &renderer) override;
  LayoutMetrics Layout() override;
  TextNode &SetForegroundColor(Color color) {
    m_foregroundColor = color;
    return *this;
  }
  TextNode &SetBackgroundColor(Color color) {
    m_backgroundColor = color;
    return *this;
  }
  TextNode &SetBorder(BorderStyle border) {
    if (border.width < 0)
      throw std::invalid_argument("Border width cannot be negative.");

    m_borderStyle = border;
    return *this;
  }

private:
  std::string font = "Roboto";
  int font_size = 24;
  std::string m_text;
  FontManager m_manager;
  Color m_foregroundColor;
  Color m_backgroundColor;
  BorderStyle m_borderStyle;
};

} // namespace NovaUI
