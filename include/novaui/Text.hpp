#pragma once

#include "FontManager.hpp"
#include "INodeRenderPort.hpp"
#include "Node.hpp"
#include "NodeData.hpp"
#include <memory>
#include <string>
#include <utility>

namespace NovaUI {

class TextNode final : public Node {
public:
  explicit TextNode(std::string text);
  void Render(INodeRenderPort &renderer) override;
  LayoutMetrics Layout() override;

public:
  std::string font = "Roboto";
  int font_size = 24;

private:
  std::string m_text;
  FontManager m_manager;
};

inline std::shared_ptr<Node> Text(std::string text) {
  return std::make_shared<TextNode>(std::move(text));
}
} // namespace NovaUI
