#include "novaui/Text.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <cstddef>
#include <cstdint>
#include <freetype/ftimage.h>
#include <freetype/fttypes.h>
#include <ft2build.h>
#include <novaui/FontManager.hpp>
#include <string>
#include <vector>
#include FT_FREETYPE_H
#include FT_SYNTHESIS_H

namespace NovaUI {

TextNode::TextNode(std::string text)
    : m_text(text), m_manager(m_text, m_font, m_font_size) {}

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

void TextNode::Render(Display *display, Window window, GC gc) {
  RasterizedCanvas canvas = m_manager.Rasterize();

  Visual *visual = DefaultVisual(display, DefaultScreen(display));

  if (visual->c_class != TrueColor) {
    throw std::runtime_error("This demo requires an X11 TrueColor visual");
  }

  int depth = DefaultDepth(display, DefaultScreen(display));

  XImage *image = XCreateImage(display, visual, depth, ZPixmap, 0, nullptr,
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

  XPutImage(display, window, gc, image, 0, 0, m_x, m_y - m_bounds.ascent,
            canvas.width, canvas.height);

  XDestroyImage(image);

  XFlush(display);
}

Rect TextNode::Layout(Display *display, GC gc) {
  m_bounds = m_manager.Measure();
  return m_bounds;
}
} // namespace NovaUI
