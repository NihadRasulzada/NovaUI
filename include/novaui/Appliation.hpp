#pragma once

#include <X11/Xlib.h>
namespace NovaUI {
class Application {
public:
  Application();

  void Run();

private:
  Display *m_display;
  int m_screen;
};
} // namespace NovaUI
