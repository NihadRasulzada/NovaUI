#pragma once

#include "../FontManager.hpp"
#include "../Node.hpp"
#include "../style/BorderStyle.hpp"

#include <string>

namespace NovaUI {

class ButtonNode final : public Node {
public:
  explicit ButtonNode(std::string text);

  void Render(INodeRenderPort &renderer) override;
  LayoutMetrics Layout() override;

  ButtonNode &SetForegroundColor(Color color);
  ButtonNode &SetBackgroundColor(Color color);
  ButtonNode &SetBorder(BorderStyle border);

private:
  std::string m_text;
  FontManager m_manager;

  Color m_foregroundColor{255, 255, 255};
  Color m_backgroundColor{37, 99, 235};

  BorderStyle m_borderStyle{};
};

} // namespace NovaUI
