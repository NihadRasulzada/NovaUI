#include "novaui/Application.hpp"

#include <X11/X.h>
#include <X11/Xlib.h>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>

namespace NovaUI {

Application::Application() : m_display(XOpenDisplay(nullptr)) {
  if (m_display == nullptr) {
    throw std::runtime_error("Failed to open X11 display.");
  }

  m_screen = DefaultScreen(m_display);
}

Application::~Application() {
  if (!m_display)
    return;

  if (m_gc)
    XFreeGC(m_display, m_gc);

  if (m_window)
    XDestroyWindow(m_display, m_window);

  XCloseDisplay(m_display);
}

void Application::SetRoot(std::function<std::shared_ptr<Node>()> root) {
  if (!root)
    throw std::invalid_argument("Root factory cannot be empty.");

  m_rootFactory = std::move(root);
}

void Application::SetTitle(std::string title) {
  if (title.empty())
    throw std::invalid_argument("Title can not be empty.");

  m_title = title;
}

void NovaUI::Application::Run() {
  if (m_title.empty())
    throw std::logic_error("Title has not been set.");

  if (!m_rootFactory)
    throw std::logic_error("Root component has not been set.");

  if (m_window)
    throw std::logic_error("Application is already running.");

  m_root = m_rootFactory();

  if (!m_root)
    throw std::runtime_error("Root factory returned nullptr.");

  m_window = XCreateSimpleWindow(
      m_display, RootWindow(m_display, m_screen), 0, 0, 800, 600, 0,
      BlackPixel(m_display, m_screen), WhitePixel(m_display, m_screen));

  XStoreName(m_display, m_window, m_title.c_str());

  XSelectInput(m_display, m_window, ExposureMask); // Event registrasiyasi

  Atom wmDelete = XInternAtom(m_display, "WM_DELETE_WINDOW", False);
  XSetWMProtocols(m_display, m_window, &wmDelete, 1);

  m_gc = XCreateGC(m_display, m_window, 0, nullptr);

  if (!m_gc)
    throw std::runtime_error("Failed to create graphics context.");

  XMapWindow(m_display, m_window);
  XFlush(m_display);

  bool running = true;
  XEvent event{};

  while (running) {
    XNextEvent(m_display, &event);

    switch (event.type) {

    case Expose: {
      if (event.xexpose.count != 0)
        break;

      XSetForeground(m_display, m_gc, BlackPixel(m_display, m_screen));

      m_root->Layout(m_display, m_gc);
      m_root->Render(m_display, m_window, m_gc);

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
}
} // namespace NovaUI
