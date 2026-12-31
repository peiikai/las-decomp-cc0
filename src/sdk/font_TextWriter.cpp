// nn::font: the text writer: measures and prints a string, line after line.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font_text.h"
namespace nn { namespace font {
static const float NoLimit = 3.4028234663852886e+38f;
template <class T> static inline const T& Min(const T& a, const T& b) { return b < a ? b : a; }
template <class T> static inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }
static inline float GetLineValue(int line, int count, const float* values) { return line < count ? values[line] : 0.0f; }
template <class Char> inline TextWriter<Char>::~TextWriter() {}
// 0x1124d60 _ZN2nn4font11IsPrintableEj
bool IsPrintable(u32 code) {
    if ((code & 0xffffff00) == 0x2000) { switch (code) { case 0x200b: case 0x200e: case 0x200f: case 0x202a: case 0x202b: case 0x202c: case 0x202d: case 0x202e: case 0x2060: return false; } if (code >= 0x2066 && code <= 0x2069) return false; }
    return true;
}
template <class Char> inline void TextWriter<Char>::CalculateRectImpl(Rectangle* out, const Char* text, int length) {
        const Char* p = text; const Char* end = text + length; int remaining = length; *out = Rectangle(); SetCursor(0.0f, 0.0f);
        do { Rectangle rect; CalculateLineRectImpl(&rect, &p, remaining); remaining = end - p; out->left = rect.left < out->left ? rect.left : out->left; out->top = rect.top < out->top ? rect.top : out->top; out->right = out->right < rect.right ? rect.right : out->right; out->bottom = out->bottom < rect.bottom ? rect.bottom : out->bottom; } while (remaining > 0);
    }
template <class Char> void TextWriter<Char>::CalculateStringRect(Rectangle* out, const Char* text, int length) const {
    if (text == nullptr) { *out = Rectangle(); return; }
    TextWriter writer(*this); const Char* end = text + length; processor->BeginCalculateRectWhole(this, text, end); writer.CalculateRectImpl(out, text, length); processor->EndCalculateRectWhole(this, text, end);
}
template <class Char> bool TextWriter<Char>::CalculateLineRectImpl(Rectangle* out, const Char** text, int length) {
    const bool isKerningOff = isWidthFixed && isKerningIgnored; const Char* begin = *text; const Char* end = begin + length; const float limit = widthLimit;
    PrintContext<Char> context(this, begin, end, 0.0f, 0.0f, scaleX, scaleY); float x = 0.0f; bool isSpaceNeeded = false, isOver = false; const char* breakPosition = nullptr;
    CharStrmReader reader = font->GetCharStrmReader(static_cast<Char>(0)); const float height = context.writer->GetFontHeight();
    out->left = 0.0f; out->right = 0.0f; out->top = Min(0.0f, height); out->bottom = Max(0.0f, height);
    reader.position = reinterpret_cast<const char*>(begin); processor->BeginCalculateRect(&context);
    u32 code = (reader.*reader.read)();
    while (reinterpret_cast<const Char*>(reader.position) <= end) {
        if (code < 0x20) {
            if (code == '\n' && !isLineFeedKept) { if (!isKerningOff) x += font->GetKerningSize(context.previousCode, 0) * scaleX; context.previousCode = 0; }
            Rectangle rect(x, 0.0f, 0.0f, 0.0f); context.text = reinterpret_cast<const Char*>(reader.position); context.flags = isSpaceNeeded ? 0 : 1; cursorX = x;
            const bool isBreakable = limit < NoLimit && code != '\n'; if (breakPosition != nullptr && isBreakable) {
                PrintContext<Char> context2 = context; TextWriter writer(*this); Rectangle rect2; context2.writer = &writer; processor->CalculateRect(&rect2, &context2, code);
                if (rect2.GetWidth() > 0.0f && writer.cursorX - context.xOrigin > widthLimit) { isOver = true; code = '\n'; reader.position = breakPosition; continue; }
            }
            const typename TagProcessorBase<Char>::Operation operation = processor->CalculateRect(&rect, &context, code);
            if (code == '\n' && isLineHeightIncluded) { if (cursorY < out->bottom) cursorY = out->bottom; }
            reader.position = reinterpret_cast<const char*>(context.text);
            out->left = rect.left < out->left ? rect.left : out->left; out->top = rect.top < out->top ? rect.top : out->top; out->right = out->right < rect.right ? rect.right : out->right; out->bottom = out->bottom < rect.bottom ? rect.bottom : out->bottom;
            x = cursorX;
            if (operation == TagProcessorBase<Char>::Operation_NoCharSpace) isSpaceNeeded = false;
            else if (operation == TagProcessorBase<Char>::Operation_CharSpace) isSpaceNeeded = true;
            else if (operation == TagProcessorBase<Char>::Operation_NextLine) break;
            else if (operation == TagProcessorBase<Char>::Operation_EndPrint) { *text += length; return false; }
        } else if (IsPrintable(code)) {
            float cursor = x; if (isSpaceNeeded) cursor += charSpace; cursor += isWidthFixed ? fixedWidth : font->GetCharWidth(code) * scaleX;
            float kerning = 0.0f; if (!isKerningOff) { cursor += font->GetKerningSize(context.previousCode, code) * scaleX; kerning = font->GetKerningSize(code, 0) * scaleX; } cursor += kerning;
            if (limit < NoLimit && breakPosition != nullptr && cursor + f48 > widthLimit) { isOver = true; code = '\n'; reader.position = breakPosition; continue; }
            x = cursor; out->left = Min(out->left, x); out->right = Max(out->right, x);
            if (isLineHeightIncluded) { const float y = GetCursorY(); out->top = Min(out->top, y); out->bottom = Max(out->bottom, y + processor->GetLineHeight(this)); }
            x = cursor - kerning; context.previousCode = code; isSpaceNeeded = true;
        }
        if (limit < NoLimit) breakPosition = reader.position;
        code = (reader.*reader.read)();
    }
    if (!isKerningOff) x += font->GetKerningSize(context.previousCode, 0) * scaleX;
    out->left = x < out->left ? x : out->left; out->right = out->right < x ? x : out->right; *text = reinterpret_cast<const Char*>(reader.position); processor->EndCalculateRect(&context); return isOver;
}
template <class Char> float TextWriter<Char>::Print(const Char* text, int length) { TextWriter writer(*this); const float width = writer.PrintImpl(text, length, 0, nullptr, nullptr); SetCursor(writer.cursorX, writer.cursorY); return width; }
template <class Char> float TextWriter<Char>::Print(const Char* text, int length, int lineCount, const float* lineOffsets, const float* lineWidths) { TextWriter writer(*this); const float width = writer.PrintImpl(text, length, lineCount, lineOffsets, lineWidths); SetCursor(writer.cursorX, writer.cursorY); return width; }
template <class Char> float TextWriter<Char>::PrintImpl(const Char* text, int length, int lineCount, const float* lineOffsets, const float* lineWidths) {
    const bool isKerningOff = isWidthFixed && isKerningIgnored; float xOrigin = cursorX; const float originalY = cursorY; float yOrigin = originalY; const float limit = widthLimit; const Char* end = text + length;
    processor->BeginPrintWhole(this, text, end); float textWidth = AdjustCursor(&xOrigin, &yOrigin, text, length); const float adjustedY = cursorY;
    PrintContext<Char> context(this, text, end, xOrigin, yOrigin, scaleX, scaleY); if (lineCount != 0) cursorX = GetLineValue(0, lineCount, lineOffsets);
    const char* breakPosition = reinterpret_cast<const char*>(text); const char* linePosition = reinterpret_cast<const char*>(text); bool isSpaceNeeded = false; int line = 0; float x = 0.0f;
    CharStrmReader reader = font->GetCharStrmReader(static_cast<Char>(0)); reader.position = reinterpret_cast<const char*>(text); processor->BeginPrint(&context);
    u32 code = (reader.*reader.read)();
    while (reinterpret_cast<const Char*>(reader.position) - text <= length) {
        if (code < 0x20) {
            context.text = reinterpret_cast<const Char*>(reader.position); context.flags = isSpaceNeeded ? 0 : 1;
            const bool isFirst = ((line >= lineCount) & (breakPosition == linePosition)); const bool isFixed = isFirst || (!(limit < NoLimit) || code == '\n'); if (!isFixed) {
                PrintContext<Char> context2 = context; TextWriter writer(*this); Rectangle rect; context2.writer = &writer; processor->CalculateRect(&rect, &context2, code);
                if (rect.GetWidth() > 0.0f && writer.cursorX - context.xOrigin > widthLimit + GetLineValue(line, lineCount, lineWidths)) { code = '\n'; context.previousCode = 0; reader.position = breakPosition; continue; }
            }
            const typename TagProcessorBase<Char>::Operation operation = processor->Process(code, &context); const float after = cursorX, origin = xOrigin;
            if (code == '\n' && !isLineFeedKept) {
                context.previousCode = 0;
                if (isLineHeightIncluded) { const float y = cursorY; const Char* p = reinterpret_cast<const Char*>(reader.position); const float height = CalculateLineHeight(p, length - static_cast<int>(p - text)); cursorY = y + (height - processor->GetLineHeight(this)); }
            }
            if (operation == TagProcessorBase<Char>::Operation_NoCharSpace) isSpaceNeeded = false;
            else if (operation == TagProcessorBase<Char>::Operation_CharSpace) isSpaceNeeded = true;
            else if (operation == TagProcessorBase<Char>::Operation_NextLine) {
                ++line; isSpaceNeeded = false; {
                const float offset = GetLineValue(line, lineCount, lineOffsets);
switch (drawFlags & Align_Mask) { case Align_Center: { const Char* p = context.text; const float width = CalculateLineWidth(p, length - static_cast<int>(p - text)); const float left = (isCeilingCentered ? __builtin_ceilf(textWidth * 0.5f) : textWidth * 0.5f) - (isCeilingCentered ? __builtin_ceilf(width * 0.5f) : width * 0.5f); cursorX = offset + (context.xOrigin + left); break; } case Align_Right: { const Char* p = context.text; const float width = CalculateLineWidth(p, length - static_cast<int>(p - text)); const float left = textWidth - width; cursorX = offset + (context.xOrigin + left); break; } default: { const float width = cursorX - context.xOrigin; textWidth = Max(textWidth, width); cursorX = offset + context.xOrigin; break; } }
                }
                if (limit < NoLimit) linePosition = reader.position;
            } else if (operation == TagProcessorBase<Char>::Operation_EndPrint) break;
            x = after - origin; reader.position = reinterpret_cast<const char*>(context.text);
        } else if (IsPrintable(code)) {
            const float y = cursorY; float kerning = 0.0f; if (!isKerningOff) kerning = font->GetKerningSize(context.previousCode, code) * scaleX;
            Glyph glyph; font->GetGlyph(&glyph, code); if (glyph.height > glyph.sheetHeight) { code = (reader.*reader.read)(); continue; }
            float cursor = x; if (isSpaceNeeded) cursor += charSpace; cursor += isWidthFixed ? fixedWidth : glyph.advance * scaleX; cursor += kerning;
            float nextKerning = 0.0f; if (!isKerningOff) nextKerning = font->GetKerningSize(code, 0) * scaleX; cursor += nextKerning;
            const bool isWhole = !(limit < NoLimit) || ((line >= lineCount) & (breakPosition == linePosition)); if (!isWhole && cursor > widthLimit + GetLineValue(line, lineCount, lineWidths)) { code = '\n'; context.previousCode = 0; reader.position = breakPosition; continue; }
            if (isSpaceNeeded) cursorX += charSpace;
            x = cursor - nextKerning; cursorX += kerning; cursorY += -(font->GetBaselinePos() + static_cast<s16>(glyph.baseline)) * scaleY; CharWriter::Print(glyph); cursorY = y; context.previousCode = code; isSpaceNeeded = true;
        }
        if (limit < NoLimit) breakPosition = reader.position;
        code = (reader.*reader.read)();
    }
    if (!isKerningOff) cursorX += font->GetKerningSize(context.previousCode, 0) * scaleX;
    const float width = cursorX - context.xOrigin; textWidth = textWidth < width ? width : textWidth;
    if ((drawFlags & Vertical_Mask) == Vertical_Middle || (drawFlags & Vertical_Mask) == Vertical_Bottom) cursorY = originalY; else cursorY = originalY - adjustedY + cursorY;
    processor->EndPrint(&context); processor->EndPrintWhole(this, text, end); return textWidth;
}
template <class Char> float TextWriter<Char>::AdjustCursor(float* x, float* y, const Char* text, int length) {
    float textWidth = 0.0f, textHeight = 0.0f;
    if ((drawFlags & (Vertical_Mask | Origin_Mask | Align_Mask)) != 0 && (drawFlags & (Vertical_Mask | Origin_Mask | Align_Mask)) != Vertical_Baseline) {
        Rectangle rect; if (text != nullptr) { TextWriter writer(*this); writer.CalculateRectImpl(&rect, text, length); } textWidth = rect.GetWidth(); textHeight = rect.GetHeight();
    }
    if ((drawFlags & Origin_Mask) == Origin_Center) *x -= AdjustCenter(textWidth); else if ((drawFlags & Origin_Mask) == Origin_Right) *x -= textWidth;
    if ((drawFlags & Vertical_Mask) == Vertical_Middle) *y -= AdjustCenter(textHeight); else if ((drawFlags & Vertical_Mask) == Vertical_Bottom) *y -= textHeight;
    if (isLineHeightIncluded) { const float top = *y; const float height = CalculateLineHeight(text, length); *y = top + (height - processor->GetLineHeight(this)); }
    switch (drawFlags & Align_Mask) {
    case Align_Center: { const float width = CalculateLineWidth(text, length); const float left = isCeilingCentered ? __builtin_ceilf(textWidth * 0.5f) : textWidth * 0.5f, half = isCeilingCentered ? __builtin_ceilf(width * 0.5f) : width * 0.5f; const float offset = left - half; cursorX = *x + offset; break; }
    case Align_Right: { const float width = CalculateLineWidth(text, length); cursorX = textWidth - width + *x; break; }
    default: cursorX = *x; break;
    }
    if ((drawFlags & Vertical_Mask) == Vertical_Baseline) cursorY = *y; else cursorY = *y + GetFontAscent();
    return textWidth;
}
// 0x1123b50 _ZNK2nn4font10TextWriterIcE19CalculateStringRectEPNS0_9RectangleEPKci
template void TextWriter<char>::CalculateStringRect(Rectangle*, const char*, int) const;
// OPEN 0x1123c90 _ZN2nn4font10TextWriterIcE21CalculateLineRectImplEPNS0_9RectangleEPPKci: 16 instructions, the place of the break in x24 instead of x27 and one instruction more
template bool TextWriter<char>::CalculateLineRectImpl(Rectangle*, const char**, int);
// 0x1124350 _ZN2nn4font10TextWriterIcE5PrintEPKci
template float TextWriter<char>::Print(const char*, int);
// 0x11243e0 _ZN2nn4font10TextWriterIcE5PrintEPKciiPKfS6_
template float TextWriter<char>::Print(const char*, int, int, const float*, const float*);
// 0x1124470 _ZN2nn4font10TextWriterIcE9PrintImplEPKciiPKfS6_
template float TextWriter<char>::PrintImpl(const char*, int, int, const float*, const float*);
// 0x1124dc0 _ZN2nn4font10TextWriterIcE12AdjustCursorEPfS3_PKci
template float TextWriter<char>::AdjustCursor(float*, float*, const char*, int);
// 0x1125360 _ZNK2nn4font10TextWriterItE19CalculateStringRectEPNS0_9RectangleEPKti
template void TextWriter<u16>::CalculateStringRect(Rectangle*, const u16*, int) const;
// OPEN 0x11254b0 _ZN2nn4font10TextWriterItE21CalculateLineRectImplEPNS0_9RectangleEPPKti: 21 words, the test of the end compares (position, end) and not (end, position); the place of the break in x25 instead of x24
template bool TextWriter<u16>::CalculateLineRectImpl(Rectangle*, const u16**, int);
// 0x1125b80 _ZN2nn4font10TextWriterItE5PrintEPKti
template float TextWriter<u16>::Print(const u16*, int);
// 0x1125c10 _ZN2nn4font10TextWriterItE5PrintEPKtiiPKfS6_
template float TextWriter<u16>::Print(const u16*, int, int, const float*, const float*);
// 0x1125ca0 _ZN2nn4font10TextWriterItE9PrintImplEPKtiiPKfS6_
template float TextWriter<u16>::PrintImpl(const u16*, int, int, const float*, const float*);
// 0x11265b0 _ZN2nn4font10TextWriterItE12AdjustCursorEPfS3_PKti
template float TextWriter<u16>::AdjustCursor(float*, float*, const u16*, int);
} }
