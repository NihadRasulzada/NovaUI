#pragma once

#include <ft2build.h>
#include FT_FREETYPE_H

#include <string>
#include <unordered_map>

namespace NovaUI {

class FontResourceManager final {
public:
  static FontResourceManager &Instance();

  ~FontResourceManager();

  FontResourceManager(const FontResourceManager &) = delete;
  FontResourceManager &operator=(const FontResourceManager &) = delete;

  FT_Face GetFace(const std::string &fontFamily);

private:
  FontResourceManager();

  std::string ResolveFontPath(const std::string &fontFamily) const;

private:
  FT_Library m_library{};

  // Loaded fonts are owned by this class.
  std::unordered_map<std::string, FT_Face> m_faces;
};

} // namespace NovaUI
