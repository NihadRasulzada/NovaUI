#pragma once

#include <X11/Xlib.h>

namespace NovaUI {
class Node {
public:
  virtual ~Node() = default;
  virtual void Render(Display *display, Window window, GC gc) = 0;
};
} // namespace NovaUI
