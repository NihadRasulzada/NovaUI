#include "novaui/Column.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace NovaUI {

ColumnNode::ColumnNode(std::vector<std::shared_ptr<Node>> children) {
  m_children.reserve(children.size());

  for (auto &child : children) {
    if (!child) {
      throw std::invalid_argument("ColumnNode cannot contain a null child.");
    }

    m_children.emplace_back(std::move(child), LayoutMetrics{});
  }
}

void ColumnNode::Render(INodeRenderPort &renderer) {
  for (const auto &child : m_children) {
    child.first->Render(renderer);
  }
}

LayoutMetrics ColumnNode::Layout() {
  LayoutMetrics result{};

  if (m_children.empty()) {
    return result;
  }

  for (auto &child : m_children) {
    child.second = child.first->Layout();

    result.width = std::max(result.width, child.second.width);
    result.height += child.second.height;
  }

  // Column-un baseline-ı ilk uşağın baseline-ıdır.
  result.ascent = m_children.front().second.ascent;
  result.descent = result.height - result.ascent;

  return result;
}

void ColumnNode::Arrange(int x, int baselineY) {
  Node::Arrange(x, baselineY);

  if (m_children.empty()) {
    return;
  }

  // İlk uşağın yuxarı sərhədi: baseline - ascent.
  int childTop = baselineY - m_children.front().second.ascent;

  for (auto &child : m_children) {
    const LayoutMetrics &metrics = child.second;
    const int childBaselineY = childTop + metrics.ascent;

    child.first->Arrange(x, childBaselineY);
    childTop += metrics.height;
  }
}

} // namespace NovaUI
