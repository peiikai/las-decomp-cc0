// nn::font: the fonts that are drawn at run time: the tree of the known glyphs and the texture that holds them. Member names after offsets are guesses.
#pragma once
#include "sdk/font.h"
#include "sdk/fontll.h"
namespace nn { namespace font { namespace detail {
struct GlyphKey { u32 code; u16 face, size; };
struct GlyphMetrics { u16 x, y, width, height, rawWidth, rawHeight, advance, bearing, baseline; };    // 0, 2 ... 0x10
struct GlyphNode {                                                         // 0x58 bytes
    GlyphNode(u32 code, u16 size, u16 face);
    enum { Flag_Used = 1, Flag_New = 2, Flag_Drawn = 4, Flag_Erased = 8, Flag_WasUsed = 0x10, Flag_Fixed = 0x20, Flag_NotInFont = 0x40 };
    bool IsKept() const { return isUsed || isDrawn; }
    util::IntrusiveListNode link, lineLink; GlyphNode* left; GlyphNode* right; union { GlyphKey keys; u64 value; } key;     // 0, 0x10, 0x20, 0x28, 0x30
    union { u8 flags; struct { u8 isUsed : 1, isNew : 1, isDrawn : 1, isErased : 1, wasUsed : 1, isFixed : 1, isNotInFont : 1, unused : 1; }; }; u8 color, lineKind, lineIndex; u32 lockBits;    // 0x38, 0x39: 1 red, 0x3a, 0x3b, 0x3c
    GlyphMetrics metrics;                                                  // 0x40
};
class GlyphTreeMap {                                                       // a red-black tree that leans to the left
public:
    GlyphTreeMap();                                                        // 0x1122eb0
    void Initialize(AllocateFunction allocate, void* userData, u32 capacity);       // 0x1122ec0
    void Finalize(FreeFunction free, void* userData);                      // 0x1122f70
    GlyphNode* Find(u32 code, u16 size, u16 face) const;                   // 0x1122fa0
    GlyphNode* Insert(u32 code, u16 size, u16 face);                       // 0x1122ff0
    void Erase(u32 code, u16 size, u16 face);                              // 0x1123240
    void Reset();                                                          // 0x1123940
    static void UpdateFlagsForCompleteTextureCacheRecursive(GlyphNode* node);     // 0x11239c0
    static void ClearLockGroupRecursive(GlyphNode* node, u32 mask);               // 0x1123a10
    GlyphNode* Insert(GlyphNode* h, GlyphNode* node);                      // 0x1123060
    GlyphNode* Erase(GlyphNode* h, u64 key);                               // 0x1123290
    static GlyphNode* EraseMin(GlyphNode* h);                                     // 0x11236f0
    static void LinkAll(GlyphNode* nodes, u32 count) {                     // the first word of a free node leads to the next one
        for (int i = 0; i < static_cast<int>(count) - 1; ++i) *reinterpret_cast<GlyphNode**>(&nodes[i]) = &nodes[i + 1];
        reinterpret_cast<u64*>(nodes)[static_cast<int>(static_cast<u32>(static_cast<int>(count) - 1) * 11u)] = 0;
    }
    void PushFree(GlyphNode* node) { *reinterpret_cast<GlyphNode**>(node) = free; free = node; }
    GlyphNode* root; GlyphNode* free; GlyphNode* nodes; u32 capacity;      // 0, 8, 0x10, 0x18
};
}
struct FaceMetrics { float ascent, height, top, boxHeight, scaleX, scaleY; int baselineOffset; };      // 0x1c bytes, as parts of the size; 0, 4, 8, 0xc, 0x10, 0x14, 0x18
class TextureCache {                                                       // table 0x1c5d818?, 0x1ec8 bytes
public:
    enum { GroupCountMax = 32, FaceCountMax = 16, RangeCountMax = 16, LineCountMax = 256, WorkerCountMax = 8, NameSize = 50 };
    struct InitializeArg {                                                 // 0x170e0 bytes
        void SetDefault();                                                 // 0x111f600
        u32 width, height; AllocateFunction allocate; void* userData;      // 0, 4, 8, 0x10
        const void* fontData[GroupCountMax][FaceCountMax]; size_t fontDataSize[GroupCountMax][FaceCountMax];       // 0x18, 0x1018
        float boldWeight[GroupCountMax][FaceCountMax]; u8 outlineWidth[GroupCountMax][FaceCountMax]; float scaleX[GroupCountMax][FaceCountMax], scaleY[GroupCountMax][FaceCountMax]; int fontType[GroupCountMax][FaceCountMax];     // 0x2018, 0x2818, 0x2a18, 0x3218, 0x3a18
        u8 isPalt[GroupCountMax][FaceCountMax], hasAdditionalWidth[GroupCountMax][FaceCountMax]; s16 additionalWidth[GroupCountMax][FaceCountMax]; u8 isWidthFixed[GroupCountMax][FaceCountMax]; s16 fixedWidth[GroupCountMax][FaceCountMax];      // 0x4218, 0x4418, 0x4618, 0x4a18, 0x4c18
        int baselineOffset[GroupCountMax][FaceCountMax]; u16 ascent[GroupCountMax][FaceCountMax], descent[GroupCountMax][FaceCountMax]; int rangeCount[GroupCountMax][FaceCountMax];       // 0x5018, 0x5818, 0x5c18, 0x6018
        u32 rangeFirst[GroupCountMax][FaceCountMax][RangeCountMax], rangeLast[GroupCountMax][FaceCountMax][RangeCountMax];         // 0x6818, 0xe818
        u32 groupCount, faceCount[GroupCountMax]; size_t memorySize, memorySizePerFace; u32 glyphCountMax, fontNumber[GroupCountMax][FaceCountMax];      // 0x16818, 0x1681c, 0x168a0, 0x168a8, 0x168b0, 0x168b4
        bool isMultiThreaded; u32 workerCount; int (*getWorker)(); u8 (*getLineKind)(u16 height); u32 (*getLineHeight)(u8 kind); bool isAutoHint, isAdvanceFromGlyph;     // 0x170b4, 0x170b8, 0x170c0, 0x170c8, 0x170d0, 0x170d8, 0x170d9
    };
    struct Line { Line() {} util::IntrusiveList<detail::GlyphNode, 0x10> glyphs; u16 y, x; u8 kind, index; };      // 0x18 bytes: 0x10, 0x12, 0x14, 0x15
    class CacheTexture : public TextureObject {                            // table 0x1c5d7f0?
    public:
        virtual gfx::detail::TextureView* GetTextureView(); virtual const gfx::detail::TextureView* GetTextureView() const;
    };
    TextureCache();                                                        // 0x111f870
    virtual ~TextureCache();                                               // 0x111f9f0
    static ptrdiff_t GetPixelMemorySize(gfx::detail::Device* device, u32 width, u32 height);         // 0x111fb50
    void Initialize(gfx::detail::Device* device, const InitializeArg& arg, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size);        // 0x111fbc0
    void SetFace(u32 face);                                                // 0x1120a40
    void Finalize(gfx::detail::Device* device, FreeFunction free, void* userData);        // 0x1120ae0
    bool RegisterGlyph(u32 code, u32 size, u16 group, int lockGroup, bool isHyphenReplaced);        // 0x1120fb0
    int RegisterGlyphs(const u16* text, u32 length, u32 size, u16 group, int lockGroup, bool isHyphenReplaced);      // 0x1121280
    void UpdateTextureCache();                                             // 0x1121320
    detail::GlyphNode* FindErasedGlyph(u8 kind, u16 width);                // 0x1121c10
    void CompleteTextureCache();                                           // 0x1121db0
    void Reset();                                                          // 0x1121f00
    int FindGroup(u32 code);                                               // 0x1122050
    bool IsGlyphExistent(u32 code, u16 group);                             // 0x11220c0
    bool HasOutline(u16 group) const;                                      // 0x11221f0
    const FaceMetrics* GetFaceMetrics(u16 group) const;                    // 0x1122240
    int GetAdvance(u32 code, u32 size, u16 group);                         // 0x1122310
    void SetFace(u32 face, u32 worker);                                    // 0x1122520
    int GetKerning(u32 first, u32 second, u32 size, u16 group);            // 0x1122600
    detail::GlyphNode* Find(u32 code, u32 size, u16 group);                // 0x1122c50
    static u8 GetLineKind(u16 height);                                     // 0x1122e20
    static u32 GetLineHeight(u8 kind);                                     // 0x1122ea0
    bool IsInRange(u32 face, u32 code) const {
        const int count = rangeCounts[face]; if (count == 0) return true;
        for (int i = 0; i < count; ++i) if (rangeFirsts[face][i] <= code && code <= rangeLasts[face][i]) return true;
        return false;
    }
    u32 GetWorker() const { return isMultiThreaded ? getWorker() : 0; }
    __attribute__((always_inline)) bool FindFace(u32* out, u32 code, u16 group) {
        const u8* p = faces[group];
        for (int i = 0; i < faceCounts[group]; ++i) if (IsInRange(p[i], code)) { const u32 worker = GetWorker(); SetFace(p[i], worker); if (engines[worker].CheckGlyphExist(code)) { *out = p[i]; return true; } }
        return false;
    }
    int SetFaces(const InitializeArg& arg) {
        int total = 0; for (u32 i = 0; i < arg.groupCount; ++i) { if (arg.faceCount[i] == 0 || arg.faceCount[i] > FaceCountMax) return 0; total += arg.faceCount[i]; }
        u8 index = 0; for (u32 i = 0; i < GroupCountMax; ++i) { if (i < arg.groupCount) { faceCounts[i] = arg.faceCount[i]; faces[i] = &faceTable[index]; index += arg.faceCount[i]; } else { faceCounts[i] = 0; faces[i] = nullptr; } }
        for (int i = 0; i < GroupCountMax * FaceCountMax; ++i) faceTable[i] = i;
        return total;
    }
    u32 GetEngineCount() const { return isMultiThreaded ? workerCount : 1; }
    fontll::ScalableFontEngine* engine; fontll::ScalableFontEngine* engines; char* names; u8* pixels; u32 width, height;      // 8, 0x10, 0x18, 0x20, 0x28, 0x2c
    detail::GlyphTreeMap map; util::IntrusiveList<detail::GlyphNode, 0> newGlyphs, erasedGlyphs, usedGlyphs; Line lines[LineCountMax]; u32 lineCount, groupCount;       // 0x30, 0x50, 0x60, 0x70, 0x80, 0x1880, 0x1884
    u8 faceCounts[GroupCountMax]; const u8* faces[GroupCountMax]; u8 faceTable[GroupCountMax * FaceCountMax]; u32 currentFace, currentFaces[WorkerCountMax];         // 0x1888, 0x18a8, 0x19a8, 0x1ba8, 0x1bac
    u32 error; bool hasAdvanceError, isMultiThreaded; u32 workerCount; int (*getWorker)(); u8 (*getLineKind)(u16 height); u32 (*getLineHeight)(u8 kind);       // 0x1bcc, 0x1bd0, 0x1bd1, 0x1bd4, 0x1bd8, 0x1be0, 0x1be8
    FaceMetrics* metrics; int* boldWeights; u8* outlineWidths; u8* hasAdditionalWidth; s16* additionalWidths; u8* isWidthFixed; s16* fixedWidths; int* rangeCounts; u32 (*rangeFirsts)[RangeCountMax]; u32 (*rangeLasts)[RangeCountMax]; fontll::OtfKerningTable** kerningTables; bool isAdvanceFromGlyph;     // 0x1bf0, 0x1bf8 ... 0x1c40, 0x1c48
    gfx::detail::Texture texture; gfx::detail::TextureView view; gfx::detail::MemoryPool ownPool; gfx::detail::MemoryPool* pool; ptrdiff_t poolOffset; CacheTexture textureObject;    // 0x1c50, 0x1d28, 0x1d70, 0x1e90, 0x1e98, 0x1ea0
};
class ScalableFont : public Font {                                         // table 0x1c5d7a8
public:
    NN_RUNTIME_TYPEINFO(Font);
    struct InitializeArg { TextureCache* cache; u32 size; u16 face; bool isAlternateSpace, isProportional; u32 alternateCode; int lineSpace; bool isHyphenReplaced; };     // 0, 8, 0xc, 0xe, 0xf, 0x10, 0x14, 0x18
    virtual int GetWidth() const; virtual int GetHeight() const; virtual bool SetAlternateChar(u32 code); virtual CharWidths GetCharWidths(u32 code) const; virtual int GetGlyph(Glyph* out, u32 code) const; virtual bool HasGlyph(u32 code) const; virtual int GetKerningSize(u32 first, u32 second) const;
    void Initialize(const InitializeArg& arg);                             // 0x111dfa0
    void UpdateAlternateGlyph();                                           // 0x111e090
    bool RegisterGlyph(u32 code, int lockGroup) const { return cache->RegisterGlyph(code, size, face, lockGroup, isHyphenReplaced); }
    u32 Replace(u32 code) const { return isHyphenReplaced && code == 0x2011 ? '-' : code; }
    detail::GlyphNode* Find(u32 code) const { return cache->Find(code, size, face); }
    detail::GlyphNode* FindInAnyGroup(u32 code) const {
        detail::GlyphNode* node = Find(code); if (node != nullptr) return node;
        const int group = cache->FindGroup(code); if (group != -1) { node = cache->Find(code, size, group); if (node != nullptr) return node; }
        return nullptr;
    }
    void GetAlternateGlyph(Glyph* out, u32 code) const;                    // 0x111e7d0, a guess
    detail::GlyphNode* FindAlternate(u16* advance, u32 code, bool isExistent) const {
        detail::GlyphNode* node; if (kind != 2 && isExistent) { *advance = cache->GetAdvance(code, size, face); node = FindInAnyGroup(0x20); } else { node = FindInAnyGroup(alternateCode); *advance = node->metrics.advance; } return node;
    }
    void SetGlyph(Glyph* out, detail::GlyphNode* node, u16 advance) const {
        out->left = node->metrics.bearing; out->width = node->metrics.rawWidth; out->advance = advance; out->rawWidth = node->metrics.width; out->height = node->metrics.rawHeight + 1; out->rawHeight = node->metrics.height + 1; out->sheetX = node->metrics.x + 1; out->sheetY = node->metrics.y;
        out->image = cache->pixels; out->format = 8; out->isOverlay = 0; out->sheetIndex = 0; out->sheetWidth = cache->width; out->sheetHeight = cache->height; out->texture = &cache->textureObject; out->baseline = node->metrics.baseline - static_cast<u16>(baseline);
        node->isDrawn = true;
    }
    TextureCache* cache; u32 size; int height, ascent, baseline, lineFeed; CharWidths widths; u8 kind; bool isHyphenReplaced; u16 face; u32 alternateCode;     // 0x10, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x2f, 0x30, 0x32, 0x34
};
class PairFont : public Font {                                             // a font that is used where the other one has no glyph
public:
    NN_RUNTIME_TYPEINFO(Font);
    Font* first; Font* second;                                             // 0x10, 0x18
};
} }
