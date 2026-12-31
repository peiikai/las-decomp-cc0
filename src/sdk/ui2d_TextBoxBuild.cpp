// level: O3 no-exceptions
// flags: -g
// nn::ui2d::TextBox: the constructor from a block. The names are guesses.
#include <string.h>
#include "sdk/base.h"
#include "sdk/ui2d.h"
#include "sdk/font.h"
namespace nn { namespace ui2d {
struct ResTextBox : ResPane {
    u16 bufferBytes, textBytes, material, font; u8 textOrigin, lineAlignment; u16 flags; float italicRatio; u32 textOffset; util::Unorm8x4 colors[2]; Size fontSize; float charSpace, lineSpace; u32 textIdOffset;       // 0x54, 0x5c, 0x5e, 0x60, 0x64, 0x68, 0x70, 0x78, 0x80
    util::Float2 shadowOffset, shadowScale; util::Unorm8x4 shadowColors[2]; float shadowItalicRatio; u32 lineOffset, characterOffset;       // 0x84, 0x8c, 0x94, 0x9c, 0xa0, 0xa4
    template <class T> const T* Get(u32 offset) const { return reinterpret_cast<const T*>(reinterpret_cast<const u8*>(this) + offset); }
};
struct ResFontList { u32 kind, size; u16 count, padding; u32 offsets[1]; const char* GetName(u16 i) const { const u32* list = offsets; return reinterpret_cast<const char*>(list) + list[i]; } };
struct ResCharacterAnimation { u32 p0; u8 count, padding[3]; u32 offsets[1]; };
struct ResCharacterMotion { float values[2]; u8 loopKind, origin, hasAnimation, padding; float centerOffset, fixedWidth; u8 fixedAlignment; };       // 0, 8, 0xc, 0x10, 0x14
extern font::TagProcessorBase<char> g_TagProcessorUtf8; extern font::TagProcessorBase<u16> g_TagProcessor;       // 0x1c945b0, 0x1c945e8 point to them
const struct ResMaterial* GetMaterialBlock(const BuildResSet* resources, u16 index);         // 0x1151b10
inline int GetTextLength(u16 bytes) { const int length = bytes / 2; return length - (length != 0); }
// 0x116fa70 _ZN2nn4ui2d7TextBoxC2EPNS0_11BuildResultEPNS_3gfx6DeviceEPNS1_9StringArgEPKNS0_10ResTextBoxESB_RKNS0_11BuildArgSetE
TextBox::TextBox(BuildResult* result, gfx::Device* device, StringArg* string, const ResTextBox* block, const ResTextBox* own, const BuildArgSet& args) : Pane(result, device, block, args) {
    const ResTextBox *style, *source; const BuildResSet *styleSet, *sourceSet;
    if (own != nullptr) {
        if (args.usage != 0) { style = block; styleSet = args.ownResources; if (args.usage & 1) { source = own; sourceSet = args.resources; } else { source = block; sourceSet = args.ownResources; } }
        else if (args.materialUsage != 0) { style = source = block; styleSet = sourceSet = args.ownResources; }
        else { style = source = own; styleSet = sourceSet = args.resources; }
    } else { style = source = block; styleSet = sourceSet = args.ownResources; }
    text = nullptr; textId = nullptr; memset(colors, 0xff, sizeof(colors)); font = nullptr; fontSize.width = 0.0f; fontSize.height = 0.0f; lineSpace = 0.0f; charSpace = 0.0f; tagProcessor = nullptr; memset(&textLimit, 0, 8); reinterpret_cast<u16&>(*(&textLength + 1)) = 0; shadowOffset[0] = 0.0f; shadowOffset[1] = 0.0f; italicRatio = 0.0f; { const util::Float2 one = { 1.0f, 1.0f }; reinterpret_cast<util::Float2&>(shadowScale) = one; } for (int i = 0; i < 2; ++i) { const util::Unorm8x4 black = { { 0, 0, 0, 255 } }; shadowColors[i] = black; } memset(&shadowItalicRatio, 0, 0x24);
    const u16 early = style->flags; const int bufferLength = GetTextLength(style->bufferBytes); const int length = GetTextLength(source->textBytes);
    for (int i = 0; i < 2; ++i) { colors[i] = style->colors[i]; }
    reinterpret_cast<u8&>(textOrigin) = style->textOrigin; lineAlignment = style->lineAlignment; charSpace = style->charSpace; lineSpace = style->lineSpace; italicRatio = style->italicRatio;
    isCenterCeiling = style->flags >> 5; isRightToLeft = style->flags >> 10; const u16 flags = style->flags; isShadowUsed = early;
    { const float x = style->shadowOffset.x, y = style->shadowOffset.y; shadowOffset[0] = x; shadowOffset[1] = y; } { const float x = style->shadowScale.x, y = style->shadowScale.y; shadowScale[0] = x; shadowScale[1] = y; } for (int i = 0; i < 2; ++i) { shadowColors[i] = style->shadowColors[i]; } shadowItalicRatio = style->shadowItalicRatio;
    isBorderInvisible = style->flags >> 2; isBorderDrawnTwice = style->flags >> 3; isAnimatedByCharacter = style->flags >> 4; isSplitByWidth = style->flags >> 8; isShadowAlphaAutomatic = style->flags >> 9; isOriginCentered = style->flags >> 11; isWidthFixed = style->flags >> 13; isSpaceInserted = style->flags >> 14; isLineHeightIncluded = reinterpret_cast<const bool&>(args.ca); isWidthLimited = 1;
    if ((flags >> 6 & 1) != 0 && style->lineOffset != 0) {
const u8* p = style->Get<u8>(style->lineOffset); const int count = *p++; lineOffset = static_cast<LineOffset*>(Layout::AllocateMemory(sizeof(LineOffset))); lineOffset->widths = static_cast<float*>(Layout::AllocateMemory(0x40)); lineOffset->x = static_cast<float*>(Layout::AllocateMemory(0x40)); for (int i = 0; i < 16; ++i) { if (i >= count) { lineOffset->widths[i] = 0.0f; } else { lineOffset->widths[i] = *reinterpret_cast<const float*>(p); p += 4; } } for (int i = 0; i < 16; ++i) { if (i >= count) { lineOffset->x[i] = 0.0f; } else { lineOffset->x[i] = *reinterpret_cast<const float*>(p); p += 4; } }
    } else { lineOffset = nullptr; }
    if (flags >> 7 & 1) { if (args.c9) { reinterpret_cast<font::TagProcessorBase<char>*&>(tagProcessor) = &g_TagProcessorUtf8; } else { reinterpret_cast<font::TagProcessorBase<u16>*&>(tagProcessor) = &g_TagProcessor; } }
    if (isAnimatedByCharacter && style->characterOffset != 0) {
        const ResCharacterMotion* motion = style->Get<ResCharacterMotion>(style->characterOffset); const ResCharacterAnimation* animation = nullptr; size_t size;
        if (motion->hasAnimation) { animation = reinterpret_cast<const ResCharacterAnimation*>(reinterpret_cast<const u8*>(motion) + (args.version < 0x8010000 ? 0xc : 0x20)); size = 0; for (int i = 0; i < 1; ++i) { size = animation->count; } if (size > 0) { size = 0x20 + size * sizeof(LineInfo::Curve); } else { size = 0x30; } } else { size = 0x30; }
        lineInfo = static_cast<LineInfo*>(Layout::AllocateMemory(size)); lineInfo->values[0] = motion->values[0]; lineInfo->values[1] = motion->values[1]; lineInfo->memory = nullptr; lineInfo->loopKind = motion->loopKind; lineInfo->origin = motion->origin;
        if (args.version < 0x8010000) { lineInfo->centerOffset = 0.0f; lineInfo->fixedWidth = 0.0f; lineInfo->fixedAlignment = 0; } else { lineInfo->centerOffset = motion->centerOffset; lineInfo->fixedWidth = motion->fixedWidth; lineInfo->fixedAlignment = motion->fixedAlignment; }
        if (animation != nullptr) {
            lineInfo->curveCount = animation->count;
            for (int i = 0; i < animation->count; ++i) { const u8* curve = reinterpret_cast<const u8*>(animation) + animation->offsets[i]; lineInfo->curves[i].keys = reinterpret_cast<const ResFloatCurve*>(curve); lineInfo->curves[i].target = curve[1]; }
        } else { lineInfo->curveCount = 0; }
    }
    const char* fontName = static_cast<const ResFontList*>(styleSet->fonts)->GetName(style->font); font = styleSet->accessor->GetFont(device, fontName);
    const float width = style->fontSize.width; if (style->flags >> 12 & 1) { fontSize.width = width * static_cast<const font::Font*>(font)->GetWidth(); const float height = style->fontSize.height; fontSize.height = height * static_cast<const font::Font*>(font)->GetHeight(); } else { fontSize.width = width; fontSize.height = style->fontSize.height; }
    const ResMaterial* resource = GetMaterialBlock(args.ownResources, block->material); const ResMaterial* ownResource = own != nullptr ? GetMaterialBlock(args.resources, own->material) : nullptr;
    void* memory = Layout::AllocateMemory(sizeof(Material)); material = memory != nullptr ? new (memory) Material(result, device, resource, ownResource, args) : nullptr;
    if (source->textIdOffset != 0) { textId = source->Get<char>(source->textIdOffset); }
    string->flags = style->flags; string->name = reinterpret_cast<const char*>(sourceSet->layout); string->text = source->Get<void>(source->textOffset); string->bufferLength = static_cast<u32>(bufferLength); string->length = length; isUtf8 = reinterpret_cast<const bool&>(args.c9);
}
} }  // namespace nn::ui2d
