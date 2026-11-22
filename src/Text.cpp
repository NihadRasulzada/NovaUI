#include "novaui/Text.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <iostream>
#include <string>

namespace NovaUI {

TextNode::TextNode(std::string text) : m_text(text) {}

void TextNode::Render(Display *display, Window window, GC gc) {
  std::cout << "TextNode Render: " << m_text << '\n'
            << "  X: " << m_x << '\n'
            << "  Y: " << m_y << '\n';

  XDrawString(display, window, gc, m_x, m_y, m_text.c_str(),
              static_cast<int>(m_text.size()));
}

Rect TextNode::Layout(Display *display, GC gc) {
  XFontStruct *font = XQueryFont(display, XGContextFromGC(gc));

  if (!font)
    throw std::runtime_error("Failed to query font.");

  int textWidth =
      XTextWidth(font, m_text.c_str(), static_cast<int>(m_text.size()));

  Rect rect{textWidth, font->ascent, font->descent};

  std::cout << "TextNode Layout: " << m_text << '\n'
            << "  Width: " << rect.width << '\n'
            << "  Ascent: " << rect.ascent << '\n'
            << "  Descent: " << rect.descent << '\n';

  XFreeFontInfo(nullptr, font, 1);

  return rect;
}
} // namespace NovaUI
