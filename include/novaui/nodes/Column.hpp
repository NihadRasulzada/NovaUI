#pragma once

#include "novaui/INodeRenderPort.hpp"
#include "novaui/Node.hpp"

#include <memory>
#include <utility>
#include <vector>

namespace NovaUI {

class ColumnNode final : public Node {
public:
  explicit ColumnNode(std::vector<std::unique_ptr<Node>> children, int gap);

  void Render(INodeRenderPort &renderer) override;
  LayoutMetrics Layout() override;
  void Arrange(int x, int baselineY) override;

  bool HandleMouseClick(int x, int y) override {
    for (auto &child : m_children) {
      if (child.first->HandleMouseClick(x, y))
        return true;
    }

    return false;
  }

public:
  int gap = 0;

private:
  std::vector<std::pair<std::unique_ptr<Node>, LayoutMetrics>> m_children{};
};

template <typename... T>
inline std::unique_ptr<Node> Column(int gap, T &&...children) {
  std::vector<std::unique_ptr<Node>> nodes;

  nodes.reserve(sizeof...(T));

  (nodes.emplace_back(std::forward<T>(children)), ...);

  return std::make_unique<ColumnNode>(std::move(nodes), gap);
}

} // namespace NovaUI
