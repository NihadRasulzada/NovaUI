#include "novaui/X11NodeRenderAdapter.hpp"
#include "novaui/FontManagerData.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <stdexcept>
#include <vector>

namespace NovaUI {
X11NodeRenderAdapter::X11NodeRenderAdapter(Display *display, Window window,
                                           GC gc)
    : m_display(display), m_window(window), m_gc(gc) {}

unsigned long PackChannel(uint8_t value, unsigned long mask) {

  if (mask == 0) {
    return 0;
  }

  unsigned int shift = std::countr_zero(mask);

  unsigned long maxValue = mask >> shift;

  return (((static_cast<unsigned long>(value) * maxValue + 127) / 255)
          << shift) &
         mask;
}

unsigned long ToX11Pixel(Visual *visual, const Color &color) {

  return PackChannel(color.r, visual->red_mask) |
         PackChannel(color.g, visual->green_mask) |
         PackChannel(color.b, visual->blue_mask);
}

void X11NodeRenderAdapter::DrawText(int x, int y, int ascent,
                                    RasterizedCanvas &canvas) {
  Visual *visual = DefaultVisual(m_display, DefaultScreen(m_display));

  if (visual->c_class != TrueColor) {
    throw std::runtime_error("This demo requires an X11 TrueColor visual");
  }

  int depth = DefaultDepth(m_display, DefaultScreen(m_display));

  XImage *image = XCreateImage(m_display, visual, depth, ZPixmap, 0, nullptr,
                               canvas.width, canvas.height, 32, 0);

  if (!image) {
    throw std::runtime_error("Failed to create XImage");
  }

  image->data = static_cast<char *>(
      std::calloc(static_cast<size_t>(image->bytes_per_line), image->height));

  if (!image->data) {
    XDestroyImage(image);

    throw std::runtime_error("Failed to allocate XImage memory");
  }

  for (int py = 0; py < canvas.height; ++py) {

    for (int px = 0; px < canvas.width; ++px) {

      unsigned long pixel = ToX11Pixel(
          visual, canvas.pixels[static_cast<size_t>(py) * canvas.width + px]);

      XPutPixel(image, px, py, pixel);
    }
  }

  XPutImage(m_display, m_window, m_gc, image, 0, 0, x, y - ascent, canvas.width,
            canvas.height);

  XDestroyImage(image);

  XFlush(m_display);
}
} // namespace NovaUI
