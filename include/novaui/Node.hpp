#pragma once

#include "INodeRenderPort.hpp"
#include "novaui/NodeData.hpp"

namespace NovaUI {

class Node {
public:
  virtual ~Node() = default;

  virtual void Render(INodeRenderPort &renderer) = 0;
  virtual LayoutMetrics Layout() = 0;

  // baselineY node-un ilk baseline koordinatıdır, top koordinatı deyil.
  virtual void Arrange(int x, int baselineY) {
    m_x = x;
    m_y = baselineY;
  }

protected:
  int m_x = 0;
  int m_y = 0;
};

} // namespace NovaUI
