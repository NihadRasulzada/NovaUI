#include "novaui/Text.hpp"
#include <X11/X.h>
#include <X11/Xlib.h>
#include <cstddef>
#include <cstdint>
#include <freetype/ftimage.h>
#include <freetype/fttypes.h>
#include <ft2build.h>
#include <string>
#include <utility>
#include <vector>
#include FT_FREETYPE_H
#include FT_SYNTHESIS_H

namespace NovaUI {

TextNode::TextNode(std::string text) : m_text(text) {}

void TextNode::Render(Display *display, Window window, GC gc) {
  TextOptions options;

  // --------------------------------------------------
  // Font initialization
  // --------------------------------------------------

  // Font faylının diskdə yerləşdiyi yolu müəyyən edirik.
  const std::string font_path = "assets/fonts/Roboto-Regular.ttf";

  // FreeType kitabxanasının əsas obyektidir.
  // Font fayllarını oxumaq və glyph-lərlə işləmək üçün istifadə olunur.
  FT_Library library = nullptr;

  // Yüklənmiş font faylını təmsil edir.
  // Font haqqında məlumatlar və glyph-lər bu obyekt vasitəsilə əldə edilir.
  FT_Face face = nullptr;

  // FreeType kitabxanasını initialize edirik.
  // Bu əməliyyat uğursuz olarsa, font əməliyyatlarına davam edə bilmərik.
  if (FT_Init_FreeType(&library))
    throw std::runtime_error("Failed to initialize FreeType");

  // Font faylını yükləyərək FT_Face obyekti yaradırıq.
  // 0 — font faylındakı ilk face/index deməkdir.
  if (FT_New_Face(library, font_path.c_str(), 0, &face)) {
    // Font yüklənə bilmədiyi üçün əvvəlcə initialize edilmiş
    // FreeType resursunu azad edirik.
    FT_Done_FreeType(library);

    throw std::runtime_error("Failed to load font: " + font_path);
  }

  // --------------------------------------------------
  // sizing and metrics
  // --------------------------------------------------

  // Fontun ölçüsünü piksel əsasında müəyyən edirik.
  // 0 — üfüqi ölçünü ayrıca təyin etməmək deməkdir.
  // m_font_size — fontun istədiyimiz şaquli piksel ölçüsüdür.
  FT_Error error =
      FT_Set_Pixel_Sizes(face, options.pixelWidth, options.pixelHeight);

  if (error)
    throw std::runtime_error("Failed to set font size");

  // Seçilmiş font ölçüsünə uyğun ümumi font metriklərini əldə edirik.
  // Bu məlumatlar ayrı-ayrı glyph-lərə deyil, fontun sətir quruluşuna aiddir.
  const FT_Size_Metrics &metrics = face->size->metrics;

  // Ascender baseline-dan yuxarıya doğru olan məsafəni bildirir.
  // FreeType bu dəyəri 26.6 fixed-point formatında saxlayır.
  // 64-ə bölməklə piksel vahidinə çeviririk.
  const int ascender = (metrics.ascender + 63) / 64;

  // Fontun tövsiyə olunan sətir hündürlüyünü əldə edirik.
  // Buraya ascender və descender ilə sətirlərarası əlavə məsafə daxildir.
  int lineHeight = (metrics.height + 63) / 64;

  // Bəzi fontlarda height dəyəri etibarlı olmaya bilər.
  // Belə halda font ölçüsünü alternativ sətir hündürlüyü kimi istifadə edirik.
  if (lineHeight <= 0) {
    lineHeight = options.pixelHeight;
  }

  // --------------------------------------------------
  // UTF-8 decoding
  // --------------------------------------------------

  // UTF-8 mətnindəki baytları Unicode codepoint-lərə çevirəcəyik.
  // UTF-8-də bir Unicode simvolu 1, 2, 3 və ya 4 bayt ola bilər.
  std::vector<uint32_t> result;

  for (size_t i = 0; i < m_text.size();) {
    // Cari UTF-8 baytını unsigned 8-bit integer kimi oxuyuruq.
    // uint8_t istifadə etməyimizin səbəbi baytın bit əməliyyatlarını
    // mənfi qiymətlər olmadan həyata keçirməkdir.
    uint8_t c = static_cast<uint8_t>(m_text[i]);

    // Hazırda oxuduğumuz UTF-8 ardıcıllığından Unicode codepoint yaradacağıq.
    uint32_t codepoint = 0;

    // UTF-8 ardıcıllığının minimum etibarlı codepoint dəyərini saxlayır.
    // Bu, overlong encoding hallarını aşkar etmək üçün istifadə olunur.
    uint32_t minimum = 0;

    // Cari Unicode simvolunun UTF-8 formatında neçə baytdan
    // ibarət olduğunu müəyyən edəcəyik.
    size_t length = 0;

    // 0xxxxxxx — 1 baytlıq UTF-8 ardıcıllığıdır.
    // ASCII simvolları bu formata daxildir.
    if (c <= 0x7F) {
      codepoint = c;
      length = 1;

      // 110xxxxx 10xxxxxx — 2 baytlıq UTF-8 ardıcıllığıdır.
    } else if ((c & 0xE0) == 0xC0) {
      codepoint = c & 0x1F;
      minimum = 0x80;
      length = 2;

      // 1110xxxx 10xxxxxx 10xxxxxx — 3 baytlıq UTF-8 ardıcıllığıdır.
    } else if ((c & 0xF0) == 0xE0) {
      codepoint = c & 0x0F;
      minimum = 0x800;
      length = 3;

      // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx — 4 baytlıq UTF-8 ardıcıllığıdır.
    } else if ((c & 0xF8) == 0xF0) {
      codepoint = c & 0x07;
      minimum = 0x10000;
      length = 4;

      // UTF-8 başlanğıc baytının bit quruluşu heç bir formata uyğun gəlmir.
      // Əvəzləyici simvol (U+FFFD) əlavə edib bir bayt irəliləyirik.
    } else {
      result.push_back(0xFFFD);
      ++i;
      continue;
    }

    // Cari baytdan başlayaraq simvolun bütün baytlarının
    // m_text daxilində mövcud olub-olmadığını yoxlayırıq.
    bool valid = i + length <= m_text.size();

    if (valid) {
      // Birinci baytdan sonrakı baytları oxuyuruq.
      // UTF-8-də continuation byte həmişə 10xxxxxx formasında olur.
      for (size_t j = 1; j < length; ++j) {
        uint8_t next = static_cast<uint8_t>(m_text[i + j]);

        // Oxunan bayt continuation byte deyilsə,
        // UTF-8 ardıcıllığı düzgün formalaşmayıb.
        if ((next & 0xC0) != 0x80) {
          valid = false;
          break;
        }

        // Növbəti 6 bitlik məlumatı mövcud codepoint-ə əlavə edirik.
        // Əvvəlki məlumatı 6 bit sola sürüşdürərək yeni bayta yer açırıq.
        codepoint = (codepoint << 6) | (next & 0x3F);
      }
    }

    // UTF-8 ardıcıllığının əlavə etibarlılıq yoxlamaları:
    // 1. Ardıcıllıq düzgün qurulmalıdır.
    // 2. Codepoint öz formatının minimum dəyərindən kiçik olmamalıdır.
    // 3. Unicode maksimum həddini (U+10FFFF) keçməməlidir.
    // 4. UTF-16 surrogate aralığında (U+D800–U+DFFF) olmamalıdır.
    if (!valid || codepoint < minimum || codepoint > 0x10FFFF ||
        (codepoint >= 0xD800 && codepoint <= 0xDFFF)) {

      // Etibarsız UTF-8 ardıcıllığını Unicode replacement character
      // ilə əvəz edirik.
      result.push_back(0xFFFD);

      // Etibarsız ardıcıllıqla qarşılaşdığımız üçün bir bayt irəliləyirik.
      ++i;
      continue;
    }

    // Düzgün decode edilmiş Unicode codepoint-i nəticə vector-una əlavə edirik.
    result.push_back(codepoint);

    // Cari Unicode simvolunun bütün baytlarını keçirik.
    i += length;
  }

  // Decode edilmiş Unicode codepoint-ləri əsas codepoints vector-una köçürürük.
  std::vector<uint32_t> codepoints = std::move(result);

  // Mətn daxilindəki bütün glyph bitmap-lərini saxlayacaq container.
  std::vector<GlyphBitmap> glyphs;

  // Mətnin cari üfüqi yazılma mövqeyini (pen position) saxlayır.
  // FreeType koordinat formatından istifadə edir.
  FT_Pos penX = 0;

  // Əvvəlki glyph-in font daxilindəki ID-sini saxlayır.
  // Növbəti glyph ilə kerning hesablanarkən istifadə ediləcək.
  FT_UInt previousGlyph = 0;

  // Mətnin hazırda hansı sətrində olduğumuzu saxlayır.
  // İlk sətir 0-dan başlayır.
  int line = 0;

  // --------------------------------------------------
  // Glyph loading and layout
  // --------------------------------------------------

  // UTF-8-dən əldə etdiyimiz Unicode codepoint-ləri
  // bir-bir font daxilindəki glyph-lərə çevirəcəyik.
  for (uint32_t codepoint : codepoints) {

    // Newline ilə qarşılaşdıqda növbəti sətrə keçirik.
    if (codepoint == '\n') {
      ++line;

      // Yeni sətir başladığı üçün üfüqi yazılma mövqeyini sıfırlayırıq.
      penX = 0;

      // Yeni sətirdə əvvəlki sətrin sonuncu glyph-i ilə
      // kerning hesablanmamalıdır.
      previousGlyph = 0;

      // Newline simvolunun özü render edilmədiyi üçün
      // cari iterasiyanın qalan hissəsini ötürürük.
      continue;
    }

    // Carriage Return simvolunu render etmirik.
    // Windows CRLF sətir sonlarında yeni sətrə keçidi '\n' həyata keçirir.
    if (codepoint == '\r') {
      continue;
    }

    // Unicode codepoint əsasında cari font daxilində uyğun Glyph ID-ni tapırıq.
    // Unicode codepoint və Glyph ID fərqli anlayışlardır.
    FT_UInt glyphIndex = FT_Get_Char_Index(face, codepoint);

    // Əvvəlki və cari glyph arasındakı məsafə düzəlişini saxlayacaq vektor.
    // x üfüqi, y isə şaquli kerning düzəlişidir.
    FT_Vector kerning{};

    // Əvvəlki və cari glyph mövcuddursa və font kerning dəstəkləyirsə,
    // onların arasındakı məsafə düzəlişini hesablayırıq.
    if (previousGlyph != 0 && glyphIndex != 0 && FT_HAS_KERNING(face))
      FT_Get_Kerning(face, previousGlyph, glyphIndex, FT_KERNING_DEFAULT,
                     &kerning);

    // Cari Glyph ID-yə uyğun glyph məlumatlarını FreeType vasitəsilə
    // yükləyirik. FT_LOAD_DEFAULT standart loading parametrlərini tətbiq edir.
    // FT_LOAD_NO_BITMAP hazır bitmap əvəzinə outline məlumatlarının
    // yüklənməsini tələb edir.
    error =
        FT_Load_Glyph(face, glyphIndex, FT_LOAD_DEFAULT | FT_LOAD_NO_BITMAP);

    // Glyph yüklənməsi uğursuz olarsa, cari simvolu ötürürük.
    if (error)
      continue;

    // FreeType-in yüklədiyi glyph məlumatlarını saxlayan GlyphSlot-a
    // giriş əldə edirik.
    // Bu slot bitmap, metrics, advance və bearing kimi məlumatları saxlayır.
    FT_GlyphSlot slot = face->glyph;

    // İstəyə bağlı olaraq glyph-in görünüşünü qalınlaşdırmaq olar.
    // FT_GlyphSlot_Embolden outline məlumatını dəyişdirir.
    //
    if (options.bold) {
      FT_GlyphSlot_Embolden(slot);
    }
    //
    // İstəyə bağlı olaraq glyph-ə italic görünüş vermək olar.
    // FT_GlyphSlot_Oblique outline məlumatını maililəşdirir.
    //
    if (options.italic) {
      FT_GlyphSlot_Oblique(slot);
    }

    // Yüklənmiş glyph-in outline məlumatlarını bitmap-ə çeviririk.
    // FT_RENDER_MODE_NORMAL grayscale antialiasing tətbiq edir.
    // Nəticədə slot->bitmap daxilində piksel məlumatları yaranır.
    error = FT_Render_Glyph(slot, FT_RENDER_MODE_NORMAL);

    // Rasterization uğursuz olarsa, cari glyph-i ötürürük.
    if (error)
      continue;
  }
  // --------------------------------------------------
  // Resource cleanup
  // --------------------------------------------------

  // Yüklənmiş font face resursunu azad edirik.
  if (face)
    FT_Done_Face(face);

  // FreeType kitabxanasının resurslarını azad edirik.
  if (library)
    FT_Done_FreeType(library);
}

Rect TextNode::Layout(Display *display, GC gc) {
  XFontStruct *font = XQueryFont(display, XGContextFromGC(gc));

  if (!font)
    throw std::runtime_error("Failed to query font.");

  int textWidth =
      XTextWidth(font, m_text.c_str(), static_cast<int>(m_text.size()));

  Rect rect{textWidth, font->ascent, font->descent};

  XFreeFontInfo(nullptr, font, 1);

  return rect;
}
} // namespace NovaUI
