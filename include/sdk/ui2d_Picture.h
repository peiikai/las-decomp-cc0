// What nn::ui2d::Picture keeps outside of its own body: the body that is drawn from vertices, and the shape that the shader works out ("uProceduralShape"). Offsets are certain, names are guesses.
#pragma once
#include "sdk/ui2d.h"
#include "sdk/ui2d_Window.h"
#include "sdk/gfx_PrimitiveShape.h"
namespace nn { namespace ui2d {
struct PaneScale { int kind; float width, height, x, y; };                 // system data 0 and 1
struct ShapeInfo { u16 kind; size_t vertexOffset, indexOffset; gfx::util::PrimitiveShape* shape; };        // 0x20 bytes
class RoundRectShape : public gfx::util::PrimitiveShape {                  // 0x50 bytes, table 0x1c85588
public:
    RoundRectShape(int format, int topology, float width, float height, int count); virtual ~RoundRectShape();            // 0x1175060
    virtual void Calculate(void* vertexBuffer, size_t vertexSize, void* indexBuffer, size_t indexSize);
    void Copy(const RoundRectShape* other);                                // 0x1175180
private:
    float* CalculateVertex(); template <class T> void CalculateIndex(); float width, height; int count;                    // 0x40, 0x44, 0x48
};
}  namespace gfx { namespace util { class CircleShape : public PrimitiveShape { public: CircleShape(int format, int topology, int slices); virtual ~CircleShape(); virtual void Calculate(void* vertexBuffer, size_t vertexSize, void* indexBuffer, size_t indexSize); private: int slices; }; } } namespace ui2d {      // 0x11495c0
class RoundShape : public gfx::util::CircleShape { public: RoundShape(int format, int topology, int slices) : CircleShape(format, topology, slices) {} virtual ~RoundShape(); void Copy(const gfx::util::PrimitiveShape* other); };        // 0x48 bytes, 0x11760f0
struct ResPicture : ResPane { util::Unorm8x4 vertexColors[4]; u16 material; u8 texCoordCount, hasShape : 1, : 7; };      // 0x54, 0x64, 0x66, 0x67; then the texture coordinates and the number of the shape
struct ResShape { u16 kind; u32 size, count; };
struct ResProceduralShape {                                                // system data 6, 0xec bytes
    u32 kind;
    u8 hasInnerStroke : 1, hasInnerShadow : 1, hasColorOverlay : 1, hasGradation : 1, hasOuterShadow : 1, knocksOut : 1, hasFourCorners : 1, : 1;
    u8 innerStrokeBlend, innerShadowBlend, innerShadowType, colorOverlayBlend, gradationBlend, outerShadowBlend, outerShadowType;       // 5
    UNKNOWN(c, 0x1c);
    float exponents[4], radii[4];                                          // 0x1c, 0x2c
    float innerStrokeSize, innerStrokeColor[4];                            // 0x3c, 0x40
    float innerShadowColor[4], innerShadowAngle, innerShadowDistance, innerShadowSize;       // 0x50, 0x60
    float colorOverlayColor[4];                                            // 0x6c
    float gradationPoints[4], gradationColors[4][4], gradationAngle;       // 0x7c, 0x8c, 0xcc
    float outerShadowColor[4], outerShadowAngle, outerShadowDistance, outerShadowSize;       // 0xd0, 0xe0
};
struct Color4 { float x, y, z, w; };
struct ProceduralShapeConstants {                                          // 0x120 bytes, given to the shaders
    float scale[2]; UNKNOWN(8, 0x10); struct Corner { float exponent, radius, x, y; } corners[4];          // 0, 0x10
    int innerStrokeBlend, shadowBlend, colorOverlayBlend, gradationBlend;  // 0x50
    float innerStrokeSize, innerStrokeScale; UNKNOWN(68, 0x70); Color4 innerStrokeColor;                   // 0x60, 0x70
    float shadowSize, shadowX, shadowY, shadowKind, shadowColor[4], shadowType[4];           // 0x80, 0x90, 0xa0
    Color4 colorOverlayColor; float gradationPoints[4], gradationColors[4][4]; // 0xb0, 0xc0, 0xd0
    float gradationX, gradationY; UNKNOWN(118, 0x120);                     // 0x110
};
struct ProceduralShapeSlots { int p0, slot; u32 constantsOffset; int shadowVertexOffset, shadowConstantsOffset; };           // extension 0x12
void DrawQuad(DrawInfo& info, MaterialConstants* constants, const util::Float2& position, const Size& size, int texCoordCount, const void* texCoords, float u, float v);     // 0x1151b90, a guess
} }  // namespace nn::ui2d
