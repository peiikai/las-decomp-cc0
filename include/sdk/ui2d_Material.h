// nn::ui2d::Material: how the pieces of the material lie in memory. Offsets are certain, names are guesses.
#pragma once
#include "sdk/ui2d.h"
namespace nn { namespace gfx { namespace detail { class Device; } } }
namespace nn { namespace ui2d {
struct ResAlphaCompare { void SetDefault() { word = 7; reference = 0.0f; } union { u8 function; u32 word; }; float reference; };      // 8 bytes
struct ResBlendMode { void SetDefault() { const ResBlendMode mode = { 0, 4, 5, 0 }; *this = mode; } u8 operation, source, destination, logicOperation; };        // 4 bytes
struct ShaderExtra { u32 vertexSize, pixelSize, geometrySize, geometryOffset; };      // constants of a shader made by the user
struct ShaderRequest { ShaderRequest(); char name[6]; u32 vertexSize, geometrySize, pixelSize; };      // 0x1151770, what the callback of the user fills in
struct MaterialBits {                                                      // the word at 0x10, what the material holds
    u32 textures : 2, texSrts : 2, texGens : 2, tevStages : 3, alphaCompare : 1, blendModes : 2, indirect : 1, projections : 2, fontShadow : 1, detailed : 1, combiner : 1, vectors : 2, rest : 12;
};
struct TextureMap {                                                        // 0x10 bytes
    TextureMap();                                                          // 0x116f990
    void Set(const void* texture); void SetWrap(int s, int t); void SetFilter(int min, int mag); void SetTarget(const void* target); void Clear(); void ClearFlags();     // 0x116f9b0, 0x116fa30, 0x116fa50, guesses
    union { struct { u16 p0 : 8, isOwned : 1, depth : 3, isCaptured : 1, rest : 3; }; struct { u16 wrapS : 2, wrapT : 2, minFilter : 3, magFilter : 1, : 8; }; }; const void* texture;
};
int GetBlendKind(const ResBlendMode* color, const ResBlendMode* alpha);    // 0x11532d0
const void* GetBlendState(GraphicsResource* graphics, int kind);      // 0x11532c0
extern int g_DefaultBlendKind;                                              // 0x1cd8508
struct TexSrt { void SetDefault() { translate[0] = 0.0f; translate[1] = 0.0f; rotate = 0.0f; scale[0] = 1.0f; scale[1] = 1.0f; } float translate[2], rotate, scale[2]; };
struct IndirectParameter { void SetDefault() { rotate = 0.0f; scale[0] = 1.0f; scale[1] = 1.0f; } float rotate, scale[2]; };
struct FontShadowParameter { void SetDefault() { for (int i = 0; i < 3; ++i) { black[i] = 0; } for (int i = 0; i < 4; ++i) { white[i] = 0xff; } padding = 0; } u8 black[3], white[4], padding; };
struct DetailedCombinerParameter { void SetDefault() { memset(this, 0, sizeof(*this)); } u32 bits, colors[6]; };      // 0x1c bytes
struct DetailedCombinerStage { void SetDefault() { memset(this, 0, sizeof(*this)); } u32 color, alpha, constants, rest; };
struct CombinerUserParameter { void SetDefault() { memset(this, 0, sizeof(*this)); } u32 v[29]; };      // 0x74 bytes
struct VectorTextureParameter { void SetClearColor(float r, float g, float b, float a) { clearColor.x = r; clearColor.y = g; clearColor.z = b; clearColor.w = a; } float time; util::Float4 clearColor; u32 p14; VectorTexture* texture; };      // 0x20 bytes
struct MaterialPieces {                                                    // where each piece begins in the memory of the material
    static int TexSrts(const MaterialBits& b) { return b.textures * 16; }
    static int TexGens(const MaterialBits& b) { return TexSrts(b) + b.texSrts * 20; }
    static int AlphaCompare(const MaterialBits& b) { return TexGens(b) + b.texGens * 16; }
    static int BlendModes(const MaterialBits& b) { return AlphaCompare(b) + b.alphaCompare * 8; }
    static int AlphaBlendMode(const MaterialBits& b) { return BlendModes(b) + 4; }
    static int Indirect(const MaterialBits& b) { return BlendModes(b) + b.blendModes * 4; }
    static int TevStages(const MaterialBits& b) { return Indirect(b) + b.indirect * 12; }
    static int Projections(const MaterialBits& b) { return TevStages(b) + b.tevStages * 4; }
    static int FontShadow(const MaterialBits& b) { return Projections(b) + b.projections * 20; }
    static int Detailed(const MaterialBits& b) { return FontShadow(b) + b.fontShadow * 8; }
    static int DetailedStages(const MaterialBits& b) { return Detailed(b) + b.detailed * 28; }
    static int Combiner(const MaterialBits& b) { return DetailedStages(b) + b.detailed * 16 * b.tevStages; }
    static int Vectors(const MaterialBits& b) { return Combiner(b) + b.combiner * 116; }
    template <class T, int (*Offset)(const MaterialBits&)> static T* Get(const Material* m) { return reinterpret_cast<T*>(static_cast<u8*>(m->memory) + Offset(m->GetBits())); }
};
inline const ResAlphaCompare* GetAlphaCompare(const Material* m) { return MaterialPieces::Get<ResAlphaCompare, MaterialPieces::AlphaCompare>(m); }
inline bool HasBlendMode(const Material* m) { return m->GetBits().blendModes != 0; }
inline bool HasAlphaBlendMode(const Material* m) { return m->GetBits().blendModes == 2; }
inline const ResBlendMode* GetBlendMode(const Material* m) { return MaterialPieces::Get<ResBlendMode, MaterialPieces::BlendModes>(m); }
inline const ResBlendMode* GetAlphaBlendMode(const Material* m) { return MaterialPieces::Get<ResBlendMode, MaterialPieces::AlphaBlendMode>(m); }
inline int GetBlendKind(const Material* m) {
    if (!HasBlendMode(m)) { return g_DefaultBlendKind; } const ResBlendMode* color = GetBlendMode(m); return GetBlendKind(color, HasAlphaBlendMode(m) ? GetAlphaBlendMode(m) : color);
}
} }
