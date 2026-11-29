#pragma once

#include "INodeRenderPort.hpp"
#include "novaui/NodeData.hpp"
#include <X11/Xlib.h>

namespace NovaUI {

class Node {
public:
  virtual ~Node() = default;
  virtual void Render(INodeRenderPort &renderer) = 0;
  virtual Rect Layout() = 0;
  virtual void Arrange(int x, int baseLineY) {
    m_x = x;
    m_y = baseLineY;
  };

public:
  int m_x;
  int m_y;
};
} // namespace NovaUI
