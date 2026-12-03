#include "novaui/nodes/Row.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace NovaUI {

RowNode::RowNode(std::vector<std::unique_ptr<Node>> children, int gap)
    : gap(gap) {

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

  if (!m_children.empty()) {
    result.width += gap * static_cast<int>(m_children.size() - 1);
  }

  result.height = result.ascent + result.descent;

  return ApplyBoxModel(result);
}

void RowNode::Arrange(int x, int baselineY) {
  Node::Arrange(x, baselineY);

  int childX = m_x + GetPadding();

  for (size_t i = 0; i < m_children.size(); ++i) {
    auto &[child, size] = m_children[i];

    child->Arrange(childX, baselineY);

    childX += size.width;

    if (i + 1 < m_children.size())
      childX += gap;
  }
}

} // namespace NovaUI
