#include "novaui/FontManager.hpp"
#include <algorithm>
#include <cstdint>
#include <freetype/freetype.h>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace NovaUI {
FontManager::FontManager(std::string text, std::string font,
                         unsigned int font_size)
    : m_text(std::move(text)) {
  m_options.pixelHeight = font_size;
  if (font == "Roboto") {
    const std::string font_path = "assets/fonts/roboto/Roboto-Regular.ttf";
    if (FT_Init_FreeType(&m_library))
      throw std::runtime_error("Failed to initialize FreeType");
    if (FT_New_Face(m_library, font_path.c_str(), 0, &m_face)) {
      FT_Done_FreeType(m_library);
      throw std::runtime_error("Failed to load font: " + font_path);
    }
  } else {
    throw std::invalid_argument("Unsupported font: " + font);
  }
}

FontManager::~FontManager() {
  if (m_face)
    FT_Done_Face(m_face);

  if (m_library)
    FT_Done_FreeType(m_library);
}

void FontManager::SetForegroundColor(Color color) {
  m_options.foreground = color;
}

void FontManager::SetBackgroundColor(Color color) {
  m_options.background = color;
}

std::vector<uint32_t> Utf8Decoder(std::string &text) {
  std::vector<uint32_t> result;

  for (size_t i = 0; i < text.size();) {
    uint8_t c = static_cast<uint8_t>(text[i]);

    uint32_t codepoint = 0;

    uint32_t minimum = 0;

    size_t length = 0;

    if (c <= 0x7F) {
      codepoint = c;
      length = 1;

    } else if ((c & 0xE0) == 0xC0) {
      codepoint = c & 0x1F;
      minimum = 0x80;
      length = 2;

    } else if ((c & 0xF0) == 0xE0) {
      codepoint = c & 0x0F;
      minimum = 0x800;
      length = 3;

    } else if ((c & 0xF8) == 0xF0) {
      codepoint = c & 0x07;
      minimum = 0x10000;
      length = 4;

    } else {
      result.push_back(0xFFFD);
      ++i;
      continue;
    }

    bool valid = i + length <= text.size();

    if (valid) {
      for (size_t j = 1; j < length; ++j) {
        uint8_t next = static_cast<uint8_t>(text[i + j]);

        if ((next & 0xC0) != 0x80) {
          valid = false;
          break;
        }

        codepoint = (codepoint << 6) | (next & 0x3F);
      }
    }

    if (!valid || codepoint < minimum || codepoint > 0x10FFFF ||
        (codepoint >= 0xD800 && codepoint <= 0xDFFF)) {

      result.push_back(0xFFFD);

      ++i;
      continue;
    }

    result.push_back(codepoint);

    i += length;
  }

  return result;
}

int ToPixels(FT_Pos value) { return static_cast<int>(value / 64); }

uint8_t GetBitmapPixel(const FT_Bitmap &bitmap, unsigned int x,
                       unsigned int y) {

  const unsigned char *row;

  if (bitmap.pitch >= 0) {
    row = bitmap.buffer + y * bitmap.pitch;
  } else {
    row = bitmap.buffer + (bitmap.rows - 1 - y) * (-bitmap.pitch);
  }

  if (bitmap.pixel_mode == FT_PIXEL_MODE_GRAY) {

    unsigned int maxGray = bitmap.num_grays > 1 ? bitmap.num_grays - 1 : 1;

    unsigned int value = row[x] * 255 / maxGray;

    return static_cast<uint8_t>(std::min(value, 255u));
  }

  if (bitmap.pixel_mode == FT_PIXEL_MODE_MONO) {

    return (row[x >> 3] & (0x80 >> (x & 7))) ? 255 : 0;
  }

  return 0;
}

uint8_t Blend(uint8_t background, uint8_t foreground, uint8_t alpha) {

  return static_cast<uint8_t>(
      (foreground * alpha + background * (255 - alpha) + 127) / 255);
}

RasterizedCanvas FontManager::Rasterize() {
  FT_Error error =
      FT_Set_Pixel_Sizes(m_face, m_options.pixelWidth, m_options.pixelHeight);

  if (error)
    throw std::runtime_error("Failed to set font size");

  const FT_Size_Metrics &metrics = m_face->size->metrics;

  const int ascender =
      std::max(0, static_cast<int>((metrics.ascender + 63) / 64));

  const int lineHeight =
      std::max({1, ascender, static_cast<int>((metrics.height + 63) / 64)});

  const FT_Pos maxWidth26 = static_cast<FT_Pos>(m_options.maxWidth) * 64;

  const std::vector<uint32_t> codepoints = Utf8Decoder(m_text);

  std::vector<GlyphBitmap> glyphs;

  // Current pen position.
  FT_Pos penX = 0;

  // Previous glyph index.
  FT_UInt previousGlyph = 0;

  // Current line index.
  int line = 0;

  // Maximum line width.
  FT_Pos maxLineWidth = 0;

  for (uint32_t codepoint : codepoints) {

    // Handle newline.
    if (codepoint == '\n') {
      maxLineWidth = std::max(maxLineWidth, penX);

      ++line;
      penX = 0;
      previousGlyph = 0;

      continue;
    }

    // Ignore carriage return.
    if (codepoint == '\r')
      continue;

    const FT_UInt glyphIndex = FT_Get_Char_Index(m_face, codepoint);

    // Calculate kerning.
    FT_Vector kerning{};

    if (previousGlyph != 0 && glyphIndex != 0 && FT_HAS_KERNING(m_face)) {

      error = FT_Get_Kerning(m_face, previousGlyph, glyphIndex,
                             FT_KERNING_DEFAULT, &kerning);

      if (error)
        throw std::runtime_error("Failed to get glyph kerning");
    }

    // Load glyph.
    error =
        FT_Load_Glyph(m_face, glyphIndex, FT_LOAD_DEFAULT | FT_LOAD_NO_BITMAP);

    if (error)
      throw std::runtime_error("Failed to load glyph");

    FT_GlyphSlot slot = m_face->glyph;

    // Calculate candidate pen position.
    FT_Pos candidatePen = penX + kerning.x;

    // Handle automatic line wrapping.
    if (penX > 0 && candidatePen + slot->advance.x > maxWidth26) {

      maxLineWidth = std::max(maxLineWidth, penX);

      ++line;

      penX = 0;
      previousGlyph = 0;

      candidatePen = 0;
    }

    // Render glyph bitmap.
    error = FT_Render_Glyph(slot, FT_RENDER_MODE_NORMAL);

    if (error)
      throw std::runtime_error("Failed to render glyph");

    const FT_Bitmap &bitmap = slot->bitmap;

    // Calculate glyph position.
    const int baseline = ascender + (line * lineHeight);

    const int glyphX = ToPixels(candidatePen) + slot->bitmap_left;

    const int glyphY = baseline - slot->bitmap_top;

    // Copy glyph bitmap.
    // FT_GlyphSlot will be overwritten by the next glyph.
    if (bitmap.buffer && bitmap.width > 0 && bitmap.rows > 0) {

      GlyphBitmap result;

      result.x = glyphX;
      result.y = glyphY;

      result.width = bitmap.width;
      result.height = bitmap.rows;

      result.pixels.resize(static_cast<size_t>(bitmap.width) * bitmap.rows);

      for (unsigned int row = 0; row < bitmap.rows; ++row) {

        for (unsigned int col = 0; col < bitmap.width; ++col) {

          result.pixels[row * bitmap.width + col] =
              GetBitmapPixel(bitmap, col, row);
        }
      }

      glyphs.push_back(std::move(result));
    }

    // Advance pen position.
    penX = candidatePen + slot->advance.x;

    previousGlyph = glyphIndex;
  }

  // Include the final line width.
  maxLineWidth = std::max(maxLineWidth, penX);

  // Calculate canvas dimensions.
  const int canvasWidth =
      std::max(1, static_cast<int>((maxLineWidth + 63) / 64));

  const int canvasHeight = (line + 1) * lineHeight;

  // Initialize canvas with background color.
  std::vector<Color> canvas(static_cast<size_t>(canvasWidth) * canvasHeight,
                            m_options.background);

  // Draw glyphs onto canvas.
  for (const auto &glyph : glyphs) {

    for (unsigned int gy = 0; gy < glyph.height; ++gy) {

      for (unsigned int gx = 0; gx < glyph.width; ++gx) {

        const int dx = glyph.x + gx;
        const int dy = glyph.y + gy;

        // Check canvas boundaries.
        if (dx < 0 || dy < 0 || dx >= canvasWidth || dy >= canvasHeight) {
          continue;
        }

        const uint8_t alpha = glyph.pixels[gy * glyph.width + gx];

        if (alpha == 0)
          continue;

        Color &destination = canvas[static_cast<size_t>(dy) * canvasWidth + dx];

        // Alpha blending.
        destination.r = Blend(destination.r, m_options.foreground.r, alpha);

        destination.g = Blend(destination.g, m_options.foreground.g, alpha);

        destination.b = Blend(destination.b, m_options.foreground.b, alpha);
      }
    }
  }

  RasterizedCanvas result;

  result.ascent = ascender;
  result.width = canvasWidth;
  result.height = canvasHeight;
  result.pixels = std::move(canvas);

  return result;
}

LayoutMetrics FontManager::Measure() {
  const FT_Error error =
      FT_Set_Pixel_Sizes(m_face, m_options.pixelWidth, m_options.pixelHeight);

  if (error) {
    throw std::runtime_error("Failed to set font size");
  }

  const FT_Size_Metrics &metrics = m_face->size->metrics;

  const int ascent =
      std::max(0, static_cast<int>((metrics.ascender + 63) / 64));

  const int lineHeight =
      std::max({1, ascent, static_cast<int>((metrics.height + 63) / 64)});

  const FT_Pos maxWidth26 = static_cast<FT_Pos>(m_options.maxWidth) * 64;
  const std::vector<uint32_t> codepoints = Utf8Decoder(m_text);

  FT_Pos penX = 0;
  FT_Pos maxLineWidth = 0;
  FT_UInt previousGlyph = 0;
  int lineCount = 1;

  for (uint32_t codepoint : codepoints) {
    if (codepoint == '\n') {
      maxLineWidth = std::max(maxLineWidth, penX);
      penX = 0;
      previousGlyph = 0;
      ++lineCount;
      continue;
    }

    if (codepoint == '\r') {
      continue;
    }

    const FT_UInt glyphIndex = FT_Get_Char_Index(m_face, codepoint);

    FT_Vector kerning{};

    if (previousGlyph != 0 && glyphIndex != 0 && FT_HAS_KERNING(m_face)) {
      const FT_Error kerningError = FT_Get_Kerning(
          m_face, previousGlyph, glyphIndex, FT_KERNING_DEFAULT, &kerning);

      if (kerningError) {
        throw std::runtime_error("Failed to get glyph kerning");
      }
    }

    const FT_Error glyphError =
        FT_Load_Glyph(m_face, glyphIndex, FT_LOAD_DEFAULT | FT_LOAD_NO_BITMAP);

    if (glyphError) {
      throw std::runtime_error("Failed to load glyph");
    }

    const FT_GlyphSlot slot = m_face->glyph;
    FT_Pos candidatePen = penX + kerning.x;

    if (penX > 0 && candidatePen + slot->advance.x > maxWidth26) {
      maxLineWidth = std::max(maxLineWidth, penX);
      ++lineCount;
      penX = 0;
      previousGlyph = 0;
      candidatePen = 0;
    }

    penX = candidatePen + slot->advance.x;
    previousGlyph = glyphIndex;
  }

  maxLineWidth = std::max(maxLineWidth, penX);

  const int width = std::max(1, static_cast<int>((maxLineWidth + 63) / 64));
  const int height = lineCount * lineHeight;
  const int descent = height - ascent;

  return LayoutMetrics{width, height, ascent, descent};
}
} // namespace NovaUI
