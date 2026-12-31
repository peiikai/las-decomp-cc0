// nn::font: handles the control characters of a text: tab and line feed.
// level: O3 no-exceptions
// flags: -g
#define NN_RUNTIME_TYPEINFO_KEEP __attribute__((used))
#include "sdk/font_text.h"
namespace nn { namespace font {
template <class Char> typename TagProcessorBase<Char>::Operation TagProcessorBase<Char>::CalculateRect(Rectangle* out, PrintContext<Char>* context, u32 code) {
    switch (code) {
    case '\n': { TextWriter<Char>* writer = context->writer; out->right = writer->cursorX; out->top = writer->cursorY; ProcessLineFeed(context); out->left = writer->cursorX; out->bottom = writer->cursorY; if (!context->writer->isLineHeightIncluded) out->bottom += context->writer->GetFontHeight(); out->Normalize(); return Operation_NextLine; }
    case '\t': { TextWriter<Char>* writer = context->writer; out->left = writer->cursorX; ProcessTab(context); out->right = writer->cursorX; out->top = writer->cursorY; out->bottom = out->top + writer->GetFontHeight(); out->Normalize(); return Operation_NoCharSpace; }
    default: return Operation_Default;
    }
}
// 0x111ee80 _ZNK2nn4font16TagProcessorBaseIcE18GetRuntimeTypeInfoEv
template const detail::RuntimeTypeInfo* TagProcessorBase<char>::GetRuntimeTypeInfo() const;
// 0x111eff0 _ZN2nn4font16TagProcessorBaseIcE13CalculateRectEPNS0_9RectangleEPNS0_12PrintContextIcEEj
template TagProcessorBase<char>::Operation TagProcessorBase<char>::CalculateRect(Rectangle*, PrintContext<char>*, u32);
// 0x111f3a0 _ZN2nn4font16TagProcessorBaseItE13CalculateRectEPNS0_9RectangleEPNS0_12PrintContextItEEj
template TagProcessorBase<u16>::Operation TagProcessorBase<u16>::CalculateRect(Rectangle*, PrintContext<u16>*, u32);
} }
