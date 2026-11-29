#include "novaui/Row.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace NovaUI {

RowNode::RowNode(std::vector<std::shared_ptr<Node>> children) {
  m_children.reserve(children.size());

  for (auto &child : children) {
    if (!child) {
      throw std::invalid_argument("RowNode cannot contain a null child.");
    }

    m_children.emplace_back(std::move(child), LayoutMetrics{});
  }
}

void RowNode::Render(INodeRenderPort &renderer) {
  for (const auto &child : m_children) {
    child.first->Render(renderer);
  }
}

LayoutMetrics RowNode::Layout() {
  LayoutMetrics result{};

  for (auto &child : m_children) {
    child.second = child.first->Layout();

    result.width += child.second.width;
    result.ascent = std::max(result.ascent, child.second.ascent);
    result.descent = std::max(result.descent, child.second.descent);
  }

  result.height = result.ascent + result.descent;
  return result;
}

void RowNode::Arrange(int x, int baselineY) {
  Node::Arrange(x, baselineY);

  for (auto &child : m_children) {
    // Bütün uşaqlar eyni baseline-da yerləşir.
    child.first->Arrange(x, baselineY);
    x += child.second.width;
  }
}

} // namespace NovaUI
