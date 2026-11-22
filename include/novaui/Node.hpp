#pragma once

#include <X11/Xlib.h>

namespace NovaUI {
struct Rect {
  int width;
  int ascent;
  int descent;
};

class Node {
public:
  virtual ~Node() = default;
  virtual void Render(Display *display, Window window, GC gc) = 0;
  virtual Rect Layout(Display *display, GC gc) = 0;
  virtual void Arrange(int x, int baseLineY) {
    m_x = x;
    m_y = baseLineY;
  };

public:
  int m_x;
  int m_y;
};
} // namespace NovaUI
