#include "novaui/Application.hpp"
#include "novaui/X11NodeRenderAdapter.hpp"

#include <X11/X.h>
#include <X11/Xlib.h>

#include <stdexcept>
#include <utility>

namespace NovaUI {

namespace {

constexpr unsigned int WindowWidth = 1600;
constexpr unsigned int WindowHeight = 1200;

} // namespace

Application::Application() : m_display(XOpenDisplay(nullptr)) {

  if (!m_display)
    throw std::runtime_error("Failed to open X11 display.");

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

void Application::SetRoot(std::function<std::unique_ptr<Node>()> root) {

  if (!root)
    throw std::invalid_argument("Root factory cannot be empty.");

  m_rootFactory = std::move(root);
}

void Application::SetTitle(std::string title) {
  if (title.empty())
    throw std::invalid_argument("Title cannot be empty.");

  m_title = std::move(title);
}

void Application::Run() {
  if (m_title.empty())
    throw std::logic_error("Title has not been set.");

  if (!m_rootFactory)
    throw std::logic_error("Root component has not been set.");

  if (m_window)
    throw std::logic_error("Application is already running.");

  m_root = m_rootFactory();

  if (!m_root)
    throw std::runtime_error("Root factory returned nullptr.");

  InitializeWindow();
  RunEventLoop();
}

void Application::InitializeWindow() {
  m_window = XCreateSimpleWindow(m_display, RootWindow(m_display, m_screen), 0,
                                 0, WindowWidth, WindowHeight, 0,
                                 BlackPixel(m_display, m_screen),
                                 WhitePixel(m_display, m_screen));

  if (!m_window)
    throw std::runtime_error("Failed to create X11 window.");

  XStoreName(m_display, m_window, m_title.c_str());

  XSelectInput(m_display, m_window, ExposureMask | ButtonPressMask);

  Atom wmDelete = XInternAtom(m_display, "WM_DELETE_WINDOW", False);

  XSetWMProtocols(m_display, m_window, &wmDelete, 1);

  m_gc = XCreateGC(m_display, m_window, 0, nullptr);

  if (!m_gc)
    throw std::runtime_error("Failed to create graphics context.");

  XMapWindow(m_display, m_window);
  XFlush(m_display);
}

void Application::RunEventLoop() {
  bool running = true;
  XEvent event{};

  Atom wmDelete = XInternAtom(m_display, "WM_DELETE_WINDOW", False);

  while (running) {
    XNextEvent(m_display, &event);

    HandleEvent(event, running, wmDelete);
  }
}

void Application::HandleEvent(const XEvent &event, bool &running,
                              Atom wmDelete) {

  switch (event.type) {

  case Expose:
    if (event.xexpose.count == 0)
      Render();

    break;

  case ClientMessage:
    if (static_cast<Atom>(event.xclient.data.l[0]) == wmDelete)
      running = false;

    break;
  case ButtonPress:
    if (event.xbutton.button == Button1) {
      m_root->HandleMouseClick(event.xbutton.x, event.xbutton.y);
    }
    break;

  default:
    break;
  }
}

void Application::Render() {
  XSetForeground(m_display, m_gc, BlackPixel(m_display, m_screen));

  const LayoutMetrics rootMetrics = m_root->Layout();

  // Root-un yuxarı sərhədi y = 0 olsun deyə baseline ascent qədər aşağıdır.
  m_root->Arrange(0, rootMetrics.ascent);

  X11NodeRenderAdapter renderer(m_display, m_window, m_gc);
  m_root->Render(renderer);

  XFlush(m_display);
}

} // namespace NovaUI
