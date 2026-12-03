
#include "novaui/FontResourceManager.hpp"

#include <stdexcept>

namespace NovaUI {

FontResourceManager &FontResourceManager::Instance() {
  static FontResourceManager instance;
  return instance;
}

FontResourceManager::FontResourceManager() {
  if (FT_Init_FreeType(&m_library)) {
    throw std::runtime_error("Failed to initialize FreeType.");
  }
}

FontResourceManager::~FontResourceManager() {
  for (auto &[path, face] : m_faces) {
    if (face) {
      FT_Done_Face(face);
    }
  }

  if (m_library) {
    FT_Done_FreeType(m_library);
  }
}

std::string
FontResourceManager::ResolveFontPath(const std::string &fontFamily) const {
  if (fontFamily == "Roboto") {
    return "assets/fonts/roboto/Roboto-Regular.ttf";
  }

  throw std::invalid_argument("Unsupported font: " + fontFamily);
}

FT_Face FontResourceManager::GetFace(const std::string &fontFamily) {
  const std::string path = ResolveFontPath(fontFamily);

  // Return cached font if already loaded.
  auto it = m_faces.find(path);

  if (it != m_faces.end()) {
    return it->second;
  }

  // Load font only once.
  FT_Face face{};

  if (FT_New_Face(m_library, path.c_str(), 0, &face)) {
    throw std::runtime_error("Failed to load font: " + path);
  }

  m_faces.emplace(path, face);

  return face;
}

} // namespace NovaUI
