#pragma once

namespace NovaUI {
class Node {
public:
  virtual ~Node() = default;
  virtual void Render() = 0;
};
} // namespace NovaUI
