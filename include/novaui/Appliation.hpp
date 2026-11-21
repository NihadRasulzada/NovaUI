#pragma once

#include "Node.hpp"
#include <X11/Xlib.h>
#include <functional>
namespace NovaUI {
class Application {
public:
  Application();

  void Run();
  void SetRoot(std::function<Node()> root);

private:
  Display *m_display;
  int m_screen;
  GC m_gc;
};
} // namespace NovaUI
