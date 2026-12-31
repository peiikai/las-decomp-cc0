// nn::font: the text writer and the handler of the control characters in a text. Member names after offsets are guesses.
#pragma once
#include "sdk/font.h"
namespace nn { namespace font {
struct Rectangle {
    Rectangle() : left(0.0f), top(0.0f), right(0.0f), bottom(0.0f) {}
    Rectangle(float l, float t, float r, float b) : left(l), top(t), right(r), bottom(b) {}
    void SetLeft(float v) { left = v; } void SetRight(float v) { right = v; } void SetTop(float v) { top = v; } void SetBottom(float v) { bottom = v; }
    void ExtendTop(float v) { top = v < top ? v : top; } void ExtendBottom(float v) { bottom = bottom < v ? v : bottom; }
    float GetWidth() const { return right - left; }
    float GetHeight() const { return bottom - top; }
    void Normalize() {
        const float t = top, b = bottom, l = left, r = right; const float width = r - l; left = width >= 0.0f ? l : r; right = width >= 0.0f ? r : l;
        const float height = b - t; top = height >= 0.0f ? t : b; bottom = height >= 0.0f ? b : t;
    }
    float left, top, right, bottom;
};
template <class Char> class TextWriter;
template <class Char> struct PrintContext {                                // 0x30 bytes
    PrintContext(TextWriter<Char>* w, const Char* begin, const Char* e, float x, float y, float sx, float sy) : writer(w), text(begin), end(e), xOrigin(x), yOrigin(y), scaleX(sx), scaleY(sy), flags(0), previousCode(0) {}
    TextWriter<Char>* writer; const Char* text; const Char* end; float xOrigin, yOrigin, scaleX, scaleY; u32 flags, previousCode;       // 0, 8, 0x10, 0x18, 0x1c, 0x20, 0x24, 0x28: 1 no space before the character, 0x2c
};
template <class Char> class TagProcessorBase {                             // table 0x1c5d8f8 for char
public:
    NN_RUNTIME_TYPEINFO_ROOT();
    enum Operation { Operation_Default, Operation_NoCharSpace, Operation_CharSpace, Operation_NextLine, Operation_EndPrint };
    TagProcessorBase(); virtual ~TagProcessorBase();
    virtual Operation Process(u32 code, PrintContext<Char>* context); virtual Operation CalculateRect(Rectangle* out, PrintContext<Char>* context, u32 code); virtual float GetLineHeight(TextWriter<Char>* writer);       // 0x18, 0x20, 0x28
    virtual void BeginPrint(PrintContext<Char>* context); virtual void EndPrint(PrintContext<Char>* context); virtual void BeginCalculateRect(PrintContext<Char>* context); virtual void EndCalculateRect(PrintContext<Char>* context);     // 0x30 ... 0x48
    virtual void BeginPrintWhole(const TextWriter<Char>* writer, const Char* text, const Char* end); virtual void EndPrintWhole(const TextWriter<Char>* writer, const Char* text, const Char* end); virtual void BeginCalculateRectWhole(const TextWriter<Char>* writer, const Char* text, const Char* end); virtual void EndCalculateRectWhole(const TextWriter<Char>* writer, const Char* text, const Char* end);     // 0x50 ... 0x68
    void ProcessLineFeed(PrintContext<Char>* context) { TextWriter<Char>* writer = context->writer; const float y = writer->cursorY, x = context->xOrigin; writer->SetCursor(x, y + GetLineHeight(writer)); }
    static void ProcessTab(PrintContext<Char>* context) {
        TextWriter<Char>* writer = context->writer; const int count = writer->tabWidth;
        if (count > 0) { const float charWidth = writer->GetTabCharWidth(); const float x = writer->cursorX - context->xOrigin; const float width = charWidth * count; writer->cursorX = context->xOrigin + width * (static_cast<int>(x / width) + 1); }
    }
};
template <class Char> class TextWriter : public CharWriter {               // 0x68 bytes
public:
    enum { Align_Center = 1, Align_Right = 2, Align_Mask = 3, Origin_Center = 0x10, Origin_Right = 0x20, Origin_Mask = 0x30, Vertical_Middle = 0x100, Vertical_Bottom = 0x200, Vertical_Baseline = 0x300, Vertical_Mask = 0x300 };
    float GetCursorY() const { return cursorY; }
    void SetCursor(float x, float y) { cursorX = x; cursorY = y; }
    float GetTabCharWidth() const { return isWidthFixed ? fixedWidth : GetFontWidth(); }
    bool IsKerningUsed() const { return !(isWidthFixed && isKerningIgnored); }
    float GetKerning(u32 first, u32 second) const { return font->GetKerningSize(first, second) * scaleX; }
    float AdjustCenter(float value) const { value *= 0.5f; return isCeilingCentered ? __builtin_ceilf(value) : value; }
    void CalculateStringRect(Rectangle* out, const Char* text, int length) const;       // 0x1123b50, 0x1125360
    bool CalculateLineRectImpl(Rectangle* out, const Char** text, int length);          // 0x1123c90, 0x11254b0
    float Print(const Char* text, int length);                             // 0x1124350, 0x1125b80
    float Print(const Char* text, int length, int lineCount, const float* lineOffsets, const float* lineWidths);        // 0x11243e0, 0x1125c10
    float PrintImpl(const Char* text, int length, int lineCount, const float* lineOffsets, const float* lineWidths);    // 0x1124470, 0x1125ca0
    float AdjustCursor(float* x, float* y, const Char* text, int length);  // 0x1124dc0, 0x11265b0
    void CalculateRectImpl(Rectangle* out, const Char* text, int length);
    float CalculateStringWidth(const Char* text, int length) const;        // 0x1123b10, 0x1125320
    TextWriter();                                                          // 0x1123a60, 0x1125270
    ~TextWriter();                                                         // 0x1123ab0, 0x11252c0
    float CalculateLineWidth(const Char* text, int length) const { Rectangle rect; TextWriter writer(*this); writer.SetCursor(0.0f, 0.0f); writer.CalculateLineRectImpl(&rect, &text, length); return rect.GetWidth(); }
    float CalculateLineHeight(const Char* text, int length) const { Rectangle rect; TextWriter writer(*this); writer.SetCursor(0.0f, 0.0f); writer.CalculateLineRectImpl(&rect, &text, length); return rect.GetHeight(); }
    float widthLimit, charSpace, lineSpace, f48; int tabWidth; u32 drawFlags, p54; TagProcessorBase<Char>* processor; bool isCeilingCentered, isLineFeedKept, isLineHeightIncluded, isKerningIgnored;     // 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x58, 0x60 ... 0x63
};
} }
