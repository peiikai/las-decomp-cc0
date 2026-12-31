// level: O3 no-exceptions
// flags: -g
// nn::ui2d::TextBox: how the writer for the text is set up. Offsets are certain, names are guesses.
#include <float.h>
#include "sdk/font_text.h"
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
template <class Writer> inline u32 GetDrawFlags(const TextBox& box) {
    u32 flags; switch (box.lineAlignment) { default: { { const int x = box.textOrigin.x; if (x == 2) { flags = 2; } else { flags = x == 0; } break; } } case 1: flags = 0; break; case 2: flags = Writer::Align_Center; break; case 3: flags = Writer::Align_Right; break; }
    return flags;
}
template <class Char> __attribute__((always_inline)) inline void TextBox::SetUpWriterImpl(font::TextWriter<Char>* writer) const {
    const TextBox& box = *this;
    typedef font::TextWriter<Char> Writer; writer->SetCursor(0.0f, 0.0f); writer->font = static_cast<const font::Font*>(box.font);
    if (box.font != nullptr) { writer->SetFontSize(box.fontSize.width, box.fontSize.height); writer->lineSpace = box.lineSpace; writer->charSpace = box.charSpace; if (box.isWidthLimited) { writer->widthLimit = box.size.width; } else { writer->widthLimit = FLT_MAX; } }
    if (box.tagProcessor != nullptr) { writer->processor = static_cast<font::TagProcessorBase<Char>*>(box.tagProcessor); }
    u32 flags = 0;
    if (box.lineOffset == nullptr) {
        flags = GetDrawFlags<Writer>(box);
        switch (box.textOrigin.x) { case 0: flags |= Writer::Origin_Center; break; case 2: flags |= Writer::Origin_Right; break; }
        if (!box.isOriginCentered) { switch (box.textOrigin.y) { case 0: flags |= Writer::Vertical_Middle; break; case 2: flags |= Writer::Vertical_Bottom; break; } } else { flags |= Writer::Vertical_Middle; }
    }
    writer->drawFlags = flags; writer->color0 = reinterpret_cast<const font::Color4u8&>(box.colors[0]); writer->color1 = reinterpret_cast<const font::Color4u8&>(box.colors[1]); writer->italicRatio = box.italicRatio; writer->isLineHeightIncluded = box.isLineHeightIncluded;
}
// 0x1172a20 _ZNK2nn4ui2d7TextBox11SetUpWriterEPNS_4font10TextWriterItEE
void TextBox::SetUpWriter(font::TextWriter<u16>* writer) const { SetUpWriterImpl(writer); }
// 0x1172b90 _ZNK2nn4ui2d7TextBox11SetUpWriterEPNS_4font10TextWriterIcEE
void TextBox::SetUpWriter(font::TextWriter<char>* writer) const { SetUpWriterImpl(writer); }
} }  // namespace nn::ui2d
