#pragma once

#include "../FontManager.hpp"
#include "../Node.hpp"
#include "../style/BorderStyle.hpp"

#include <functional>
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

  ButtonNode &SetOnClick(std::function<void()> callback);
  bool HandleMouseClick(int x, int y) override;

private:
  std::string m_text;
  FontManager m_manager;

  std::function<void()> m_onClick;

  Color m_foregroundColor{255, 255, 255};
  Color m_backgroundColor{37, 99, 235};

  BorderStyle m_borderStyle{};
};

} // namespace NovaUI
