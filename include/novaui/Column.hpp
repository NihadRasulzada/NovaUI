#pragma once

#include "novaui/INodeRenderPort.hpp"
#include "novaui/Node.hpp"

#include <memory>
#include <utility>
#include <vector>

namespace NovaUI {

class ColumnNode final : public Node {
public:
  explicit ColumnNode(std::vector<std::shared_ptr<Node>> children);

  void Render(INodeRenderPort &renderer) override;
  LayoutMetrics Layout() override;
  void Arrange(int x, int baselineY) override;

private:
  std::vector<std::pair<std::shared_ptr<Node>, LayoutMetrics>> m_children{};
};

inline std::shared_ptr<Node>
Column(std::vector<std::shared_ptr<Node>> children) {
  return std::make_shared<ColumnNode>(std::move(children));
}

} // namespace NovaUI
