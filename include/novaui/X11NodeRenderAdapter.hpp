#include "INodeRenderPort.hpp"
#include <X11/Xlib.h>

namespace NovaUI {
class X11NodeRenderAdapter final : public INodeRenderPort {
public:
  X11NodeRenderAdapter(Display *display, Window window, GC gc);
  ~X11NodeRenderAdapter() override = default;

  void DrawText(int x, int y, int ascent, RasterizedCanvas &canvas) override;

private:
  Display *m_display;
  Window m_window;
  GC m_gc;
};
} // namespace NovaUI
