#pragma once

#include "Node.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <cstdint>
#include <ft2build.h>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include FT_FREETYPE_H
#include FT_SYNTHESIS_H

namespace NovaUI {

struct Color {
  uint8_t r = 20;
  uint8_t g = 20;
  uint8_t b = 20;
};

struct TextOptions {
  unsigned int pixelWidth = 0;
  unsigned int pixelHeight = 32;

  int maxWidth = 800;

  bool bold = false;
  bool italic = false;

  Color foreground{20, 20, 20};
  Color background{255, 255, 255};
};

struct GlyphBitmap {
  int x = 0;
  int y = 0;

  unsigned int width = 0;
  unsigned int height = 0;

  std::vector<uint8_t> pixels;
};

class TextNode final : public Node {
public:
  explicit TextNode(std::string text);
  void Render(Display *display, Window window, GC gc) override;
  Rect Layout(Display *display, GC gc) override;

private:
  std::string m_text;
};

inline std::shared_ptr<Node> Text(std::string text) {
  return std::make_shared<TextNode>(std::move(text));
}
} // namespace NovaUI
