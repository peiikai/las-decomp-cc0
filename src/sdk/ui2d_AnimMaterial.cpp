// level: O3 no-exceptions
// flags: -g
// nn::ui2d::AnimTransformBasic: the curves of a material. Names are guesses.
#include <string.h>
#include "sdk/ui2d_Material.h"
namespace nn { namespace ui2d {
struct CurveKeyHermite; float GetHermiteValue(const CurveKeyHermite* keys, int count, float frame);
struct ResCurve; float GetCurveValue(const ResCurve* curve, float frame, float value);
struct CurveKeyStep { float frame; u16 value; };
inline bool IsNear(float a, float b) { const float d = a - b; return -0.001f < d && d < 0.001f; }
inline const u16& GetStepValue(const CurveKeyStep* keys, u32 count, float frame) {
    if (count == 1 || frame <= keys[0].frame) { return keys[0].value; }
    if (keys[count - 1].frame <= frame) { return keys[count - 1].value; }
    int left = 0, right = count - 1; while (left != right - 1 && left != right) { const int middle = (left + right) / 2; if (frame < keys[middle].frame) { right = middle; } else { left = middle; } }
    const long first = left, second = right; if (IsNear(frame, keys[second].frame)) { return keys[second].value; } return keys[first].value;
}
struct AnimTexture { virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28(); virtual bool IsValid() const; };
inline const ResAnimationTarget* GetTarget(const ResAnimationInfo* info, int i) { return reinterpret_cast<const ResAnimationTarget*>(reinterpret_cast<const char*>(info) + info->GetOffsets()[i]); }
inline void SetTexture(Material* material, int index, const void* texture) { static_cast<TextureMap*>(material->memory)[index].texture = texture; }
inline void AnimateTextures(Material* material, const ResAnimationInfo* info, float frame, void** textures, const u32* offsets) {
    for (int i = 0; i < info->count; ++i) {
        const ResAnimationTarget* target = reinterpret_cast<const ResAnimationTarget*>(reinterpret_cast<const char*>(info) + offsets[i]); const int index = GetStepValue(target->GetKeys<CurveKeyStep>(), target->keyCount, frame);
        if (static_cast<const AnimTexture*>(textures[index])->IsValid()) { SetTexture(material, target->index, textures[index]); }
    }
}
inline float GetTexSrtElement(const Material* material, int index, int element) { return material->GetTexSrts()[index].values[element]; }
inline void AnimateTexSrts(Material* material, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) {
        const ResAnimationTarget* target = GetTarget(info, i); float value;
        if (target->curveType == 3) { value = GetCurveValue(target->GetKeys<ResCurve>(), frame, GetTexSrtElement(material, target->index, target->target)); } else { value = GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame); }
        material->SetTexSrtElement(target->index, target->target, value);
    }
}
int GetColorElement(const Material* material, int index);                  // 0x114f4f0
__attribute__((always_inline)) inline void AnimateColors(Material* material, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) {
        const ResAnimationTarget* target = GetTarget(info, i); float value;
        if (target->curveType == 3) { value = GetCurveValue(target->GetKeys<ResCurve>(), frame, GetColorElement(material, target->target)); } else { value = GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame); }
        material->SetElement(target->target, value);
    }
}
template <class T, int (*Offset)(const MaterialBits&)> inline T* GetPiece(Material* m) { return MaterialPieces::Get<T, Offset>(m); }
inline void SetVector(Material* m, int index, int element, float value) { reinterpret_cast<float*>(&GetPiece<VectorTextureParameter, MaterialPieces::Vectors>(m)[index])[element] = value; }
inline void SetFontShadow(Material* m, int element, u8 value) { GetPiece<u8, MaterialPieces::FontShadow>(m)[element] = value; }
inline void AnimateIndirect(Material* material, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) { const ResAnimationTarget* target = GetTarget(info, i); const u8 element = target->target; const float value = GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame); GetPiece<float, MaterialPieces::Indirect>(material)[element] = value; }
}
inline void AnimateVectors(Material* material, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) { const ResAnimationTarget* target = GetTarget(info, i); const float value = GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame); SetVector(material, target->index, target->target, value); }
}
inline void AnimateAlphaCompare(Material* material, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) { const ResAnimationTarget* target = GetTarget(info, i); const float value = Limit(GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame), 0.0f, 1.0f); ResAlphaCompare* p = GetPiece<ResAlphaCompare, MaterialPieces::AlphaCompare>(material); p->word = p->function; p->reference = value; }
}
inline void AnimateFontShadow(Material* material, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) { const ResAnimationTarget* target = GetTarget(info, i); const float value = GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame); const u8 color = static_cast<int>(Limit(value + 0.5f, 0.0f, 255.0f)); SetFontShadow(material, target->target, color); }
}
// 0x114e360 _ZN2nn4ui2d18AnimTransformBasic22AnimateMaterialContentEPNS0_8MaterialEPKNS0_19ResAnimationContentE
void AnimTransformBasic::AnimateMaterialContent(Material* material, const ResAnimationContent* content) {
    const u32* infoOffsets = content->GetInfoOffsets();
    for (int i = 0; i < content->count; ++i) {
        const ResAnimationInfo* info = reinterpret_cast<const ResAnimationInfo*>(reinterpret_cast<const char*>(content) + infoOffsets[i]);
        const u32 kind = info->kind; const u32* offsets = info->GetOffsets(); switch (kind) {
        case 'PTLF': AnimateTextures(material, info, frame, textures, offsets); break;
        case 'STLF': AnimateTexSrts(material, info, frame); break;
        case 'CMLF': AnimateColors(material, info, frame); break;
        case 'MILF': AnimateIndirect(material, info, frame); break;
        case 'AGVF': AnimateVectors(material, info, frame); break;
        case 'CALF': AnimateAlphaCompare(material, info, frame); break;
        case 'SFLF': AnimateFontShadow(material, info, frame); break;
        }
    }
}
} }  // namespace nn::ui2d
