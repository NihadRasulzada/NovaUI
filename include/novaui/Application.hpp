#pragma once

#include "Node.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <functional>
#include <memory>

namespace NovaUI {
class Application {
public:
  Application();
  ~Application();

  Application(const Application &) = delete;
  Application &operator=(const Application &) = delete;

  void Run();
  void SetRoot(std::function<std::shared_ptr<Node>()> root);

private:
  Display *m_display{};
  int m_screen{};

  Window m_window{};
  GC m_gc{};

  std::shared_ptr<Node> m_root;
  std::function<std::shared_ptr<Node>()> m_rootFactory;
};
} // namespace NovaUI
