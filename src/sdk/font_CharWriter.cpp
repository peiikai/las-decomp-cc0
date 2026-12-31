// nn::font::CharWriter: puts one glyph after another into a string buffer.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font.h"
namespace nn { namespace font {
// 0x111a0d0 _ZN2nn4font10CharWriterC2Ev
CharWriter::CharWriter() : font(nullptr), buffer(nullptr) {
    const Color4u8 white = { { 255, 255, 255, 255 } }; p8 = 0.0f; alpha = 255; italicRatio = 0.0f; fixedWidth = 0.0f; color0 = white; color1 = white; isWidthFixed = false; scaleX = 1.0f; scaleY = 1.0f; cursorX = 0.0f; cursorY = 0.0f; cursorZ = 0.0f;
}
// 0x111a110 _ZN2nn4font10CharWriter11SetFontSizeEff
void CharWriter::SetFontSize(float width, float height) { const float x = width / font->GetWidth(), y = height / font->GetHeight(); scaleX = x; scaleY = y; }
// 0x111a230 _ZN2nn4font10CharWriter5PrintERKNS0_5GlyphE
float CharWriter::Print(const Glyph& glyph) {
    float width, left;
    if (isWidthFixed) { width = fixedWidth; left = (width - glyph.advance * scaleX) * 0.5f + glyph.left * scaleX; }
    else { width = glyph.advance * scaleX; left = glyph.left * scaleX; }
    PrintGlyph(left + cursorX, glyph); cursorX += width; return width;
}
// OPEN 0x111a2e0 _ZN2nn4font10CharWriter10PrintGlyphEfRKNS0_5GlyphE: 45 words, first draft
void CharWriter::PrintGlyph(float x, const Glyph& glyph) {
    float width, height, y, left, top, right, bottom;
    if (font->isBorderAdded) {
        left = (glyph.sheetX - 0.5f) / glyph.sheetWidth; right = (glyph.sheetX + glyph.rawWidth + 0.5f) / glyph.sheetWidth;
        top = (glyph.sheetY - 0.5f) / glyph.sheetHeight; bottom = (glyph.sheetY + glyph.rawHeight + 0.5f) / glyph.sheetHeight;
        width = scaleX * (glyph.width + 1.0f); height = scaleY * (glyph.height + 1.0f); x -= scaleX * 0.5f; y = cursorY - scaleY * 0.5f;
    } else {
        left = static_cast<float>(glyph.sheetX) / glyph.sheetWidth; right = static_cast<float>(glyph.sheetX + glyph.rawWidth) / glyph.sheetWidth;
        top = static_cast<float>(glyph.sheetY) / glyph.sheetHeight; bottom = static_cast<float>(glyph.sheetY + glyph.rawHeight) / glyph.sheetHeight;
        width = scaleX * glyph.width; height = scaleY * glyph.height; y = cursorY;
    }
    const int index = buffer->charCount; if (index >= buffer->charCountMax) return;
    buffer->charCount = index + 1; CharAttribute* c = &buffer->chars[index];
    c->width = width; c->height = height; c->x = x; c->y = y; c->color0 = color0; c->color1 = color1; c->alpha = alpha;
    c->area.x = left; c->area.y = 1.0f - top; c->area.z = right; c->area.w = 1.0f - bottom;
    c->italic = static_cast<s16>(italicRatio * scaleX * font->GetWidth());
    const float fontHeight = font->GetHeight() * scaleY; buffer->SetFontHeight(font->isBorderAdded ? scaleY + fontHeight : fontHeight);
    c->sheetIndex = glyph.sheetIndex; const u64 isInterpolated = font->IsColorBlackWhiteInterpolationEnabled(); c->texture = reinterpret_cast<u64>(glyph.texture) | isInterpolated;
}
} }
