#include "novaui/Appliation.hpp"

#include <X11/X.h>
#include <X11/Xlib.h>
#include <functional>
#include <stdexcept>

NovaUI::Application::Application()
    : m_display(XOpenDisplay(nullptr)), m_screen(0) {
  if (m_display == nullptr) {
    throw std::runtime_error("Failed to open X11 display.");
  }

  m_screen = DefaultScreen(m_display);
}

void NovaUI::Application::Run() {
  Window window = XCreateSimpleWindow(
      m_display, RootWindow(m_display, m_screen), 0, 0, 800, 600, 0,
      BlackPixel(m_display, m_screen), WhitePixel(m_display, m_screen));

  XSelectInput(m_display, window, ExposureMask); // Event registrasiyasi

  Atom wmDelete = XInternAtom(m_display, "WM_DELETE_WINDOW", False);
  XSetWMProtocols(m_display, window, &wmDelete, 1);

  GC gc = XCreateGC(m_display, window, 0, nullptr);

  if (!gc) {
    XDestroyWindow(m_display, window);
    XCloseDisplay(m_display);
    return;
  }

  XMapWindow(m_display, window);

  bool running = true;
  XEvent event{};

  while (running) {
    XNextEvent(m_display, &event);

    switch (event.type) {

    case Expose: {
      if (event.xexpose.count != 0)
        break;

      XSetForeground(m_display, gc, BlackPixel(m_display, m_screen));

      XDrawString(m_display, window, gc, 50, 50, "NovaUI - Text Rendering", 24);

      XDrawString(m_display, window, gc, 50, 100, "Hello NovaUI!", 13);

      XDrawString(m_display, window, gc, 50, 150, "This is a simple text.", 22);

      XDrawString(m_display, window, gc, 50, 200, "Text rendered using X11.",
                  24);

      XFlush(m_display);
      break;
    }

    case ClientMessage: {
      if (static_cast<Atom>(event.xclient.data.l[0]) == wmDelete)
        running = false;

      break;
    }

    default:
      break;
    }
  }

  XFreeGC(m_display, gc);
  XDestroyWindow(m_display, window);
  XCloseDisplay(m_display);
}

void NovaUI::Application::SetRoot(std::function<NovaUI::Node()> root) {}
