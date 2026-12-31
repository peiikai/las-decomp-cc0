// nn::font: handles the tags in a text, among them the one that prints small letters above a word. The class and member names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font_text.h"
#include <type_traits>
namespace nn {
namespace util { int PickOutCharacterFromUtf8String(char* out, const char** text); int ConvertCharacterUtf8ToUtf32(u32* out, const char* text); }
namespace font {
template <class Char> struct Tag {                                         // 8 bytes, then size bytes of data
    static const u32 Code_Begin = 0xe, Code_End = 0xf;
    Char code; u16 group, type, size;                                      // 0, 2, 4, 6
};
template <class Char> struct RubyTag : Tag<Char> { u16 textSize, rubySize; Char ruby[1]; };       // 8, 0xa, 0xc
template <class Char> class RubyTagProcessor : public TagProcessorBase<Char> {        // table 0x1c5dab8 for char, 0x1c5db58 for u16
public:
    typedef typename TagProcessorBase<Char>::Operation Operation;
    RubyTagProcessor() {}
    virtual ~RubyTagProcessor() {}
    virtual Operation Process(u32 code, PrintContext<Char>* context); virtual Operation CalculateRect(Rectangle* out, PrintContext<Char>* context, u32 code);
    virtual const Char* FindRuby(bool* isPrinted, const Char* text) const;  // 0x70
    Operation ProcessTag(u32 code, PrintContext<Char>* context, Rectangle* rect);
    Operation ProcessRuby(const RubyTag<Char>* tag, PrintContext<Char>* context, Rectangle* rect, const Char* text);
    static TagProcessorBase<Char> s_Default;
};
static inline u32 ReadCharacter(const char** text) { char bytes[4] = {}; util::PickOutCharacterFromUtf8String(bytes, text); u32 code = 0; util::ConvertCharacterUtf8ToUtf32(&code, bytes); return code; }
template <> const char* RubyTagProcessor<char>::FindRuby(bool* isPrinted, const char* text) const;
template <class Char> typename RubyTagProcessor<Char>::Operation RubyTagProcessor<Char>::ProcessTag(u32 code, PrintContext<Char>* context, Rectangle* rect) {
    if (code != Tag<Char>::Code_Begin && code != Tag<Char>::Code_End) return rect ? TagProcessorBase<Char>::CalculateRect(rect, context, code) : TagProcessorBase<Char>::Process(code, context);
    const Tag<Char>* tag = reinterpret_cast<const Tag<Char>*>(context->text - 1); const Char* end;
    if (tag->code == Tag<Char>::Code_Begin) { end = reinterpret_cast<const Char*>(reinterpret_cast<const char*>(tag) + tag->size + sizeof(Tag<Char>)); }
    else if (tag->code == Tag<Char>::Code_End) { end = reinterpret_cast<const Char*>(reinterpret_cast<const char*>(tag) + 6); }
    else { return TagProcessorBase<Char>::Operation_EndPrint; }
    if (end > context->end) return TagProcessorBase<Char>::Operation_EndPrint;
    if (tag->group == 0 && tag->type == 0) return ProcessRuby(static_cast<const RubyTag<Char>*>(tag), context, rect, end);
    return TagProcessorBase<Char>::Operation_Default;
}
template <class Char> typename RubyTagProcessor<Char>::Operation RubyTagProcessor<Char>::ProcessRuby(const RubyTag<Char>* tag, PrintContext<Char>* context, Rectangle* rect, const Char* text) {
    context->text = text;
    if (rect) return TagProcessorBase<Char>::Operation_Default;
    const float charSpace = 0.0f; const Char* ruby = tag->ruby; const int textLength = tag->textSize / sizeof(Char), rubyLength = tag->rubySize / sizeof(Char);
    TextWriter<Char> writer(*context->writer);
    writer.drawFlags = TextWriter<Char>::Vertical_Baseline; writer.charSpace = charSpace; writer.lineSpace = 0.0f; writer.italicRatio = 0.0f; writer.processor = &s_Default;
    const float width = context->writer->GetFontWidth() * 0.4f; const float scale = width / writer.font->GetWidth(); writer.scaleX = scale; writer.scaleY = scale;
    TagProcessorBase<Char>* previous = context->writer->processor;
    float textWidth, rubyWidth;
    {
        RubyTagProcessor processor; context->writer->processor = &processor; textWidth = context->writer->CalculateStringWidth(text, textLength); context->writer->processor = previous;
        rubyWidth = writer.CalculateStringWidth(ruby, rubyLength);
    }
    const float rest = textWidth - rubyWidth;
    if (rest > 0.0f) { const float space = rest / (rubyLength + 1); writer.cursorX += space; writer.charSpace = space + charSpace; }
    else { writer.cursorX += rest * 0.5f; }
    if (context->writer->italicRatio != 0.0f) { const float width = context->writer->italicRatio * context->writer->scaleX * context->writer->font->GetWidth(); writer.cursorX += width * 0.5f; }
    writer.cursorY -= context->writer->scaleY * context->writer->font->GetBaselinePos();
    if (context->writer->font) { const int size = context->writer->font->GetKerningSize(context->previousCode, text[0]); const float kerning = context->writer->scaleX * size; if (kerning != 0.0f) writer.cursorX += kerning; }
    writer.Print(ruby, rubyLength);
    return TagProcessorBase<Char>::Operation_Default;
}
// 0x1126c60 _ZN2nn4font16RubyTagProcessorIcE10ProcessTagEjPNS0_12PrintContextIcEEPNS0_9RectangleE
template RubyTagProcessor<char>::Operation RubyTagProcessor<char>::ProcessTag(u32, PrintContext<char>*, Rectangle*);
// OPEN 0x1126d00 _ZNK2nn4font16RubyTagProcessorIcE8FindRubyEPbPKc: 2 words, the original masks the first byte in two steps
template <> const char* RubyTagProcessor<char>::FindRuby(bool* isPrinted, const char* text) const {
    const char* next = text; const u32 code = ReadCharacter(&next); bool result;
    if (code == Tag<char>::Code_Begin || code == Tag<char>::Code_End) {
        const RubyTag<char>* tag = reinterpret_cast<const RubyTag<char>*>(text);
        if (!tag || !(tag->code == Tag<char>::Code_Begin || tag->code == Tag<char>::Code_End)) return next;
        if (tag->type == 0) next = tag->ruby;
        result = false;
    } else { result = true; }
    *isPrinted = result; return next;
}
// 0x1126da0 _ZN2nn4font16RubyTagProcessorIcE11ProcessRubyEPKNS0_7RubyTagIcEEPNS0_12PrintContextIcEEPNS0_9RectangleEPKc
template RubyTagProcessor<char>::Operation RubyTagProcessor<char>::ProcessRuby(const RubyTag<char>*, PrintContext<char>*, Rectangle*, const char*);
// 0x1127020 _ZN2nn4font16RubyTagProcessorItE10ProcessTagEjPNS0_12PrintContextItEEPNS0_9RectangleE
template RubyTagProcessor<u16>::Operation RubyTagProcessor<u16>::ProcessTag(u32, PrintContext<u16>*, Rectangle*);
// 0x1127110 _ZN2nn4font16RubyTagProcessorItE11ProcessRubyEPKNS0_7RubyTagItEEPNS0_12PrintContextItEEPNS0_9RectangleEPKt
template RubyTagProcessor<u16>::Operation RubyTagProcessor<u16>::ProcessRuby(const RubyTag<u16>*, PrintContext<u16>*, Rectangle*, const u16*);
} }
