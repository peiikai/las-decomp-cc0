// level: O3 no-exceptions
// flags: -g
// nn::ui2d::Material: the constants for the shaders, written before a pane is drawn. Names are guesses.
#include <string.h>
#include <arm_neon.h>
#include "sdk/ui2d_Material.h"
#include "sdk/ui2d_Window.h"
#include "sdk/ui2d_Vector.h"
#include "sdk/ui2d_RowMatrix.h"
namespace nn { namespace ui2d {
inline const MaterialBits& GetUsed(const Material* m) { return reinterpret_cast<const MaterialBits*>(&m->colors + 1)[1]; }
template <class T> inline T* GetVertexConstants(const Material* m, const DrawInfo& info) { u8* mapped = info.constants->mapped; return mapped != nullptr ? reinterpret_cast<T*>(mapped + m->constantsOffset) : nullptr; }
template <class T> inline T* GetPixelConstants(const Material* m, const DrawInfo& info) { u8* mapped = info.constants->mapped; return mapped != nullptr ? reinterpret_cast<T*>(mapped + m->constants2Offset) : nullptr; }
template <class T> inline T Min(T a, T b) { return b < a ? b : a; }
struct TexGen { u8 kind, source, padding[14]; }; struct TevStage { u8 operation, alphaOperation, p2, p3; }; struct TexProjection { float translate[2], scale[2]; u8 flags, padding[3]; };
struct PixelConstants { Material::Color difference, base; float indirect[2][4]; UNKNOWN(40, 0x80); u32 alphaMask; };      // 0x80
struct DetailedConstants { int stageCount, p4; UNKNOWN(8, 0x10); Material::Color colors[2], constants[5]; UNKNOWN(80, 0x80); DetailedCombinerStage stages[6]; };
struct UserConstants {                                                     // for shaders made by the user, 0x220 bytes
    int p0; float size[2], pc; Material::Color colors[2], constants[5]; Matrix34x matrix, viewMatrix, view; float eye[3], p11c;       // 0x80, 0xb0, 0xe0, 0x110
    float floats[4], vec2[4][4], vec3[4][4]; Material::Color rgba[4]; float textureSizes[3][4];      // 0x120, 0x130, 0x170, 0x1b0, 0x1f0
};
inline void SinCosDegree(float* sin, float* cos, float degrees) {
    const u32 angle = static_cast<u32>(static_cast<s64>(degrees * (static_cast<float>(util::detail::AngleIndexHalfRound) / util::detail::FloatDegree180)));
    const util::detail::SinCosSample* sample = &util::detail::SinCosSampleTable[angle >> 24]; const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f;
    *sin = sample->sin + sample->sinStep * rate; *cos = sample->cos + sample->cosStep * rate;
}
inline Material::Color GetColor(const Material* m, int i) {
    if (m->p49 & 8 << i) { return m->colors[i]; }
    const u8* c = reinterpret_cast<const u8*>(&m->colors) + i * 4; Material::Color color; color.x = c[0] * (1.0f / 255.0f); color.y = c[1] * (1.0f / 255.0f); color.z = c[2] * (1.0f / 255.0f); color.w = c[3] * (1.0f / 255.0f); return color;
}
inline Material::Color ToColor(u32 c) { const u32 r = c & 0xff, g = c >> 8 & 0xff, b = c >> 16 & 0xff, a = c >> 24; Material::Color color; color.x = r / 255.0f; color.y = g / 255.0f; color.z = b / 255.0f; color.w = a / 255.0f; return color; }
inline void SetTextureRows(MaterialConstants* constants, int i, const float* a, const float* b) {
    float *x, *y;
    switch (i) { case 0: x = constants->textureRows[0]; y = constants->textureRows[1]; break; case 1: x = constants->textureRows[2]; y = constants->textureRows[3]; break; case 2: x = constants->textureRows[4]; y = constants->textureRows[5]; break; default: return; }
    x[0] = a[0]; x[1] = a[1]; x[2] = 0.0f; x[3] = a[2]; y[0] = b[0]; y[1] = b[1]; y[2] = 0.0f; y[3] = b[2];
}
// 0x11628b0 _ZN2nn4ui2d8Material5SetUpERNS0_8DrawInfoEhibRKNS0_9Matrix34xERKNS0_4SizeEPKNS0_14ResExtUserDataEt
void Material::SetUp(DrawInfo& info, u8 alpha, int colorKind, bool p4, const Matrix34x& matrix, const Size& size, const ResExtUserData* userData, u16 userDataCount) {
    const bool isPlain = (p49 & 2) != 0; if (!isPlain) { info.textureCount = GetUsed(this).textures; }
    info.matrixLoaded = 0;
    const int kind = bits48;
    if (kind == 0xf) { shaderVariation = shaderVariation + colorKind - shaderVariation % 3; }
    else { if (shader == nullptr) { shader = *reinterpret_cast<const ShaderInfo* const*>(&info.graphics); } shaderVariation = colorKind * 14 + kind; }
    MaterialConstants* constants = GetVertexConstants<MaterialConstants>(this, info);
    if (colorKind == 1) { MaterialConstants* c = GetVertexConstants<MaterialConstants>(this, info); for (int i = 0; i < 4; ++i) { for (int k = 0; k < 4; ++k) { c->vertexColors[i][k] = 255.0f; } } }
    constants->colorScale[0] = 1.0f / 255.0f; constants->colorScale[1] = 1.0f / 255.0f; constants->colorScale[2] = 1.0f / 255.0f; constants->colorScale[3] = alpha * (1.0f / 255.0f / 255.0f);
    info.CopyProjection(constants); if (p4) { constants->vertexFlags = 0; }
    SetUpTextures(info, matrix, size);
    if (GetUsed(this).textures != 0 && info.textureCount >= 1) {
        const TextureMap* map = static_cast<const TextureMap*>(memory); float* scale = reinterpret_cast<float*>(&GetVertexConstants<MaterialConstants>(this, info)->kept); const RenderTarget* texture = static_cast<const RenderTarget*>(map->texture);
        if (texture != nullptr) { const TextureSize s = texture->GetSize(); scale[0] = 1.0f / s.width; scale[1] = 1.0f / s.height; scale[2] = 0.0f; scale[3] = 0.0f; }
    }
    if (!isPlain) { SetUpPixel(info, userData, userDataCount, size); }
    const VectorTextureParameter* vectors = MaterialPieces::Get<VectorTextureParameter, MaterialPieces::Vectors>(this);
    for (int i = 0; i < GetUsed(this).vectors; ++i) { if (vectors[i].texture != nullptr) { vectors[i].texture->SetTime(MaterialPieces::Get<VectorTextureParameter, MaterialPieces::Vectors>(this)[i].time); vectors[i].texture->isChanged = 1; } }
    blendFlags = info.textureCount;
}
inline bool HasTextures(const Material* m) { return GetUsed(m).textures != 0; }
inline bool HasTevStages(const Material* m) { return GetUsed(m).tevStages != 0; }
inline bool HasTexSrts(const Material* m) { return GetUsed(m).texSrts != 0; }
inline bool HasTexGens(const Material* m) { return GetUsed(m).texGens != 0; }
// 0x1162c60 _ZN2nn4ui2d8Material13SetUpTexturesERNS0_8DrawInfoERKNS0_9Matrix34xERKNS0_4SizeE
void Material::SetUpTextures(DrawInfo& info, const Matrix34x& matrix, const Size& size) {
    const MaterialBits& used = GetUsed(this);
    if (HasTexSrts(this)) {
        const u32 count = Min<int>(Min<u32>(used.texSrts, used.textures), info.textureCount);
        for (u32 i = 0; i < count; ++i) {
            const int k = i; const u8 source = MaterialPieces::Get<TexGen, MaterialPieces::TexGens>(this)[k].source;
            if (source != 5 && source != 6) {
            const TexSrt& srt = MaterialPieces::Get<TexSrt, MaterialPieces::TexSrts>(this)[k]; float m[2][3]; float sin, cos; SinCosDegree(&sin, &cos, srt.rotate); const float center = 0.5f; float a, b;
            a = srt.scale[0] * cos; b = -srt.scale[1] * sin; m[0][0] = a; m[0][1] = b; m[0][2] = srt.translate[0] + center - a * center - b * center;
            a = srt.scale[0] * sin; b = srt.scale[1] * cos; const float t = srt.translate[1] + center - a * center - b * center; m[1][0] = -a; m[1][1] = -b; m[1][2] = -t + 1.0f;
            SetTextureRows(GetVertexConstants<MaterialConstants>(this, info), k, m[0], m[1]); } else { const float a[3] = { 1.0f, 0.0f, 0.0f }, b[3] = { 0.0f, -1.0f, 1.0f }; SetTextureRows(GetVertexConstants<MaterialConstants>(this, info), k, a, b);  }
        }
    }
    if (HasTexGens(this)) {
        const int count = used.texGens; int i = 0;
        for (; i < count; ++i) { info.texGenSources[i] = MaterialPieces::Get<TexGen, MaterialPieces::TexGens>(this)[i].source; } for (; i < 3; ++i) { info.texGenSources[i] = 0xff; }
    } else { info.texGenSources[0] = 0xff; }
    if (GetBits().textures == 0) { return; }
    const int count = Min<u32>(used.textures, used.texGens); int flags[3]; int projection = 0; const int n = Min(3, count);
    for (int i = 0; i < n; ++i) {
        const u8 source = MaterialPieces::Get<TexGen, MaterialPieces::TexGens>(this)[i].source; bool isProjected = false; switch (source) { case 3: case 4: case 5: isProjected = true; break; default: break; } flags[i] = isProjected || source == 6;
        if (flags[i]) { const TexProjection& p = MaterialPieces::Get<TexProjection, MaterialPieces::Projections>(this)[projection]; ++projection; SetUpProjection(info, matrix, size, p, i); }
    }
    for (int i = n; i < 3; ++i) { flags[i] = 0; }
    struct Flags { u8 rows[0x220]; int flags[3]; }; Flags* to = GetVertexConstants<Flags>(this, info); to->flags[0] = flags[0]; to->flags[1] = flags[1]; to->flags[2] = flags[2];
}
// OPEN 0x11630f0 _ZN2nn4ui2d8Material10SetUpPixelERNS0_8DrawInfoEPKNS0_14ResExtUserDataEtRKNS0_4SizeE: 171 lines, first draft
void Material::SetUpPixel(DrawInfo& info, const ResExtUserData* userData, u16 userDataCount, const Size& size) {
    const MaterialBits& used = GetUsed(this); if (used.detailed || used.combiner) { if (used.detailed) { SetUpDetailed(info); } else { SetUpUser(info, userData, userDataCount, size); } return; }
    PixelConstants* c = GetPixelConstants<PixelConstants>(this, info);
    if (HasTextures(this)) {
        const Color high = GetColor(this, 1), low = GetColor(this, 0); c->difference.x = high.x - low.x; c->difference.y = high.y - low.y; c->difference.z = high.z - low.z; c->base.x = low.x; c->base.y = low.y; c->base.z = low.z;
        const float difference = high.w - low.w;
        if (p49 & 4) { const float scale = 1.0f / (difference + 0.0001f); c->difference.w = scale; c->base.w = -low.w * scale; } else { c->difference.w = difference; c->base.w = low.w; }
    } else { c->difference = GetColor(this, 1); const Color zero = { 0.0f, 0.0f, 0.0f, 0.0f }; c->base = zero; }
    if (!HasTevStages(this)) { return; }
    u32 mask = 0; if (used.textures >= 2) { for (int i = 0; i < used.tevStages; ++i) { if (MaterialPieces::Get<TevStage, MaterialPieces::TevStages>(this)[i].alphaOperation == 1) { mask |= 0x80 << i * 8; } } }
    c->alphaMask = mask;
    if (GetBits().indirect) {
        const IndirectParameter* p = MaterialPieces::Get<IndirectParameter, MaterialPieces::Indirect>(this); const float rotate = p->rotate, scaleX = p->scale[0], scaleY = p->scale[1]; float sin, cos; SinCosDegree(&sin, &cos, rotate); float a, b;
        a = scaleX * cos * 2.0f; b = scaleY * sin * -2.0f; c->indirect[0][0] = a; c->indirect[0][1] = b; c->indirect[0][2] = 0.0f; c->indirect[0][3] = b * -0.5f - a * 0.5f;
        a = scaleX * sin * 2.0f; b = scaleY * cos * 2.0f; c->indirect[1][0] = a; c->indirect[1][1] = b; c->indirect[1][2] = 0.0f; c->indirect[1][3] = b * -0.5f - a * 0.5f;
    }
}
// OPEN 0x1163f80 _ZN2nn4ui2d8Material13SetUpDetailedERNS0_8DrawInfoE: 20 lines, only the order of the instructions
void Material::SetUpDetailed(DrawInfo& info) {
    DetailedConstants* c = GetPixelConstants<DetailedConstants>(this, info); const int count = GetUsed(this).tevStages; c->stageCount = count;
    for (int i = 0; i < count; ++i) {
        c->stages[i].color = MaterialPieces::Get<DetailedCombinerStage, MaterialPieces::DetailedStages>(this)[i].color; c->stages[i].alpha = MaterialPieces::Get<DetailedCombinerStage, MaterialPieces::DetailedStages>(this)[i].alpha;
        c->stages[i].constants = MaterialPieces::Get<DetailedCombinerStage, MaterialPieces::DetailedStages>(this)[i].constants; c->stages[i].rest = MaterialPieces::Get<DetailedCombinerStage, MaterialPieces::DetailedStages>(this)[i].rest;
    }
    c->p4 = 0; const Color first = GetColor(this, 0), second = GetColor(this, 1); c->colors[0] = first; c->colors[1] = second;
    c->constants[0] = ToColor(MaterialPieces::Get<DetailedCombinerParameter, MaterialPieces::Detailed>(this)->colors[0]); c->constants[1] = ToColor(MaterialPieces::Get<DetailedCombinerParameter, MaterialPieces::Detailed>(this)->colors[1]); c->constants[2] = ToColor(MaterialPieces::Get<DetailedCombinerParameter, MaterialPieces::Detailed>(this)->colors[2]); c->constants[3] = ToColor(MaterialPieces::Get<DetailedCombinerParameter, MaterialPieces::Detailed>(this)->colors[3]); c->constants[4] = ToColor(MaterialPieces::Get<DetailedCombinerParameter, MaterialPieces::Detailed>(this)->colors[4]);
}
struct UserParameter { u32 key[24], constants[5]; };
inline u32 GetUserColor(const Material* m, int i) { return MaterialPieces::Get<UserParameter, MaterialPieces::Combiner>(m)->constants[static_cast<u8>(i) % 5]; }
// 0x1164690 _ZN2nn4ui2d8Material15SetUpUserColorsEPNS0_13UserConstantsE
void Material::SetUpUserColors(UserConstants* c) {
    const Color first = GetColor(this, 0), second = GetColor(this, 1); c->colors[0] = first; c->colors[1] = second;
    for (int i = 0; i < 5; ++i) { c->constants[i] = ToColor(GetUserColor(this, i)); }
}
inline void CopyMatrix(void* out, const RowMatrix& m) { float32x4_t* to = static_cast<float32x4_t*>(out); const float32x4_t a = m.v[0], b = m.v[1], c = m.v[2]; to[0] = a; to[1] = b; to[2] = c; }
// OPEN 0x1164840 _ZN2nn4ui2d8Material17SetUpUserMatricesEPNS0_13UserConstantsERKNS0_8DrawInfoE: 83 lines, first draft
void Material::SetUpUserMatrices(UserConstants* c, const DrawInfo& info) {
    const RowMatrix& view = reinterpret_cast<const RowMatrix&>(info.view); const RowMatrix& matrix = reinterpret_cast<const RowMatrix&>(info.matrix);
    RowMatrix inverse, world; InvertMatrix(&inverse, view); MultiplyMatrix(&world, inverse, matrix);
    CopyMatrix(&c->matrix, matrix); CopyMatrix(&c->viewMatrix, world); CopyMatrix(&c->view, view);
    float32x4_t eye = vdupq_n_f32(0.0f); eye = vsetq_lane_f32(vgetq_lane_f32(inverse.v[0], 3), eye, 0); eye = vsetq_lane_f32(vgetq_lane_f32(inverse.v[1], 3), eye, 1); eye = vsetq_lane_f32(vgetq_lane_f32(inverse.v[2], 3), eye, 2); vst1_f32(c->eye, vget_low_f32(eye)); vst1q_lane_f32(&c->eye[2], eye, 2);
}
template <class T> inline const T* GetData(const ResExtUserData& entry) { return reinterpret_cast<const T*>(reinterpret_cast<const u8*>(&entry) + entry.dataOffset); }
inline void SetVec2(float* to, const ResExtUserData& e) { to[0] = GetData<float>(e)[0]; to[1] = GetData<float>(e)[1]; }
inline void SetVec3(float* to, const ResExtUserData& e) { to[0] = GetData<float>(e)[0]; to[1] = GetData<float>(e)[1]; to[2] = GetData<float>(e)[2]; }
inline void SetRgba(Material::Color* to, const ResExtUserData& e) { to->x = GetData<int>(e)[0] / 255.0f; to->y = GetData<int>(e)[1] / 255.0f; to->z = GetData<int>(e)[2] / 255.0f; to->w = GetData<int>(e)[3] / 255.0f; }
// OPEN 0x11649f0 _ZN2nn4ui2d8Material13SetUpUserDataEPNS0_13UserConstantsEPKNS0_14ResExtUserDataEt: the game keeps the address of the entry in a register over the switch
void Material::SetUpUserData(UserConstants* c, const ResExtUserData* data, u16 count) {
    if (data == nullptr || count == 0) { return; }
    const ResExtUserData* p = data; for (int i = 0; i < count; ++i, ++p) {
        const ResExtUserData& e = *p;
        if (strcmp("__CUS_Vec2_0", e.GetName()) == 0) { SetVec2(c->vec2[0], e); }
        if (strcmp("__CUS_Vec2_1", e.GetName()) == 0) { SetVec2(c->vec2[1], e); }
        if (strcmp("__CUS_Vec2_2", e.GetName()) == 0) { SetVec2(c->vec2[2], e); }
        if (strcmp("__CUS_Vec2_3", e.GetName()) == 0) { SetVec2(c->vec2[3], e); }
        if (strcmp("__CUS_Vec3_0", e.GetName()) == 0) { SetVec3(c->vec3[0], e); }
        if (strcmp("__CUS_Vec3_1", e.GetName()) == 0) { SetVec3(c->vec3[1], e); }
        if (strcmp("__CUS_Vec3_2", e.GetName()) == 0) { SetVec3(c->vec3[2], e); }
        if (strcmp("__CUS_Vec3_3", e.GetName()) == 0) { SetVec3(c->vec3[3], e); }
        if (strcmp("__CUS_Rgba_0", e.GetName()) == 0) { SetRgba(&c->rgba[0], e); }
        if (strcmp("__CUS_Rgba_1", e.GetName()) == 0) { SetRgba(&c->rgba[1], e); }
        if (strcmp("__CUS_Rgba_2", e.GetName()) == 0) { SetRgba(&c->rgba[2], e); }
        if (strcmp("__CUS_Rgba_3", e.GetName()) == 0) { SetRgba(&c->rgba[3], e); }
        if (strcmp("__CUS_Float_0", e.GetName()) == 0) { c->floats[0] = *GetData<float>(e); }
        if (strcmp("__CUS_Float_1", e.GetName()) == 0) { c->floats[1] = *GetData<float>(e); }
        if (strcmp("__CUS_Float_2", e.GetName()) == 0) { c->floats[2] = *GetData<float>(e); }
        if (strcmp("__CUS_Float_3", e.GetName()) == 0) { c->floats[3] = *GetData<float>(e); }
    }
}
} }  // namespace nn::ui2d
