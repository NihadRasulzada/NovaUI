#pragma once

#include "Node.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <functional>
#include <memory>
#include <string>

namespace NovaUI {
class Application {
public:
  Application();
  ~Application();

  Application(const Application &) = delete;
  Application &operator=(const Application &) = delete;

  void Run();
  void SetRoot(std::function<std::shared_ptr<Node>()> root);
  void SetTitle(std::string title);

private:
  void InitializeWindow();
  void RunEventLoop();
  void HandleEvent(const XEvent &event, bool &running, Atom wmDelete);
  void Render();

private:
  Display *m_display{};
  int m_screen{};

  Window m_window{};
  GC m_gc{};

  std::string m_title;

  std::shared_ptr<Node> m_root;
  std::function<std::shared_ptr<Node>()> m_rootFactory;
};
} // namespace NovaUI
