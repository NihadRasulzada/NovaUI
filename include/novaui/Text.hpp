#pragma once

#include "Node.hpp"
#include <memory>
#include <string>

namespace NovaUI {
class TextNode : public Node {
public:
  TextNode(std::string text);
  void Render() override;

private:
  std::string m_text;
};

inline std::shared_ptr<Node> Text(std::string text) {
  return std::make_shared<TextNode>(std::move(text));
}
} // namespace NovaUI
