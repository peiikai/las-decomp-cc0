// nn::font::ResFontBase: a font made of blocks with glyph sheets, widths and code maps.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font.h"
namespace nn { namespace font {
// 0x111d010 _ZN2nn4font11ResFontBaseC2Ev
ResFontBase::ResFontBase() : resource(nullptr), data(nullptr), information(nullptr), kerning(nullptr), pool(nullptr), poolOffset(0), poolSize(0), rangeCount(0) { SetLinearFilterEnabled(true, true); }
// 0x111d0f0 _ZN2nn4font11ResFontBaseD2Ev
// 0x111d160 _ZN2nn4font11ResFontBaseD0Ev
ResFontBase::~ResFontBase() {}
// 0x111dd50 _ZNK2nn4font11ResFontBase18GetRuntimeTypeInfoEv
// 0x111d3a0 _ZN2nn4font11ResFontBase16SetAlternateCharEj
bool ResFontBase::SetAlternateChar(u32 code) {
    const u16 index = FindGlyphIndex(code); if (index == 0xffff) return false;
    information->alternateIndex = index; return true;
}
// 0x111d3f0 _ZNK2nn4font11ResFontBase14FindGlyphIndexEj
u16 ResFontBase::FindGlyphIndex(u32 code) const {
    for (u32 at = information->map; at != 0;) {
        const FontCodeMapBlock* map = GetBlock<FontCodeMapBlock>(at);
        if (map->first <= code && code <= map->last) {
            if (!IsInRange(code)) return 0xffff;
            switch (map->method) {
            case 0: return map->info[0] + (code - map->first);
            case 1: return map->info[static_cast<int>(code - map->first)];
            case 2: {
                const FontCodeMapPairs* pairs = reinterpret_cast<const FontCodeMapPairs*>(map->info);
                const FontCodeMapPairs::Entry* first = pairs->entries; const FontCodeMapPairs::Entry* last = &pairs->entries[pairs->count - 1];
                while (first <= last) {
                    const FontCodeMapPairs::Entry* middle = first + (last - first) / 2;
                    if (middle->code < code) first = middle + 1; else if (code < middle->code) last = middle - 1; else return middle->index;
                }
                return 0xffff;
            }
            }
            return 0xffff;
        }
        at = map->next;
    }
    return 0xffff;
}
// 0x111d540 _ZNK2nn4font11ResFontBase13GetCharWidthsEj
CharWidths ResFontBase::GetCharWidths(u32 code) const { u16 index = FindGlyphIndex(code); if (index == 0xffff) index = information->alternateIndex; return GetCharWidthsFromIndex(index); }
// 0x111d5d0 _ZNK2nn4font11ResFontBase8GetGlyphEPNS0_5GlyphEj
int ResFontBase::GetGlyph(Glyph* out, u32 code) const {
    const u16 index = FindGlyphIndex(code); SetGlyph(out, index != 0xffff ? index : information->alternateIndex); return index != 0xffff ? 0 : 2;
}
// 0x111d640 _ZNK2nn4font11ResFontBase8SetGlyphEPNS0_5GlyphEt
void ResFontBase::SetGlyph(Glyph* out, u16 index) const {
    const FontTextureGlyph* sheets = GetBlock<FontTextureGlyph>(information->glyph);
    const u32 perSheet = sheets->columnCount * sheets->rowCount, sheet = index / perSheet;
    if (sheets->image != 0) { const u32 offset = sheets->sheetSize * sheet; out->image = data + sheets->image + offset; } else out->image = nullptr;
    const CharWidths& widths = GetCharWidthsFromIndex(index);
    out->left = widths.left; out->width = widths.glyphWidth; out->advance = widths.charWidth; out->rawWidth = widths.glyphWidth;
    out->texture = &texture; out->sheetIndex = sheet; out->isOverlay = 0; out->baseline = 0;
    const u32 inSheet = index % (sheets->columnCount * sheets->rowCount), row = inSheet / sheets->columnCount, column = inSheet % sheets->columnCount;
    const int width = sheets->cellWidth + 1, height = sheets->cellHeight + 1;
    out->height = sheets->cellHeight; out->rawHeight = sheets->cellHeight; out->format = sheets->sheetFormat & 0x3fff; out->sheetWidth = sheets->sheetWidth; out->sheetHeight = sheets->sheetHeight;
    out->sheetX = width * column + 1; out->sheetY = height * row + 1;
}
// OPEN 0x111d7a0 _ZNK2nn4font11ResFontBase14GetKerningSizeEjj: 6 words, the second loop keeps the base of the table instead of table + 4
int ResFontBase::GetKerningSize(u32 first, u32 second) const {
    if (kerning == nullptr || !isKerningEnabled) return 0;
    if (!IsInRange(first) || !IsInRange(second)) return 0;
    const FontKerningTable* table = kerning; u32 begin = 0, end = table->count, middle = end / 2; u32 offset;
    for (;;) {
        const FontKerningTable::Entry& e = table->entries[middle];
        if (e.first == first) { offset = e.offset; break; }
        if (e.first < first) { if (begin == middle) return 0; begin = middle; } else { if (end == middle) return 0; end = middle; }
        middle = (begin + end) / 2;
    }
    const FontKerningSecondTable* pairs = reinterpret_cast<const FontKerningSecondTable*>(reinterpret_cast<const u8*>(table) + offset); { u32 begin = 0, end = pairs->count, middle = end / 2;
    for (;;) {
        const FontKerningSecondTable::Entry& e = pairs->entries[middle];
        if (e.second == second) return e.size;
        if (e.second < second) { if (begin == middle) return 0; begin = middle; } else { if (end == middle) return 0; end = middle; }
        middle = (begin + end) / 2;
    } }
}
// 0x111d940 _ZN2nn4font9FindBlockEPvj
void* FindBlock(void* file, u32 signature) {
    const FontFileHeader* header = static_cast<const FontFileHeader*>(file); u8* p = static_cast<u8*>(file) + header->headerSize; void* found = nullptr;
    for (int i = 0; i < header->blockCount; ++i) { FontBlockHeader* block = reinterpret_cast<FontBlockHeader*>(p); if (block->signature == signature) { found = block + 1; break; } p += block->size; }
    return found;
}
// 0x111da40 _ZN2nn4font11ResFontBase12SetupTextureEPNS_3gfx6detail6DeviceE
void ResFontBase::SetupTexture(gfx::detail::Device* device) {
    if (texture.isInitialized) return;
    const FontTextureGlyph* sheets = GetBlock<FontTextureGlyph>(information->glyph); const int sheetCount = GetSheetCount();
    const void* image = sheets->image != 0 ? data + sheets->image : nullptr;
    const u16 height = sheets->sheetHeight, width = sheets->sheetWidth, format = sheets->sheetFormat; texture.Set(image, format, width, height, sheetCount, true);
    const u32 kind = texture.format & 0x3fff; if (kind >= 20) return;
    switch (kind) { case 1: case 6: case 7: return; default: break; }
    const u8* base = static_cast<u8*>(resource); InitializeTexture(&texture, device, pool, static_cast<const u8*>(texture.image) - base + poolOffset, poolSize);
}
} }
