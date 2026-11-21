#include "novaui/Text.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <string>

NovaUI::TextNode::TextNode(std::string text, int x, int y)
    : m_text(text), m_x(x), m_y(y) {}

void NovaUI::TextNode::Render(Display *display, Window window, GC gc) {
  XDrawString(display, window, gc, m_x, m_y, m_text.c_str(),
              static_cast<int>(m_text.size()));
}
