#include "novaui/Text.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <string>

NovaUI::TextNode::TextNode(std::string text) : m_text(text) {}

void NovaUI::TextNode::Render(Display *display, Window window, GC gc) {
  XFontStruct *font = XQueryFont(display, XGContextFromGC(gc));

  if (!font)
    throw std::runtime_error("Failed to query font.");

  int textWidth =
      XTextWidth(font, m_text.c_str(), static_cast<int>(m_text.size()));

  int textHeight = font->ascent + font->descent;

  int x = 0;
  int y = font->ascent;

  XDrawString(display, window, gc, x, y, m_text.c_str(),
              static_cast<int>(m_text.size()));

  XFreeFontInfo(nullptr, font, 1);
}
