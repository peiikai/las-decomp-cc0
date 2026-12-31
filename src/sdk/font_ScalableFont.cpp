// nn::font: a font whose glyphs are drawn at run time into a texture.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font_scalable.h"
namespace nn { namespace font {
// 0x111e210 _ZN2nn4font12ScalableFont16SetAlternateCharEj
bool ScalableFont::SetAlternateChar(u32 code) { code = Replace(code); if (kind == 0) return false; if (!cache->IsGlyphExistent(code, face)) return false; alternateCode = code; return true; }
// 0x111e340 _ZNK2nn4font12ScalableFont13GetCharWidthsEj
CharWidths ScalableFont::GetCharWidths(u32 code) const {
    code = Replace(code); const detail::GlyphNode* node = Find(code); CharWidths out;
    if (node == nullptr || node->isNew || node->isNotInFont) {
        if (kind != 2 && cache->IsGlyphExistent(code, face)) { const u8 advance = cache->GetAdvance(code, size, face); out.left = 0; out.glyphWidth = advance; out.charWidth = advance; return out; }
        node = cache->Find(alternateCode, size, face);
    }
    out.left = node->metrics.bearing; out.glyphWidth = node->metrics.rawWidth; out.charWidth = node->metrics.advance; return out;
}
// 0x111e630 _ZNK2nn4font12ScalableFont8HasGlyphEj
bool ScalableFont::HasGlyph(u32 code) const {
    const detail::GlyphNode* node = Find(Replace(code)); if (node == nullptr) return false;
    if (node->isNew || node->isNotInFont) return false;
    if (node->isUsed || node->isDrawn || node->wasUsed || node->isFixed) return true;
    return node->lockBits != 0;
}
// 0x111e6b0 _ZNK2nn4font12ScalableFont14GetKerningSizeEjj
int ScalableFont::GetKerningSize(u32 first, u32 second) const { if (!isKerningEnabled) return 0; second = Replace(second); first = Replace(first); return cache->GetKerning(first, second, size, face); }
// 0x111e420 _ZNK2nn4font12ScalableFont8GetGlyphEPNS0_5GlyphEj
int ScalableFont::GetGlyph(Glyph* out, u32 code) const {
    code = Replace(code); detail::GlyphNode* node = Find(code); u16 advance; int result;
    if (node == nullptr || node->isNew || node->isNotInFont || !(node->isUsed || node->isDrawn || node->wasUsed || node->isFixed || node->lockBits != 0)) {
        const bool isExistent = cache->IsGlyphExistent(code, face); result = isExistent ? 1 : 2;
        if (kind != 2 && isExistent) { advance = cache->GetAdvance(code, size, face); node = FindInAnyGroup(0x20); } else { node = FindInAnyGroup(alternateCode); advance = node->metrics.advance; }
    } else { result = 0; advance = node->metrics.advance; }
    SetGlyph(out, node, advance); return result;
}
// 0x111e7d0 _ZNK2nn4font12ScalableFont17GetAlternateGlyphEPNS0_5GlyphEj
void ScalableFont::GetAlternateGlyph(Glyph* out, u32 code) const {
    code = Replace(code); detail::GlyphNode* node; u16 advance;
    if (kind != 2 && cache->IsGlyphExistent(code, face)) { advance = cache->GetAdvance(code, size, face); node = FindInAnyGroup(0x20); }
    else { node = FindInAnyGroup(alternateCode); advance = node->metrics.advance; }
    SetGlyph(out, node, advance);
}
} }
