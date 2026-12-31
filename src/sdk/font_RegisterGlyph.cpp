// nn::font: registers the characters of a text box in the texture cache of its font.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font_scalable.h"
namespace nn { namespace util { int PickOutCharacterFromUtf8String(char* out, const char** text); int ConvertCharacterUtf8ToUtf32(u32* out, const char* in); } }
namespace nn { namespace ui2d {
class TextBox {                                                            // here only what this file needs
public:
    const font::Font* GetFont() const;                                     // 0x1172a00
    u8 pane[0xd8]; void* text; u8 pe0[0x32]; u16 textLength; u8 p114[3]; bool isUtf8;       // 0xd8, 0x112, 0x117
};
} }
namespace nn { namespace font {
// 0x111eab0 _ZN2nn4font8FindFontEPKNS0_4FontEj
const Font* FindFont(const Font* font, u32 code) {
    if (const ScalableFont* scalable = DynamicCast<const ScalableFont>(font)) return scalable->IsGlyphExistent(code) ? scalable : nullptr;
    if (const ResFont* resource = DynamicCast<const ResFont>(font)) return resource->HasGlyph(code) ? resource : nullptr;
    if (const PairFont* pair = DynamicCast<const PairFont>(font)) { const Font* found = FindFont(pair->first, code); if (found != nullptr) return found; return FindFont(pair->second, code); }
    return nullptr;
}
// 0x111e990 _ZN2nn4font13RegisterGlyphEPKNS0_4FontEji
bool RegisterGlyph(const Font* font, u32 code, int lockGroup) {
    if (code < 0x20) return false;
    font = FindFont(font, code); if (font == nullptr) return false;
    const ScalableFont* scalable = DynamicCast<const ScalableFont>(font); if (scalable == nullptr) return false;
    return scalable->RegisterGlyph(code, lockGroup);
}
static inline u32 ReadUtf8(const char** text) { char character[4] = {}; util::PickOutCharacterFromUtf8String(character, text); u32 code = 0; util::ConvertCharacterUtf8ToUtf32(&code, character); return code; }
static inline int RegisterCharacter(const ui2d::TextBox* box, u32 code, int lockGroup) { return RegisterGlyph(box->GetFont(), code, lockGroup) ? 1 : 0; }
// 0x111ed80 _ZN2nn4font14RegisterGlyphsEPKNS_4ui2d7TextBoxEi
int RegisterGlyphs(const ui2d::TextBox* box, int lockGroup) {
    int count = 0;
    if (box->isUtf8) {
        const char* text = static_cast<const char*>(box->text); if (text == nullptr) return 0;
        const u32 length = box->textLength; if (length == 0) return 0; const char* end = text + length;
        while (text < end) { const u32 code = ReadUtf8(&text); count += RegisterCharacter(box, code, lockGroup); }
    } else {
        const u16* text = static_cast<const u16*>(box->text); if (text == nullptr) return 0;
        const u32 length = box->textLength;
        for (u32 i = 0; i < length; ++i) count += RegisterCharacter(box, text[i], lockGroup);
    }
    return count;
}
} }
