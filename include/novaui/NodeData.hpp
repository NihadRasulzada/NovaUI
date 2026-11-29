#pragma once

namespace NovaUI {

struct Rect {
  int x = 0;
  int y = 0;
  int width = 0;
  int height = 0;
};

struct Size {
  int width = 0;
  int height = 0;
};

struct LayoutMetrics {
  int width = 0;
  int height = 0;
  int ascent = 0;
  int descent = 0;
};

} // namespace NovaUI
