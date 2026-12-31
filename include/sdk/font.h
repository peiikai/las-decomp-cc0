// nn::font: fonts, the writer of single characters and the buffer that turns them into vertices. Member names after offsets are guesses.
#pragma once
#include "sdk/base.h"
#include "sdk/gfx.h"
#include <atomic>
#include <arm_neon.h>
namespace nn {
namespace os { struct MutexType { char data[0x20]; }; void LockMutex(MutexType*); void UnlockMutex(MutexType*); void InitializeMutex(MutexType*, bool, int); void FinalizeMutex(MutexType*); int GetCurrentCoreNumber(); }
namespace util {
struct MatrixT4x4fType { float32x4_t v[4]; };
struct MatrixT4x3fType { float32x4_t v[3]; };                              // three rows
}
namespace font {
typedef void* (*AllocateFunction)(size_t size, size_t alignment, void* userData); typedef void (*FreeFunction)(void* p, void* userData);
struct Glyph {                                                             // what a font knows of one character
    const void* image; s16 left; u16 width, advance, rawWidth, height, rawHeight, sheetWidth, sheetHeight, sheetX, sheetY; u16 format; u8 isOverlay, sheetIndex; const class TextureObject* texture; u16 baseline;   // 8, 0xa, 0xc ... 0x1a, 0x1c, 0x1e, 0x1f, 0x20, 0x28
};
struct CharWidths { s8 left; u8 glyphWidth, charWidth; };
struct CharStrmReader { explicit CharStrmReader(u32 (CharStrmReader::*newRead)()) : position(nullptr), read(newRead) {} const char* position; u32 (CharStrmReader::*read)(); u32 ReadUtf8(); u32 ReadCp1252(); u32 ReadSjis(); };     // 0, 8; 0x111b930, 0x111b990, 0x111b9b0
class Font {                                                               // table 0x1c54978
public:
    NN_RUNTIME_TYPEINFO_ROOT();
    Font(); virtual ~Font(); virtual void Finalize(gfx::detail::Device* device);
    virtual int GetWidth() const; virtual int GetHeight() const; virtual int GetAscent() const; virtual int GetDescent() const; virtual int GetMaxCharWidth() const; virtual int GetType() const; virtual int GetTextureFormat() const; virtual int GetLineFeed() const; virtual CharWidths GetDefaultCharWidths() const; virtual void SetLineFeed(int feed); virtual void SetDefaultCharWidths(const CharWidths& widths); virtual bool SetAlternateChar(u32 code);
    virtual int GetCharWidth(u32 code) const; virtual CharWidths GetCharWidths(u32 code) const; virtual int GetGlyph(Glyph* out, u32 code) const; virtual bool HasGlyph(u32 code) const; virtual int GetKerning(u32, u32) const; virtual bool IsGlyphExistent(u32 code) const; virtual int GetKerningSize(u32 first, u32 second) const; virtual int GetCharacterCode() const; virtual int GetBaselinePos() const; virtual int GetCellHeight() const; virtual int GetCellWidth() const; virtual void SetLinearFilterEnabled(bool atSmall, bool atLarge);
    virtual int fe0(); virtual int fe8(); virtual int ff0(); virtual int ff8(); virtual int f100(); virtual int f108(); virtual bool IsColorBlackWhiteInterpolationEnabled() const;
    CharStrmReader GetCharStrmReader(char) const;                          // 0x111b7f0
    CharStrmReader GetCharStrmReader(u16) const;                           // 0x111b860, the argument only picks the kind of the text
    bool isKerningEnabled; bool isBorderAdded;                             // 8, 9: a border of half a pixel around the glyphs
};
class TextureObject {                                                      // table 0x1c5d778, abstract
public:
    TextureObject() { Reset(); }
    virtual ~TextureObject() { Reset(); }
    virtual gfx::detail::TextureView* GetTextureView() = 0; virtual const gfx::detail::TextureView* GetTextureView() const = 0;
    void Set(const void* newImage, u32 newFormat, u32 newWidth, u32 newHeight, u32 newSheetCount, bool isFiltered);     // 0x111b780
    void Reset() { Set(nullptr, 12, 0, 0, 0, true); descriptorSlot.Invalidate(); isInitialized = false; }
    const void* image; u16 height, width, format; u8 sheetCount, isLinear : 1; bool isInitialized; gfx::detail::DescriptorSlot descriptorSlot;    // 8, 0x10, 0x12, 0x14, 0x16, 0x17, 0x18, 0x20
};
class ResourceTextureObject : public TextureObject {                       // table 0x1c5d718
public:
    ResourceTextureObject() : texture(nullptr) { Reset(); }
    virtual gfx::detail::TextureView* GetTextureView() { return texture->view; } virtual const gfx::detail::TextureView* GetTextureView() const { return texture->view; }
    gfx::ResTexture* texture;                                              // 0x28
};
struct FontWidthBlock { u16 first, last; u32 next; CharWidths widths[1]; };
struct FontCodeMapBlock { u32 first, last; u16 method, reserved; u32 next; u16 info[1]; };      // the kind of the map: 0 one run, 1 a table, 2 pairs
struct FontCodeMapPairs { u16 count; struct Entry { u32 code; u16 index; } entries[1]; };
struct FontTextureGlyph { u8 cellWidth, cellHeight, sheetCount, maxCharWidth; u32 sheetSize; s16 baseline; u16 sheetFormat, columnCount, rowCount, sheetWidth, sheetHeight; u32 image; };   // 0, 4, 8, 0xa, 0xc, 0xe, 0x10, 0x12, 0x14
struct FontInformation { u8 type, height, width, ascent; u16 lineFeed, alternateIndex; CharWidths defaultWidths; u8 encoding; u32 glyph, widths, map; };       // 0, 4, 6, 8, 0xc, 0x10, 0x14
struct FontKerningTable { u16 count; struct Entry { u32 first; u32 offset; } entries[1]; };
struct FontKerningSecondTable { u16 count; struct Entry { u32 second; s16 size; } entries[1]; };
struct FontFileHeader { u32 signature; s16 byteOrder; u16 headerSize; u32 version, fileSize; u16 blockCount, reserved; };
struct FontBlockHeader { u32 signature, size; };
void* FindBlock(void* file, u32 signature);                                // 0x111d940
void InitializeTexture(ResourceTextureObject* object, gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size);      // 0x111dbe0
class ResFontBase : public Font {                                          // table 0x1c5d5c8
public:
    NN_RUNTIME_TYPEINFO(Font);
    ResFontBase();                                                         // 0x111d010
    virtual ~ResFontBase();                                                // 0x111d0f0
    virtual bool SetAlternateChar(u32 code); virtual CharWidths GetCharWidths(u32 code) const; virtual int GetGlyph(Glyph* out, u32 code) const; virtual int GetKerningSize(u32 first, u32 second) const;
    virtual void SetLinearFilterEnabled(bool atSmall, bool atLarge); virtual int GetGlyphFromAlternate(Glyph* out) const; virtual int GetSheetCount() const;
    void SetResource(void* resource, FontInformation* information, const FontKerningTable* kerning, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size);    // 0x111d1d0
    u16 FindGlyphIndex(u32 code) const;                                    // 0x111d3f0
    void SetGlyph(Glyph* out, u16 index) const;                            // 0x111d640
    void SetupTexture(gfx::detail::Device* device);                        // 0x111da40
    const CharWidths& GetCharWidthsFromIndex(u16 index) const {
        for (u32 at = information->widths; at != 0;) { const FontWidthBlock* block = GetBlock<FontWidthBlock>(at); if (block->first <= index && index <= block->last) return block->widths[index - block->first]; at = block->next; }
        return information->defaultWidths;
    }
    bool IsInRange(u32 code) const { if (rangeCount == 0) return true; for (int i = 0; i < rangeCount; ++i) if (rangeFirst[i] <= code && code <= rangeLast[i]) return true; return false; }
    template <class T> T* GetBlock(u32 offset) const { return reinterpret_cast<T*>(data + offset); }
    void* resource; u8* data; FontInformation* information; ResourceTextureObject texture; u32 linearFilters; const FontKerningTable* kerning; gfx::detail::MemoryPool* pool; ptrdiff_t poolOffset; size_t poolSize; int rangeCount; u32 rangeFirst[16], rangeLast[16];   // 0x10, 0x18, 0x20, 0x28, 0x58, 0x60, 0x68, 0x70, 0x78, 0x80, 0x84, 0xc4
};
class ResFont : public ResFontBase {                                       // table 0x1c5d470
public:
    NN_RUNTIME_TYPEINFO(ResFontBase);
    ResFont(); virtual ~ResFont();
    bool SetResource(gfx::detail::Device* device, void* resource, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size);  // 0x111cc90
};
struct Color4u8 { u8 v[4]; };
struct CharAttribute {                                                     // 0x38 bytes
    float width, height, x, y; Color4u8 color0, color1; util::Float4 area; u64 texture; s16 italic; u8 sheetIndex, alpha;    // 0, 8, 0x10, 0x14, 0x18, 0x28, 0x30, 0x32, 0x33
};
struct CharTransform {                                                     // 0x34 bytes
    float scaleX, scaleY, cosX, cosY, cosZ, sinX, sinY, sinZ, x, y, z; Color4u8 color0, color1;    // 0, 8, 0x20, 0x2c
};
struct ShadowParam { Color4u8 color0, color1; float x, y, scaleX, scaleY, italic; };       // 0, 8, 0x10, 0x18
struct Interpolation { Interpolation() : alpha(255) {} util::Float3 black; float unused; util::Float3 white; float whiteAlpha; u8 alpha; };    // 0x24 bytes
class GpuBuffer {                                                          // the buffers of several frames, of which one is written
public:
    struct InitializeArg { u32 access; size_t size; u32 count; gfx::detail::MemoryPool* pool; ptrdiff_t offset; AllocateFunction allocate; void* userData; bool isConcurrent, isEmpty; };   // 0, 8, 0x10, 0x18, 0x20, 0x28, 0x30, 0x38, 0x39
    bool Initialize(gfx::detail::Device* device, const InitializeArg& arg);         // 0x111b420
    void Finalize(gfx::detail::Device* device, FreeFunction free, void* userData);  // 0x111b5a0
    void Map(int index);                                                   // 0x111b690
    void Unmap();                                                          // 0x111b710
    void ResetPosition() { if (isConcurrent) { position.shared[0]->store(0, std::memory_order_release); position.shared[1]->store(0, std::memory_order_release); } else { position.own[0] = 0; position.own[1] = 0; } }
    bool IsConcurrent() const { return isConcurrent; }
    u64 Allocate(u64 n) { if (isConcurrent) return position.shared[0]->fetch_add(n); const u64 at = position.own[0]; position.own[0] = at + n; return at; }
    u32 isConcurrent : 1, isEmpty : 1, : 30; gfx::detail::Buffer* buffers; gfx::detail::GpuAddress* addresses; size_t size, alignment; u32 count; int index, usedIndex; u8* mapped;    // 8, 0x10, 0x18, 0x20, 0x28, 0x2c, 0x30, 0x38
    union { u64 own[2]; std::atomic<u64>* shared[2]; } position;           // 0x40
};
class DispStringBuffer {                                                   // 0xc0 bytes
public:
    struct InitializeArg { void* memory; GpuBuffer* buffer; int charCountMax; bool isShadowEnabled, isDoubleDrawEnabled, isTransformEnabled, isShadowAlphaEnabled; };
    struct TextureUse { const TextureObject* texture; int count, flags; };
    struct TextureUses { TextureUse uses[8]; int count; };
    struct ConstantBufferContent {
        ConstantBufferContent() : shadow(nullptr), transforms(nullptr), center(0), centerOffset(0.0f), view(nullptr), model(nullptr), flags(0) { text.black.x = 0.0f; text.white.x = 1.0f; text.black.y = 0.0f; text.white.y = 1.0f; text.black.z = 0.0f; text.white.z = 1.0f; text.unused = 0.0f; text.whiteAlpha = 1.0f; shadowText.black.x = 0.0f; shadowText.white.x = 1.0f; shadowText.black.y = 0.0f; shadowText.white.y = 1.0f; shadowText.black.z = 0.0f; shadowText.white.z = 1.0f; shadowText.unused = 0.0f; shadowText.whiteAlpha = 1.0f; }
        const ShadowParam* shadow; const CharTransform* transforms; int center; float centerOffset; const util::MatrixT4x3fType* view; const util::MatrixT4x3fType* model;    // 0, 8, 0x10, 0x14, 0x18, 0x20
        Interpolation text, shadowText; u32 flags;                         // 0x28, 0x4c, 0x70
    };
    struct Matrices { util::MatrixT4x4fType projection; float range[3], alpha, black[4], shadowRange[3], shadowAlpha, shadowBlack[4]; };     // 0x80 bytes
    DispStringBuffer(); ~DispStringBuffer(); bool Initialize(gfx::detail::Device* device, const InitializeArg& arg);     // 0x111a530, 0x111a570, 0x111a580
    static size_t GetDrawBufferSize(const InitializeArg& arg); void SetGpuBuffer(GpuBuffer* value);      // 0x111a620, 0x111a6f0, guesses
    static size_t GetRequiredMemorySize(gfx::detail::Device* device, const InitializeArg& arg);   // 0x111a630
    void BuildConstantBuffer(const util::MatrixT4x4fType& projection, const ConstantBufferContent* content, bool isReversed, bool isRightToLeft);   // 0x111a700
    void WriteConstants(void* out, const util::MatrixT4x4fType& projection, const ConstantBufferContent& content);  // 0x111a930
    void BuildVertices(const ConstantBufferContent& content, bool isReversed, bool isRightToLeft);                 // 0x111aab0
    void WriteVertices(size_t offset, const CharTransform* transforms, int center, float centerOffset, const ShadowParam* shadow, bool isReversed, bool isRightToLeft);     // 0x111ac40
    void WriteShadowVertex(size_t offset, const CharTransform* transforms, int center, float centerOffset, const ShadowParam& shadow, const u32* starts, void* mapped, int stride, u32* counters, int index, bool isRightToLeft);    // 0x111aeb0
    void WriteTextVertex(size_t offset, const CharTransform* transforms, int center, float centerOffset, const u32* starts, void* mapped, int stride, u32* counters, int index, bool isRightToLeft);     // 0x111b140
    void SetFontHeight(float value);                                       // 0x111b410
    CharAttribute* AddCharacter() { const int i = charCount; if (i >= charCountMax) return nullptr; charCount = i + 1; return &chars[i]; }
    u32 constantOffset, vertexOffset, flags; TextureUses textures; int charCountMax; int charCount;    // 0, 4, 8, 0x10, 0x90, 0x98, 0x9c
    CharAttribute* chars; u8* textureIndices; GpuBuffer* buffer; bool isShadowEnabled, isDoubleDrawEnabled, isTransformEnabled, isShadowAlphaEnabled; float fontHeight;     // 0xa0, 0xa8, 0xb0, 0xb8, 0xbc
};
struct Vertex { float width, height, x, y; util::Float4 area; Color4u8 color0, color1; u32 sheetIndex; float italic, tx, ty, tz, italicWidth; };    // 0x40 bytes
struct TransformVertex : Vertex { float m00, m01, m02, centerX, m10, m11, m12, centerY; };      // 0x60 bytes
class CharWriter {                                                         // 0x40 bytes
public:
    CharWriter(); ~CharWriter();                                           // 0x111a0d0, 0x111a100
    float GetFontWidth() const; float GetFontHeight() const; float GetFontAscent() const;        // 0x111a170, 0x111a1b0, 0x111a1f0
    void StartPrint(); void EndPrint();                                    // 0x111a510, 0x111a520
    void SetFontSize(float width, float height);                           // 0x111a110
    float Print(const Glyph& glyph);                                       // 0x111a230
    void PrintGlyph(float x, const Glyph& glyph);                          // 0x111a2e0
    Color4u8 color0, color1; float p8, scaleX, scaleY, cursorX, cursorY, cursorZ, fixedWidth, italicRatio; const Font* font; DispStringBuffer* buffer; bool isWidthFixed; u8 alpha;    // 0xc, 0x14, 0x20, 0x24, 0x28, 0x30, 0x38, 0x39
};
class RectDrawer {                                                         // draws the rectangles of the characters with the built-in shaders; table 0x1c5d428, 0x418 bytes
public:
    static const int VariationCount = 6;
    static size_t GetWorkBufferAlignment(); static size_t GetWorkBufferSize(gfx::detail::Device* device, int charCountMax);          // 0x111ba00, 0x111ba10
    static size_t GetConstantMemorySize(gfx::detail::Device* device, int charCountMax);      // 0x111bb00
    void RegisterSampler(bool (*callback)(u64* slot, const void* sampler, void* user), void* user);      // 0x111bf60, a guess
    RectDrawer(); virtual ~RectDrawer();                                   // 0x111bc80
    virtual bool Initialize(gfx::detail::Device* device, void* memory, int charCountMax, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size);     // 0x111c380
    virtual void Finalize(gfx::detail::Device* device);                    // 0x111bd50
    virtual void Draw(gfx::detail::CommandBuffer* commands, const DispStringBuffer& string) const;    // 0x111bfc0
    void Draw(gfx::detail::CommandBuffer* commands, const DispStringBuffer::TextureUses& textures, u32 flags, const gfx::detail::GpuAddress& constants, const gfx::detail::GpuAddress& vertices) const;    // 0x111c0e0
    gfx::detail::Shader* GetShader(int i) { return shaderFile->GetResShaderContainer()->GetResShaderVariation(i)->GetResShaderProgram(codeType)->GetShader(); }
    gfx::ResShaderFile* shaderFile; u32 codeType; int vertexParamSlots[VariationCount], characterSlots[VariationCount], pixelParamSlots[VariationCount], interpolationSlots[VariationCount], textureSlots[VariationCount]; int charCountMax;      // 8, 0x10, 0x14, 0x2c, 0x44, 0x5c, 0x74, 0x8c
    gfx::detail::VertexState vertexStates[VariationCount]; gfx::detail::MemoryPool ownPool; gfx::detail::Buffer vertexBuffer, indexBuffer, shadowFlagBuffer, textFlagBuffer; gfx::detail::Sampler sampler; gfx::detail::DescriptorSlot samplerSlot; void* memory;        // 0x90, 0x150, 0x270, 0x2b8, 0x300, 0x348, 0x390, 0x408, 0x410
};
} }
