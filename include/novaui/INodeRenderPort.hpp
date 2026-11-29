#pragma once

#include "novaui/FontManagerData.hpp"

namespace NovaUI {
class INodeRenderPort {
public:
  virtual ~INodeRenderPort() = default;
  virtual void DrawText(int x, int y, int ascent, RasterizedCanvas &canvas) = 0;
};
} // namespace NovaUI
