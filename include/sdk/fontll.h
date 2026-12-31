// nn::fontll: the font engine of the system; its functions are imported.
#pragma once
#include "sdk/base.h"
namespace nn { namespace fontll {
struct OtfKerningTable;
struct Metrics { u16 p0, p2; s16 ascent, descent; u16 p8[9]; s16 yMin; u16 p1c; s16 yMax; u8 rest[0x910]; u16 unitsPerEm; u8 tail[14]; };       // 0x940 bytes: 4, 6, 0x1a, 0x1e, 0x930
struct Glyphmap { u64 p0; s32 p8; s16 left, top, advance; s16 p12; u32 p14, p18; s16 width, height; u32 p20, p24; u8 pixels[1]; const u8* GetPixel(ptrdiff_t i) const { return reinterpret_cast<const u8*>(this) + (i + 0x28); } };       // 0xc, 0xe, 0x10, 0x1c, 0x1e, 0x28
class ScalableFontEngine {                                                 // 0xb8 bytes
public:
    enum Flags { Flags_None = 0, Flags_Interior = 1, Flags_Outline = 2 };
    ScalableFontEngine();
    int Initialize(void* memory, u32 size); int Finalize(); int GetError(); void* GetPointerToWorkBuffer();
    int LoadFont(char* name, const void* data, u32 number, u32 nameSize); int SetFont(char* name); int SetScale(int xx, int xy, int yx, int yy); int SetBoldWeight(int weight); int SetOutlineWidth(u16 width); int SetFlags(Flags flags); int SetAutoHint(bool isEnabled);
    bool CheckGlyphExist(u32 code); void* AcquireGlyphmap(u32 code, u16 border); int ReleasesGlyph(void* glyph); int GetFontMetrics(Metrics* out);
    int GetAdvance(s16* x, s16* y, int* p, int* q, u32 code, u16 kind); int GetKerning(int* x, int* y, u32 first, u32 second);
    OtfKerningTable* InitializeOtfKerningTable(void* (*allocate)(size_t, size_t, void*), void* userData, bool isPalt); void FinalizeOtfKerningTable(OtfKerningTable* table, void (*free)(void*, void*), void* userData);
    int AcquireOtfKerning(const OtfKerningTable* table, u32 first, u32 second, u32 size); int AcquireOtfKerningFirst(const OtfKerningTable* table, u32 code, u32 size); int AcquireOtfKerningLast(const OtfKerningTable* table, u32 code, u32 size);
    u64 data[23];
};
class ScalableFontEngineHelper { public: static const void* Decode(const void* data, u32 size); };
} }
