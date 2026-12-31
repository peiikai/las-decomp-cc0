// nn::g3d: the resources of models and animations and the objects that play them. Member names after offsets are guesses.
#pragma once
#include "sdk/vector.h"
#include <arm_neon.h>
#include <string.h>
#include "sdk/base.h"
#include "sdk/gfx.h"
namespace nn {
namespace g3d {
struct AnimFrameCache { void Initialize() { start = __builtin_inff(); } float start, end; int keyIndex; };                 // the piece of a curve that was used last
class ResAnimCurve {                                                       // 0x30 bytes
public:
    enum { FrameType_Mask = 3, KeyType_Shift = 2, KeyType_Mask = 3 << 2, CurveType_Shift = 4, CurveType_Mask = 7 << 4, CurveType_IntBase = 4 << 4, PreWrap_Shift = 8, PostWrap_Shift = 12, Wrap_Mask = 3 };
    enum WrapMode { WrapMode_Clamp, WrapMode_Repeat, WrapMode_Mirror, WrapMode_RelativeRepeat };
    typedef void (ResAnimCurve::*FindFrameImpl)(AnimFrameCache* cache, float frame) const; typedef float (ResAnimCurve::*EvalFloatImpl)(float frame, AnimFrameCache* cache) const; typedef int (ResAnimCurve::*EvalIntImpl)(float frame, AnimFrameCache* cache) const;
    float EvalFloat(float frame, AnimFrameCache* cache) const;             // 0x112d050
    int EvalInt(float frame, AnimFrameCache* cache) const;                 // 0x112d180
    float EvalFloat(float frame) const { AnimFrameCache cache; cache.Initialize(); return EvalFloat(frame, &cache); } int EvalInt(float frame) const { AnimFrameCache cache; cache.Initialize(); return EvalInt(frame, &cache); }
    template <typename Offset> Offset WrapFrame(float* wrapped) const;       // gives the offset
    template <typename Offset> Offset GetDelta() const; template <typename Offset> Offset GetOffset() const;
    void UpdateFrameCache(AnimFrameCache* cache, float frame) const;
    template <typename T> void FindFrame(AnimFrameCache* cache, float frame) const;
    template <typename T> float EvalCubic(float frame, AnimFrameCache* cache) const; template <typename T> float EvalLinear(float frame, AnimFrameCache* cache) const; template <typename T> float EvalBakedFloat(float frame, AnimFrameCache* cache) const;
    template <typename T> int EvalStepInt(float frame, AnimFrameCache* cache) const; template <typename T> int EvalBakedInt(float frame, AnimFrameCache* cache) const; int EvalStepBool(float frame, AnimFrameCache* cache) const; int EvalBakedBool(float frame, AnimFrameCache* cache) const;
    float GetRatio(float frame, const AnimFrameCache* cache) const { return (frame - cache->start) * (1.0f / (cache->end - cache->start)); }
    static const FindFrameImpl s_FindFrame[]; static const EvalFloatImpl s_EvalFloat[][3]; static const EvalIntImpl s_EvalInt[][3];      // 0x1c5dce8, 0x1c5dd18, 0x1c5dda8
    const void* frames; const void* keys; u16 flag, keyCount; u32 targetOffset; float startFrame, endFrame, scale; union { float offset; int offsetInt; }; union { float delta; int deltaInt; }; u32 pad2c;    // 0, 8, 0x10, 0x12, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28
};
enum { AnimFlag_CurveBaked = 1, AnimFlag_PlayPolicyLoop = 4 };
const s16 BindIndex_NotBound = -1; const u16 InvalidIndex = 0xffff;
using util::BinString; using util::ResDic;
struct TextureRef { TextureRef() : view(nullptr) {} bool IsValid() const { return view != nullptr && descriptorSlot.value != ~0ul; } const gfx::detail::TextureView* view; gfx::detail::DescriptorSlot descriptorSlot; };
typedef TextureRef (*TextureBindCallback)(const char* name, void* userData);
struct BindResult { enum { Flag_Success = 1, Flag_Failure = 0x10000 }; BindResult() : flags(0) {} explicit BindResult(u32 f) : flags(f) {} BindResult& operator|=(const BindResult& o) { flags = o.flags | flags; return *this; } u32 flags; };
class ResVertexAttr { public: enum { Flag_Dynamic = 1 }; const BinString* name; u32 format; u16 offset; u8 bufferIndex, flag; };       // 0x10 bytes: 8, 0xc, 0xe, 0xf
class ResVertex {                                                          // 0x58 bytes
public:
    void Setup(gfx::detail::Device* device); void Setup(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset); void Cleanup(gfx::detail::Device* device);       // 0x112d710, 0x112d7f0, 0x112d8d0
    void GetDynamicBuffers(u64 (*mask)[4]) const;                          // 0x112d950, name is a guess
    int GetVertexBufferCount() const { return bufferCount; } int GetVertexAttrCount() const { return attrCount; }
    u64 p0; const ResVertexAttr* attrs; const ResDic* attrDic; gfx::detail::MemoryPool* memoryPool; gfx::detail::Buffer* bufferArray; gfx::detail::Buffer** buffers; gfx::detail::BufferInfo* bufferInfos; const struct ResVertexStride* strides; u64 p40; u32 memoryOffset; u8 attrCount, bufferCount; u16 index; u32 count, influence;      // 8, 0x10, 0x18, 0x20, 0x28, 0x30, 0x38, 0x48, 0x4c, 0x4d
};
struct ResSubMesh { u32 offset, count; };
struct ResVertexStride { int stride; u32 pad[3]; };                         // 0x10 bytes
class ResMesh {                                                            // 0x38 bytes
public:
    void Setup(gfx::detail::Device* device); void Setup(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset); void Cleanup(gfx::detail::Device* device);
    void DrawSubMesh(gfx::detail::CommandBuffer* commandBuffer, int subMeshIndex, int subMeshCount, int instanceCount) const;                      // 0x112dba0
    void DrawSubMesh(gfx::detail::CommandBuffer* commandBuffer, int subMeshIndex, int subMeshCount, int instanceCount, int baseInstance) const;    // 0x112dc50
    const ResSubMesh* subMeshes; gfx::detail::MemoryPool* memoryPool; gfx::detail::Buffer* buffer; gfx::detail::BufferInfo* bufferInfo; u32 memoryOffset; int primitive, indexFormat; u32 count, firstVertex; u16 subMeshCount, pad;    // 0, 8, 0x10, 0x18, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34
};
struct Bounding { util::Float3 center, extent; };                          // 0x18 bytes
struct ResKeyShape { enum { AttrCount_Max = 18 }; u8 targetAttrIndices[20]; };                    // 0x14 bytes; an index plus one, or 0
class ResShape {                                                           // 0x60 bytes
public:
    void Setup(gfx::detail::Device* device); void Setup(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset); void Cleanup(gfx::detail::Device* device);       // 0x112d9b0, 0x112da60, 0x112db20
    int GetMeshCount() const { return meshCount; } ResMesh* GetMesh(int i) const { return &meshes[i]; }
    int GetKeyShapeCount() const { return keyShapeCount; } int GetVertexSkinCount() const { return vertexSkinCount; }
    int GetSubMeshCount(int meshEnd) const { u32 count = 0; for (int i = 0; i < meshEnd; ++i) { count += meshes[i].subMeshCount; } return count; }
    u64 p0; const BinString* name; ResVertex* vertex; ResMesh* meshes; const u16* skinBoneIndices; const struct ResKeyShape* keyShapes; const ResDic* keyShapeDic; const struct Bounding* boundings; const float* radii; u32 p48, p4c, flag; u16 boneIndex, materialIndex; u16 skinBoneCount; u8 vertexSkinCount, meshCount, keyShapeCount, targetAttrCount; u16 p5e;      // 8, 0x10, 0x18, 0x20, 0x28, 0x30, 0x38 (for each sub mesh, then the whole mesh), 0x40, 0x50, 0x54, 0x56, 0x58, 0x5a, 0x5b, 0x5c
};
struct ResShaderParam {                                                    // 0x20 bytes
    enum Type { Type_Float4x4 = 0x1b, Type_Srt2D = 0x1c, Type_Srt3D, Type_TexSrt, Type_TexSrtEx };
    typedef size_t (*ConvertCallback)(void* dest, const void* source, const ResShaderParam* param, const void* userData);
    ConvertCallback convert; const BinString* name; u8 type, sourceSize; u16 sourceOffset; int offset; u16 dependIndex, dependedIndex; u32 pad;    // 0, 8, 0x10, 0x11, 0x12, 0x14, 0x18, 0x1a
    static const ConvertCallback s_Convert[];                              // 0x1c5dcc8
};
void ConvertShaderParam(const ResShaderParam* param, void* dest, const void* source);        // 0x112ad20
class ResMaterial {                                                        // 0xa8 bytes
public:
    BindResult BindTexture(TextureBindCallback callback, void* userData); void ReleaseTexture();       // 0x112b110, 0x112b1f0
    void Setup(gfx::detail::Device* device); void Cleanup(gfx::detail::Device* device);                // 0x112b280, 0x112b390
    int GetTextureCount() const { return textureCount; } int GetSamplerCount() const { return textureCount; } int GetShaderParamCount() const { return shaderParamCount; }
    u32 signature, flag; u64 p8[4]; const gfx::detail::TextureView** textures; const BinString* const* textureNames; gfx::detail::Sampler* samplers; gfx::detail::SamplerInfo* samplerInfos; const ResDic* samplerDic; ResShaderParam* shaderParams; const ResDic* shaderParamDic; const void* sourceParams; u64 p68[2]; const u32* volatileFlags; u64 p80[2]; gfx::detail::DescriptorSlot* textureSlots; u32 p98; u8 textureCount, textureRefCount; u16 shaderParamCount, volatileCount, sourceParamSize, uniformBlockSize, pa6;       // 0x28, 0x30, 0x38, 0x40, 0x48, 0x50, 0x60, 0x78, 0x90, 0x9c, 0x9e, 0xa0, 0xa2, 0xa4
};
class ResSkeleton {                                                        // names after nn::g3d
public:
    enum { MirrorMode_Shift = 6 };
    int GetBoneCount() const { return boneCount; } const struct ResBone* GetBone(int i) const; int GetMirrorIndex(int i) const { return mirrorIndices[i]; } int GetMirrorMode() const { return flag >> 6 & 3; }
    u32 signature, flag; const ResDic* boneDic; const struct ResBone* bones; const s16* matrixToBone; const float (*inverseModelMatrices)[12]; void* userPtr; const s16* mirrorIndices; u16 boneCount, smoothMatrixCount, rigidMatrixCount;       // 4, 8, 0x10, 0x30, 0x38, 0x3a, 0x3c
};
class ResModel {                                                           // 0x78 bytes
public:
    BindResult BindTexture(TextureBindCallback callback, void* userData); void ReleaseTexture();       // 0x112d2a0, 0x112d320
    void Setup(gfx::detail::Device* device); void Setup(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset); void Cleanup(gfx::detail::Device* device);        // 0x112d370, 0x112d430, 0x112d510
    int GetVertexCount() const { return vertexCount; } int GetShapeCount() const { return shapeCount; } int GetMaterialCount() const { return materialCount; }
    ResVertex* GetVertex(int i) const { return &vertices[i]; } ResShape* GetShape(int i) const { return &shapes[i]; } ResMaterial* GetMaterial(int i) const { return &materials[i]; }
    u64 p0[3]; const ResSkeleton* skeleton; ResVertex* vertices; ResShape* shapes; const ResDic* shapeDic; ResMaterial* materials; u64 p40; const ResDic* materialDic; u64 p50[3]; u16 vertexCount, shapeCount, materialCount, p6e; u64 p70;       // 0x18, 0x20, 0x28, 0x30, 0x38, 0x68, 0x6a, 0x6c
};
struct ResShaderParamAnim { const BinString* name; u16 beginCurve, floatCurveCount, intCurveCount, beginConstant, constantCount; s16 paramIndex; };        // 0x18 bytes: 8, 0xa, 0xc, 0xe, 0x10, 0x12
struct ResAnimConstant { u32 targetOffset; int value; };
struct ResTexturePatternAnim { const BinString* name; u16 curveIndex, constantIndex; s8 paramIndex, pad[3]; };        // 0x10 bytes: 8
class ResPerMaterialAnim {
public:
    template <bool UseCache> void EvalShaderParamAnim(void* result, float frame, const s16* bindTable, AnimFrameCache* cache) const;        // 0x112be70, 0x112bd10
    template <bool UseCache> void EvalTexturePatternAnim(int* result, float frame, const s16* bindTable, AnimFrameCache* cache) const;    // 0x112c060, 0x112bfa0
    template <bool UseCache> void EvalVisibilityAnim(int* result, float frame, AnimFrameCache* cache) const;       // 0x112c170, 0x112c120
    bool HasVisibilityAnim() const { return static_cast<s16>(visibilityCurveIndex) != BindIndex_NotBound || static_cast<s16>(visibilityConstantIndex) != BindIndex_NotBound; }
    int GetShaderParamAnimCount() const { return shaderParamAnimCount; } int GetTexturePatternAnimCount() const { return texturePatternAnimCount; } const ResAnimCurve* GetCurve(int i) const { return &curves[i]; }
    const BinString* name; const ResShaderParamAnim* shaderParamAnims; const ResTexturePatternAnim* texturePatternAnims; const ResAnimCurve* curves; const ResAnimConstant* constants; u16 beginShaderParamCurve, beginTexturePatternCurve, beginVisibilityCurve, visibilityCurveIndex, visibilityConstantIndex, shaderParamAnimCount, texturePatternAnimCount, constantCount; u64 p38;       // 0, 8, 0x10, 0x18, 0x20, 0x28, 0x2a, 0x2c, 0x2e, 0x30, 0x32, 0x34
};
class ResMaterialAnim {                                                    // 0x70 bytes
public:
    BindResult BindTexture(TextureBindCallback callback, void* userData); void ReleaseTexture();       // 0x112c1d0, 0x112c2b0
    int GetTextureCount() const { return textureCount; }
    int GetFrameCount() const { return frameCount; } bool IsLooped() const { return (flag & AnimFlag_PlayPolicyLoop) != 0; } int GetPerMaterialAnimCount() const { return perMaterialAnimCount; } int GetCurveCount() const { return curveCount; }
    u32 signature; u16 flag, p6; u64 p8[3]; const u16* bindIndices; const ResPerMaterialAnim* perMaterialAnims; const gfx::detail::TextureView** textures; const BinString* const* textureNames; u64 p40[2]; gfx::detail::DescriptorSlot* textureSlots; int frameCount, p5c; u16 p60, perMaterialAnimCount, curveCount, p66; u32 p68; u16 textureCount, p6e;       // 4, 0x20, 0x28, 0x30, 0x38, 0x50, 0x58, 0x62, 0x64, 0x6c
};

struct CameraAnimResult { float nearZ, farZ, aspect, fovy; util::Float3 position, rotate; float twist; };        // 0x2c bytes
class ResCameraAnim {
public:
    void Initialize(CameraAnimResult* result) const; void Evaluate(CameraAnimResult* result, float frame) const; void Evaluate(CameraAnimResult* result, float frame, AnimFrameCache* cache) const;     // 0x112d5d0, 0x112d600, 0x112d690
    int GetCurveCount() const { return curveCount; } const ResAnimCurve* GetCurve(int i) const { return &curves[i]; }
    int GetFrameCount() const { return frameCount; } bool IsLooped() const { return (flag & AnimFlag_PlayPolicyLoop) != 0; }
    u32 signature; u16 flag, p6; u64 p8; const ResAnimCurve* curves; const CameraAnimResult* baseValue; u64 p20[2]; int frameCount, p34; u16 p38; u8 curveCount;                             // 4, 0x10, 0x18, 0x30, 0x3a
};
struct ResBone { u64 p0[5]; u16 index, parentIndex, smoothMatrixIndex, rigidMatrixIndex; u16 billboardIndex, p32; u32 flag; util::Float3 scale; util::Float4 rotate; util::Float3 translate; };           // 0x28, 0x2a, 0x34, 0x38, 0x44, 0x54
struct BoneAnimResult { u32 flag; util::Float3 scale, translate; u32 pad1c; util::Float4 rotate; };            // 0, 4, 0x10, 0x20
class ResBoneAnim {
public:
    enum { Flag_BaseScale = 1 << 3, Flag_BaseRotate = 1 << 4, Flag_BaseTranslate = 1 << 5, Flag_SegmentMask = 0x7000, Flag_TransformMask = 0xf800000 };
    void Initialize(BoneAnimResult* result, const ResBone* bone) const; void Evaluate(BoneAnimResult* result, float frame) const; void Evaluate(BoneAnimResult* result, float frame, AnimFrameCache* cache) const;       // 0x112dee0, 0x112dfa0, 0x112e030
    int GetCurveCount() const { return curveCount; } const ResAnimCurve* GetCurve(int i) const { return &curves[i]; }
    const BinString* name; const ResAnimCurve* curves; const float* baseValues; u64 p18[2]; u32 flag; u16 beginCurve; u8 curveCount, beginBaseTranslate; u64 p30;      // 0x38 bytes: 0, 8, 0x10, 0x28, 0x2c, 0x2e
};
class ResSkeletalAnim {
public:
    enum { Flag_RotateModeShift = 12 };
    int GetFrameCount() const { return frameCount; } int GetCurveCount() const { return curveCount; } int GetBoneAnimCount() const { return boneAnimCount; } bool IsLooped() const { return (flag & AnimFlag_PlayPolicyLoop) != 0; } int GetRotateMode() const { return flag >> Flag_RotateModeShift & 7; }
    u32 signature, flag; u64 p8[3]; const u16* bindIndices; const ResBoneAnim* boneAnims; u64 p30[2]; int frameCount, curveCount; u32 p48; u16 boneAnimCount;      // 4, 0x20, 0x28, 0x40, 0x44, 0x4c
};
struct ResKeyShapeAnim { const BinString* name; s8 curveIndex, subBindIndex, pad[6]; };                  // 0x10 bytes: 8
class ResVertexShapeAnim {
public:
    void Initialize(float* result) const; void Evaluate(float* result, float frame, const s8* bindTable) const; void Evaluate(float* result, float frame, const s8* bindTable, AnimFrameCache* cache) const;        // 0x112de60, 0x112dd00, 0x112ddb0
    int GetKeyShapeAnimCount() const { return keyShapeAnimCount; } const ResAnimCurve* GetCurve(int i) const { return &curves[i]; }
    const BinString* name; const ResAnimCurve* curves; const float* baseValues; const ResKeyShapeAnim* keyShapeAnims; u16 curveCount, keyShapeAnimCount; int beginCurve, beginKeyShapeAnim; u32 pad;       // 0, 8, 0x10, 0x18, 0x20, 0x22, 0x24, 0x28
};
class ResShapeAnim {
public:
    int GetFrameCount() const { return frameCount; } bool IsLooped() const { return (flag & AnimFlag_PlayPolicyLoop) != 0; } int GetVertexShapeAnimCount() const { return vertexShapeAnimCount; } int GetCurveCount() const { return curveCount; }
    u32 signature; u16 flag, p6; u64 p8[3]; const u16* bindIndices; const ResVertexShapeAnim* vertexShapeAnims; u64 p30[2]; int frameCount, p44; u16 p48, vertexShapeAnimCount, p4c, curveCount;       // 4, 0x20, 0x28, 0x40, 0x4a, 0x4e
};
class ResFile : public util::BinaryFileHeader {
public:
    static ResFile* ResCast(void* p); void Unrelocate();                   // 0x112a9e0, 0x112a9a0
    BindResult BindTexture(TextureBindCallback callback, void* userData); void ReleaseTexture();       // 0x112aa20, 0x112aae0
    void Setup(gfx::detail::Device* device); void Setup(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size); void Cleanup(gfx::detail::Device* device);       // 0x112ab60, 0x112ac00, 0x112ac90
    int GetModelCount() const { return modelCount; } int GetMaterialAnimCount() const { return materialAnimCount; } ResModel* GetModel(int i) const { return &models[i]; } ResMaterialAnim* GetMaterialAnim(int i) const { return &materialAnims[i]; }
    u64 header[4]; u64 p20; ResModel* models; u64 p30[7]; ResMaterialAnim* materialAnims; u64 p70[7]; gfx::detail::MemoryPool* memoryPool; gfx::detail::MemoryPoolInfo* memoryPoolInfo; u64 pb8[4]; u32 pd8; u16 modelCount, pde, pe0, pe2, materialAnimCount;      // 0x28, 0x68, 0xa8, 0xb0, 0xdc, 0xe4
};

// How much memory an object needs: blocks are put behind each other.
struct MemoryBlock { MemoryBlock() { Initialize(); } void Initialize() { size = 0; alignment = 8; bias = 0; offset = -1; } template <class T> T* Get(void* buffer) const { return buffer != nullptr && size > 0 ? reinterpret_cast<T*>(static_cast<u8*>(buffer) + offset) : nullptr; } void* Get(void* buffer) const { return buffer != nullptr && size > 0 ? static_cast<u8*>(buffer) + offset : nullptr; } size_t size, alignment, bias; ptrdiff_t offset; };        // 0x20 bytes
struct MemoryLayout {
    void Clear() { size = 0; alignment = 0; }
    void Initialize() { size = 0; alignment = 8; }
    void Append(MemoryBlock* block) { if (block->size > 0) { alignment = alignment < block->alignment ? block->alignment : alignment; block->offset = util::AlignUp(block->bias + size, block->alignment) - block->bias; size = block->offset + block->size; } }
    size_t size, alignment;
};
typedef float (*PlayPolicy)(float frame, float start, float end, void* userData);
class AnimFrameCtrl {                                                      // 0x20 bytes
public:
    static float PlayOneTime(float frame, float start, float end, void* userData); static float PlayLoop(float frame, float start, float end, void* userData);       // 0x11273a0, 0x11273c0
    void Initialize(float s, float e, PlayPolicy policy) { frame = s; startFrame = s; endFrame = e; step = 1.0f; playPolicy = policy; userData = nullptr; }
    float GetFrame() const { return frame; }
    static const float InvalidFrame;                                       // 0x170b0e8
    float frame, startFrame, endFrame, step; PlayPolicy playPolicy; void* userData;
};
class AnimBindTable {                                                      // 0x10 bytes
public:
    enum { Flag_Bound = 1, NotBound = 0x7fff, IndexMask = 0x7fff, AnimIndexShift = 15, AnimIndexMask = IndexMask << AnimIndexShift, FlagShift = 30, FlagMask = 3 << FlagShift };       // the lower half: which part of the model an animation moves; the upper half: which animation moves a part
    void Initialize(u32* table, int maxCount); void ClearAll(int targetCount); void BindAll(const u16* bindIndices);        // 0x1127440, 0x1127460, 0x1127510
    void Bind(int animIndex, int targetIndex) { table[animIndex] &= AnimIndexMask; table[animIndex] |= targetIndex & IndexMask; table[targetIndex] &= ~AnimIndexMask; table[targetIndex] |= animIndex << AnimIndexShift & AnimIndexMask; }
    void Unbind(int animIndex, int targetIndex) { table[animIndex] |= ~AnimIndexMask; table[targetIndex] |= AnimIndexMask; }
    int GetTargetIndex(int animIndex) const { return table[animIndex] & IndexMask; } int GetAnimIndex(int targetIndex) const { return table[targetIndex] >> AnimIndexShift & IndexMask; }
    bool IsCalculationEnabled(int animIndex) const { return (table[animIndex] >> FlagShift & 1) == 0; } bool IsApplyEnabled(int animIndex) const { return (table[animIndex] >> FlagShift & 2) == 0; }
    bool IsBound() const { return (flag & Flag_Bound) != 0; } void SetBound() { flag |= Flag_Bound; } void ClearBound() { flag &= ~Flag_Bound; } int GetAnimCount() const { return animCount; } void SetAnimCount(int count) { animCount = static_cast<u16>(count); }
    u32* table; u16 flag, maxCount, animCount, targetCount;                // 0, 8, 0xa, 0xc, 0xe
};
class AnimContext {                                                        // 0x18 bytes
public:
    void Initialize(AnimFrameCache* caches, int maxCurveCount);            // 0x11275a0
    void SetCurveCount(int count) { curveCount = count; lastFrame = AnimFrameCtrl::InvalidFrame; InitializeCaches(); }
    bool IsCacheValid() const { return curveCount > 0 && curveCount <= maxCurveCount; }
    void InitializeCaches() { if (IsCacheValid()) { for (int i = 0; i < curveCount; ++i) { caches[i].Initialize(); } } }
    void Reset() { lastFrame = AnimFrameCtrl::InvalidFrame; InitializeCaches(); }
    AnimFrameCache* caches; int maxCurveCount, curveCount; float lastFrame;        // 0, 8, 0xc, 0x10
};
class AnimObj {                                                            // 0x50 bytes
public:
    AnimObj() : frameCtrl(&defaultFrameCtrl) {}
    virtual ~AnimObj() {} virtual void ClearResult() = 0; virtual void Calculate() = 0;
    void ResetFrameCtrl(int frameCount, bool isLooped);                    // 0x11275c0
    bool IsFrameChanged() const { return context.lastFrame != frameCtrl->GetFrame(); } void UpdateLastFrame() { context.lastFrame = frameCtrl->GetFrame(); }
    AnimFrameCtrl* frameCtrl; AnimFrameCtrl defaultFrameCtrl; AnimContext context; void* result;       // 8, 0x10, 0x30, 0x48
};
class ModelObj;
class ModelAnimObj : public AnimObj {                                      // 0x68 bytes
public:
    enum BindFlag { BindFlag_Enabled, BindFlag_CalculationDisabled, BindFlag_ApplyDisabled, BindFlag_Disabled };
    virtual BindResult Bind(const ResModel* model) = 0; virtual BindResult Bind(const ModelObj* model) = 0; virtual void BindFast(const ResModel* model) = 0; virtual void ApplyTo(ModelObj* model) const = 0;
    void SetBindFlag(int targetIndex, BindFlag flag);                      // 0x1127600
    void* memory; AnimBindTable bindTable;                                 // 0x50, 0x58
};
class CameraAnimObj : public AnimObj {
public:
    struct InitializeArgument { void CalculateMemorySize(); int maxCurveCount; bool isContextEnabled, isContextAvailable; MemoryLayout layout; MemoryBlock resultBlock, cacheBlock; };       // 0x112e0b0; 0, 4, 5, 8, 0x18, 0x38
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize); void SetResource(const ResCameraAnim* resource);       // 0x112e130, 0x112e210
    virtual void ClearResult(); virtual void Calculate();                  // 0x112e2a0, 0x112e2b0
    CameraAnimResult* GetResult() { return static_cast<CameraAnimResult*>(result); }
    void* memory; void* p58; const ResCameraAnim* resource;                // 0x50, 0x60
};
class MaterialObj;
class MaterialAnimObj : public ModelAnimObj {
public:
    struct InitializeArgument { void CalculateMemorySize(); int maxMaterialAnimCount, maxMaterialCount, maxSubBindCount, maxTextureCount, maxCurveCount; bool isContextEnabled, isContextAvailable; MemoryLayout layout; MemoryBlock resultBlock, bindTableBlock, subBindTableBlock, cacheBlock, textureBlock, textureSlotBlock; };       // 0x1127640; 0x14, 0x15, 0x18, 0x28, 0x48, 0x68, 0x88, 0xa8, 0xc8
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize); void SetResource(const ResMaterialAnim* resource);     // 0x1127780, 0x1127970
    virtual void ClearResult(); virtual void Calculate(); virtual BindResult Bind(const ResModel* model); virtual BindResult Bind(const ModelObj* model); virtual void BindFast(const ResModel* model); virtual void ApplyTo(ModelObj* model) const;       // empty, 0x1128330, 0x1127a80, 0x1128050, 0x1128080, 0x1128570
    BindResult SubBind(const ResPerMaterialAnim* anim, const ResMaterial* material, int beginBind); void SubApply(MaterialObj* material, const ResPerMaterialAnim* anim, int beginBind) const;      // 0x1127d30, 0x11286b0
    int* GetResult() const { return static_cast<int*>(result); }
    const ResMaterialAnim* resource; const ResPerMaterialAnim* perMaterialAnims; int maxMaterialCount, maxSubBindCount, maxTextureCount, maxCurveCount; s16* subBindTable; const gfx::detail::TextureView** textures; gfx::detail::DescriptorSlot* textureSlots;       // 0x68, 0x70, 0x78, 0x7c, 0x80, 0x84, 0x88, 0x90, 0x98
};
class ShapeAnimObj : public ModelAnimObj {
public:
    struct InitializeArgument { void CalculateMemorySize(); int maxVertexShapeAnimCount, maxShapeCount, maxKeyShapeAnimCount, maxCurveCount; bool isContextEnabled, isContextAvailable; MemoryLayout layout; MemoryBlock resultBlock, bindTableBlock, subBindTableBlock, cacheBlock; };       // 0x112e820; 0x10, 0x11, 0x18, 0x28, 0x48, 0x68, 0x88
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize); void SetResource(const ResShapeAnim* resource);        // 0x112e920, 0x112eaa0
    virtual void ClearResult(); virtual void Calculate(); virtual BindResult Bind(const ResModel* model); virtual BindResult Bind(const ModelObj* model); virtual void BindFast(const ResModel* model); virtual void ApplyTo(ModelObj* model) const;       // 0x112ef90, 0x112f220, 0x112eb40, 0x112eff0, 0x112f020, 0x112f350
    BindResult SubBind(const ResVertexShapeAnim* anim, const ResShape* shape);       // 0x112ede0
    float* GetResult() const { return static_cast<float*>(result); }
    const ResShapeAnim* resource; const ResVertexShapeAnim* vertexShapeAnims; int maxShapeCount, maxKeyShapeAnimCount; s8* subBindTable;       // 0x68, 0x70, 0x78, 0x7c, 0x80
};
struct Sphere; struct Aabb; class ViewVolume; struct CullingContext { int subMeshIndex, p4, drawIndex, drawCount; };
class ShapeObj {                                                           // 0x70 bytes
public:
    enum { Flag_BlockBufferValid = 1, Flag_BlendWeightChanged = 2, Flag_DynamicVertexBufferValid = 4, Flag_KeyShapeMask = 3 << 2 };
    ShapeObj() : resource(nullptr), flag(0), viewCount(0), isViewDependent(0), blockViewCount(0), bufferingCount(0), memoryPool(nullptr), memoryOffset(0), uniformBlocks(nullptr), blendWeights(nullptr), blendWeightValid(nullptr), bounding(nullptr), subMeshBounding(nullptr), dynamicVertexBuffers(nullptr), userArea(nullptr), userAreaSize(0), userPtr(nullptr), memory(nullptr) {}
    bool IsBlockBufferValid() const { return (flag & Flag_BlockBufferValid) != 0; } bool IsViewDependent() const { return isViewDependent != 0; } const Sphere* GetBounding(int view) const;
    struct InitializeArgument {                                            // 0x130 bytes
        explicit InitializeArgument(const ResShape* r) : resource(r), viewCount(1), isViewDependent(false), isBoundingEnabled(false), userAreaSize(0) { layout.Clear(); } void CalculateMemorySize(); void CalculateDynamicVertexBufferSize();        // 0x1130e60, 0x1131180
        const ResShape* resource; int bufferingCount, viewCount; bool isViewDependent, isBoundingEnabled; size_t userAreaSize; MemoryLayout layout; MemoryBlock subMeshBoundingBlock, uniformBlockBlock, blendWeightBlock, blendWeightValidBlock, boundingBlock, dynamicBufferPointerBlock, dynamicBufferBlock, userAreaBlock;       // 0, 8, 0xc, 0x10, 0x11, 0x18, 0x20, 0x30 ... 0x110
    };
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize); void SetupDynamicVertexBufferArray(void* buffer, const InitializeArgument& argument); void ClearBlendWeights(); void InitializeBounding();       // 0x1131310, 0x1131680, 0x11317b0
    size_t GetBlockBufferAlignment(gfx::detail::Device* device) const; size_t CalculateBlockBufferSize(gfx::detail::Device* device) const;         // 0x1131880, 0x11318d0
    void SetupUniformBlock(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset); void SetupDynamicVertexBuffer(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset);       // 0x1131a00, 0x1131ba0
    bool SetupBlockBuffer(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size); void CleanupBlockBuffer(gfx::detail::Device* device);       // 0x1132150, 0x1132220
    void CalculateKeyShape(int bufferIndex); void CalculateBounding(const class SkeletonObj* skeleton, int viewIndex); void CalculateSubMeshBounding(const class SkeletonObj* skeleton, int meshIndex);       // 0x1131da0, 0x1132380, 0x11326b0
    void CalculateShape(int viewIndex, const util::Matrix4x3fType& matrix, int bufferIndex);         // 0x1132880
    bool TestSubMeshIntersection(CullingContext* context, const ViewVolume& volume, int meshIndex) const;       // 0x11329a0
    void SetBlendWeight(int keyShape, float weight) { blendWeights[keyShape] = weight; flag |= Flag_BlendWeightChanged; blendWeightValid[keyShape >> 5] |= 1 << (keyShape & 31); }
    static size_t GetUniformBlockSize() { return 0x100; }
    const ResShape* resource; u32 flag; u8 viewCount, isViewDependent, blockViewCount, bufferingCount; gfx::detail::MemoryPool* memoryPool; ptrdiff_t memoryOffset; gfx::detail::Buffer* uniformBlocks; float* blendWeights; u32* blendWeightValid; Sphere* bounding; Aabb* subMeshBounding; gfx::detail::Buffer** dynamicVertexBuffers; void* userArea; size_t userAreaSize; void* userPtr; void* memory;       // 8, 0xc, 0xd, 0xe, 0xf, 0x10, 0x18, 0x20, 0x28, 0x30, 0x38 (two per mesh or view), 0x40, 0x48, 0x50, 0x58, 0x60, 0x68
};
inline int CountOnes(u32 x) { x = (x & 0x55555555) + (x >> 1 & 0x55555555); x = (x & 0x33333333) + (x >> 2 & 0x33333333); x = (x & 0x0f0f0f0f) + (x >> 4 & 0x0f0f0f0f); x = (x & 0x00ff00ff) + (x >> 8 & 0x00ff00ff); return (x & 0x0000ffff) + (x >> 16 & 0x0000ffff); }
inline int CountLeadingZeros(u32 x) { x |= x >> 1; x |= x >> 2; x |= x >> 4; x |= x >> 8; x |= x >> 16; return CountOnes(~x); }
// Which parameters changed: one set of bits that is written, and one per buffer that says what the buffer has not got yet (name is a guess).
struct DirtyFlagSet {                                                      // 0x20 bytes
    DirtyFlagSet() : words(nullptr), bufferWords(nullptr), bufferCount(0), wordCount(0), bitCount(0), isDirty(0), dirtyBuffers(0) {}
    static int GetWordCount(int bits) { return (bits + 31) >> 5; } static int GetMemorySize(int bits, int buffers) { return static_cast<int>(sizeof(u32)) * GetWordCount(bits) * (buffers > 1 ? buffers + 1 : 1); }
    void Initialize(int bits, int buffers, void* memory, size_t memorySize); void Flush();        // 0x1129600, 0x1129650
    void Set(int i) { words[i >> 5] |= 1 << (i & 31); isDirty |= 1; }
    static void Fill(u32* p, u32 value, int count) { for (; count > 0; --count) { *p++ = value; } }
    void Clear() { Fill(words, 0, wordCount); isDirty &= ~1; }
    u32* GetBufferWords(int buffer) const { return &bufferWords[wordCount * buffer]; }
    const u32* TakeBufferWords(int buffer) { dirtyBuffers &= ~(1 << buffer); return GetBufferWords(buffer); } void ClearAll() { Clear(); if (bufferCount > 1) { for (int i = 0; i < bufferCount; ++i) { ClearBuffer(i); } } }
    void ClearBuffer(int buffer) { Fill(GetBufferWords(buffer), 0, wordCount); }
    u32 *words, *bufferWords; int bufferCount, wordCount, bitCount; u8 isDirty, dirtyBuffers, pad[2];       // 0, 8, 0x10, 0x14, 0x18, 0x1c, 0x1d
};
class MaterialObj {                                                        // 0x80 bytes
public:
    struct InitializeArgument { explicit InitializeArgument(ResMaterial* r) : resource(r) { layout.Clear(); } void CalculateMemorySize(); ResMaterial* resource; int bufferingCount, pc; MemoryLayout layout; MemoryBlock dirtyFlagBlock, sourceParamBlock, textureBlock, uniformBlockBlock, textureSlotBlock; };       // 0x1128a50; 0, 8, 0x10, 0x20 ...
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize); void InitializeDependPointer();       // 0x1128b70, 0x1128d70
    size_t CalculateBlockBufferSize(gfx::detail::Device* device) const; void SetupBlockBufferImpl(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset);       // 0x1128e50, 0x1128ed0
    void ResetDirtyFlags(); void Calculate(int bufferIndex); void ConvertShaderParams(void* dest, const u32* changed) const;       // 0x1129100, 0x1129310, 0x1129460
    bool IsBlockBufferValid() const { return (flag & 1) != 0; }
    gfx::detail::Buffer* GetUniformBlock(int i) const { if (!IsBlockBufferValid()) { return nullptr; } gfx::detail::Buffer* block = &uniformBlocks[i]; return uniformBlocks != nullptr ? block : nullptr; }
    size_t GetBlockBufferAlignment(gfx::detail::Device* device) const; bool SetupBlockBuffer(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size); void CleanupBlockBuffer(gfx::detail::Device* device);       // 0x1128df0, 0x11291c0, 0x1129280
    typedef void (*TextureCallback)(MaterialObj* material, int index);
    void MarkChanged(int i) { if (resource->shaderParams[i].offset < 0) { return; } dirtyFlags.Set(i); }
    void* EditShaderParam(int i) { const ResShaderParam* param = &resource->shaderParams[i]; MarkChanged(i); MarkChanged(param->dependIndex); return static_cast<u8*>(sourceParams) + param->sourceOffset; }
    void SetTexture(int i, const gfx::detail::TextureView* view, gfx::detail::DescriptorSlot slot) { const gfx::detail::TextureView* oldView = textures[i]; const gfx::detail::DescriptorSlot* oldSlot = &textureSlots[i]; textures[i] = view; textureSlots[i] = slot; if (textureCallback != nullptr && (oldView != view || memcmp(oldSlot, &textureSlots[i], sizeof(*oldSlot)) != 0)) { textureCallback(this, i); } }
    MaterialObj() : resource(nullptr), flag(0), bufferingCount(0), memoryPool(nullptr), memoryOffset(0), uniformBlocks(nullptr), sourceParams(nullptr), textures(nullptr), textureSlots(nullptr), uniformBlockSize(0), convertUserData(nullptr), memory(nullptr), textureCallback(nullptr) {}
    ResMaterial* resource; u16 flag; u8 bufferingCount, pb; u32 pc; DirtyFlagSet dirtyFlags; gfx::detail::MemoryPool* memoryPool; ptrdiff_t memoryOffset; gfx::detail::Buffer* uniformBlocks; void* sourceParams; const gfx::detail::TextureView** textures; gfx::detail::DescriptorSlot* textureSlots; size_t uniformBlockSize; const void* convertUserData; void* memory; TextureCallback textureCallback;       // 0, 8, 0xa, 0x10, 0x40, 0x48, 0x50, 0x58, 0x78
};
struct LocalMatrix { u32 flag; u32 pad[3]; util::Vector3fType scale; util::Matrix4x3fType matrix; };         // 0, 0x10, 0x20; 0x60 bytes
struct CalculateWorldCallbackArg { int* boneIndex; int targetBone; };                  // the callback may change the place of the loop
struct CalculateWorldMatrixArg { util::Matrix4x3fType* world; util::Vector3fType* scale; LocalMatrix* local; };
class ICalculateWorldCallback { public: virtual ~ICalculateWorldCallback() {} virtual void Exec(const CalculateWorldCallbackArg& argument, const CalculateWorldMatrixArg& matrix) = 0; };
class SkeletonObj {                                                        // the bones of a model that is in use; 0x80 bytes
public:
    SkeletonObj() : resource(nullptr), flag(0), bufferingCount(0), bones(nullptr), localMatrices(nullptr), worldMatrices(nullptr), scales(nullptr), memoryPool(nullptr), memoryOffset(0), uniformBlocks(nullptr), uniformBlockSize(0), boneCount(0), callbackBone(0), callback(nullptr), originalLocalMatrices(nullptr), originalWorldMatrices(nullptr), userPtr(nullptr), memory(nullptr) {}
    bool IsBlockBufferValid() const { return (flag & Flag_BlockBufferValid) != 0; } int GetBoneCount() const { return boneCount; } const ResBone* GetBone(int i) const { return &bones[i]; } const util::Matrix4x3fType* GetWorldMatrices() const { return worldMatrices; }
    enum { Flag_BlockBufferValid = 1 << 0, Flag_ScaleShift = 8, Flag_ScaleMask = 3 << 8, Flag_RotateMask = 7 << 12, Flag_LocalMask = 0xf870000 };
    struct InitializeArgument { explicit InitializeArgument(const ResSkeleton* r) : resource(r) { layout.Clear(); } void CalculateMemorySize(); const ResSkeleton* resource; int bufferingCount; MemoryLayout layout; MemoryBlock worldMatrixBlock, localMatrixBlock, scaleBlock, uniformBlockBlock; };        // 0x1139ea0; 0, 8, 0x10, 0x20, 0x40, 0x60, 0x80
    
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize); void ClearLocalMatrices();       // 0x1139fa0, 0x113a0a0
    size_t GetBlockBufferAlignment(gfx::detail::Device* device) const; size_t CalculateBlockBufferSize(gfx::detail::Device* device) const;       // 0x113a510, 0x113a580
    void SetupBlockBufferImpl(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset); bool SetupBlockBuffer(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size); void CleanupBlockBuffer(gfx::detail::Device* device);        // 0x113a620, 0x113a760, 0x113a850
    void CalculateWorldMatrices(const util::Matrix4x3fType& base); void CalculateSkeleton(int bufferIndex);        // 0x113acc0, 0x113ad10
    void CalculateBillboardMatrix(util::Matrix4x3fType* out, const util::Matrix4x3fType& view, int boneIndex, bool combinesWorld) const;       // 0x113a8e0
    int GetMatrixCount() const { return resource->smoothMatrixCount + resource->rigidMatrixCount; } size_t GetUniformBlockSize() const { return sizeof(float) * 12 * GetMatrixCount(); }
    template <int ScaleMode> void CalculateWorldImpl(const util::Matrix4x3fType& base); template <int ScaleMode> void CalculateWorldWithCallbackImpl(const util::Matrix4x3fType& base);
    static void (SkeletonObj::* const s_CalculateWorld[])(const util::Matrix4x3fType& base); static void (SkeletonObj::* const s_CalculateWorldWithCallback[])(const util::Matrix4x3fType& base);
    const ResSkeleton* resource; u16 flag; u8 bufferingCount, pb; u32 pc; const struct ResBone* bones; LocalMatrix* localMatrices; util::Matrix4x3fType* worldMatrices; util::Vector3fType* scales; gfx::detail::MemoryPool* memoryPool; ptrdiff_t memoryOffset; gfx::detail::Buffer* uniformBlocks; size_t uniformBlockSize; u16 boneCount; s16 callbackBone; u32 p54; ICalculateWorldCallback* callback; LocalMatrix* originalLocalMatrices; util::Matrix4x3fType* originalWorldMatrices; void* userPtr; void* memory;       // 8, 0xa, 0x10, 0x18, 0x20, 0x28, 0x30, 0x38, 0x40, 0x48, 0x50, 0x52, 0x58, 0x60, 0x68, 0x70, 0x78
};
class ModelObj {                                                           // 0x90 bytes; a model that is in use
public:
    enum { Flag_BlockBufferValid = 1 };
    struct InitializeArgument {                                            // 0x168 bytes
        void CalculateMemorySize();                                        // 0x1129730
        ResModel* resource; SkeletonObj* skeleton; int skeletonBufferingCount, shapeBufferingCount, materialBufferingCount, viewCount, boundingCount, p24; size_t shapeUserAreaSize; bool isBoundingEnabled; MemoryLayout layout; MemoryBlock skeletonBlock, shapeBlock, materialBlock, skeletonObjBlock, shapeObjBlock, materialObjBlock, boneVisibleBlock, materialVisibleBlock, boundingBlock;       // 0, 8, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x28, 0x30, 0x38, 0x48 ... 0x148
    };
    typedef void (*VisibilityCallback)(ModelObj* model, int index);
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize);       // 0x1129b00
    size_t GetBlockBufferAlignment(gfx::detail::Device* device) const; size_t CalculateBlockBufferSize(gfx::detail::Device* device) const;       // 0x112a0d0, 0x112a1c0
    bool SetupBlockBuffer(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size); void CleanupBlockBuffer(gfx::detail::Device* device);       // 0x112a2e0, 0x112a4b0
    void CalculateBounding(int viewIndex); void CalculateView(int viewIndex, const util::Matrix4x3fType& view, int bufferIndex); void CalculateShape(int bufferIndex);       // 0x112a590, 0x112a6d0, 0x112a870
    int GetShapeCount() const { return shapeCount; } int GetMaterialCount() const { return materialCount; } ShapeObj* GetShape(int i) const { return &shapes[i]; } MaterialObj* GetMaterial(int i) const { return &materials[i]; }
    bool IsBoneVisible(int i) const { return (boneVisible[i >> 5] >> (i & 31) & 1) != 0; } bool IsMaterialVisible(int i) const { return (materialVisible[i >> 5] >> (i & 31) & 1) != 0; } bool IsMaterialVisible(size_t i) const { return (materialVisible[static_cast<u32>(i) >> 5] >> (i & 31) & 1) != 0; }
    void SetBoneVisible(int i, bool visible) { bool old = IsBoneVisible(i); u32* word = &boneVisible[i >> 5]; int shift = i & 31; *word = (*word & ~(1 << shift)) | visible << shift; if (boneVisibilityCallback != nullptr && old != visible) { boneVisibilityCallback(this, i); } }
    void SetMaterialVisible(size_t i, bool visible) { const bool old = IsMaterialVisible(i); u32* word = &materialVisible[static_cast<u32>(i) >> 5]; const int shift = i & 31; *word = (*word & ~(1 << shift)) | visible << shift; if (materialVisibilityCallback != nullptr && old != visible) { materialVisibilityCallback(this, static_cast<int>(i)); } }
    void SetMaterialVisible(int i, bool visible) { bool old = IsMaterialVisible(i); u32* word = &materialVisible[i >> 5]; int shift = i & 31; *word = (*word & ~(1 << shift)) | visible << shift; if (materialVisibilityCallback != nullptr && old != visible) { materialVisibilityCallback(this, i); } }
    const ResModel* resource; u32 *boneVisible, *materialVisible; u8 viewCount, hasViewDependentShape; u16 flag; u32 p1c[5]; u16 shapeCount, materialCount; u32 p34; SkeletonObj* skeleton; ShapeObj* shapes; MaterialObj* materials; Sphere* bounding; void* userPtr; void* memory; gfx::detail::MemoryPool* memoryPool; ptrdiff_t memoryOffset; VisibilityCallback boneVisibilityCallback, materialVisibilityCallback; bool isSkinViewDependent; int boundingCount;       // 0, 8, 0x10, 0x18, 0x19, 0x1a, 0x30, 0x32, 0x38, 0x40, 0x48, 0x50, 0x58, 0x60, 0x68, 0x70, 0x78, 0x80, 0x88, 0x8c
};
class SkeletalAnimObj : public ModelAnimObj {
public:
    enum { Flag_RetargetingEnabled = 1 << 5, Flag_MirroringEnabled = 1 << 6, Flag_ModeMask = Flag_RetargetingEnabled | Flag_MirroringEnabled, Flag_ModeShift = 5 };
    struct InitializeArgument { void CalculateMemorySize(); int maxBoneCount, maxBoneAnimCount, maxCurveCount; bool isContextEnabled, isContextAvailable, isRetargetingEnabled; MemoryLayout layout; MemoryBlock resultBlock, bindTableBlock, cacheBlock, retargetBlock; };       // 0x1134db0; 0xc, 0xd, 0xe, 0x10, 0x20, 0x40, 0x60, 0x80
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize); void SetResource(const ResSkeletalAnim* resource);     // 0x1134ec0, 0x1134ff0
    virtual void ClearResult(); virtual void Calculate(); virtual BindResult Bind(const ResModel* model); virtual BindResult Bind(const ModelObj* model); virtual void BindFast(const ResModel* model); virtual void ApplyTo(ModelObj* model) const;       // 0x11354a0, 0x1135500, 0x11352e0, 0x1135350, 0x11353c0, 0x1135560
    BindResult Bind(const ResSkeleton* skeleton) { skeletonResource = skeleton; flag &= ~Flag_ModeMask; BindResult result = SubBind(skeleton); ClearResult(skeleton); return result; }
    BindResult SubBind(const ResSkeleton* skeleton); void ClearResult(const ResSkeleton* skeleton) { (this->*s_ClearResult[GetMode()])(skeleton); }        // 0x1135090
    int GetMode() const { return flag >> Flag_ModeShift & 3; } BoneAnimResult* GetResult() const { return static_cast<BoneAnimResult*>(result); }
    template <bool IsMirroring, bool IsRetargeting> void ClearResultImpl(const ResSkeleton* skeleton); template <bool IsMirroring, bool IsRetargeting> void CalculateImpl(); template <int RotateMode> void ApplyToImpl(SkeletonObj* skeleton) const;
    static void (SkeletalAnimObj::* const s_ClearResult[])(const ResSkeleton* skeleton); static void (SkeletalAnimObj::* const s_Calculate[])(); static void (SkeletalAnimObj::* const s_ApplyTo[])(SkeletonObj* skeleton) const;       // 0x1c5df90, 0x1c5dfd0, 0x1c5e010
    const ResSkeletalAnim* resource; const ResBoneAnim* boneAnims; int maxBoneAnimCount; u32 flag; float32x4_t* retargetRotations; const ResSkeleton* skeletonResource;        // 0x68, 0x70, 0x78, 0x7c, 0x80, 0x88
};
struct BlendedBone { float32x4_t scale, translate, rotate[2]; u32 flag; float weight; u64 p48; };                 // 0x50 bytes; the rotation is a quaternion or two axes of a matrix
struct SkeletonBlendCallbackArg { const SkeletalAnimObj* anim; int boneIndex; float weight; };
class ISkeletonBlendCallback { public: virtual ~ISkeletonBlendCallback() {} virtual void Exec(SkeletonBlendCallbackArg* argument) = 0; };
class SkeletonBlender {                                                    // blends the animations of a skeleton; names are guesses
public:
    enum { Flag_ScaleByPower = 1 << 0, Flag_UseQuaternion = 1 << 1, Flag_Cleared = 1 << 2, Flag_Normalized = 1 << 3 };
    struct InitializeArgument { void CalculateMemorySize(); int maxBoneCount; MemoryLayout layout; MemoryBlock resultBlock; };      // 0x1137980; 8, 0x18
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize); void ClearResult();       // 0x11379c0, 0x1137a20
    void Blend(SkeletalAnimObj* anim, float weight); void Blend(const BoneAnimResult* bone, int boneIndex, float weight); void ApplyTo(SkeletonObj* skeleton); void SetBlendFlag(u32 flag); void Normalize();       // 0x1137a50, 0x1137b00, 0x1137bb0, 0x1137c00, 0x1137c60
    template <int RotateMode, bool UsesQuaternion> void BlendImpl(const SkeletalAnimObj* anim, float weight); template <int RotateMode, bool UsesQuaternion> void BlendWithCallbackImpl(const SkeletalAnimObj* anim, float weight);
    template <int RotateMode, bool UsesQuaternion> void BlendBoneImpl(BlendedBone* bones, const BoneAnimResult* result, int boneIndex, float weight); template <bool IsScaleByPower, bool UsesQuaternion> void ApplyToImpl(SkeletonObj* skeleton);
    void ConvertToQuaternion(); void ConvertToMatrix();                    // 0x1137820, 0x11378a0
    static void (SkeletonBlender::* const s_Blend[])(const SkeletalAnimObj* anim, float weight); static void (SkeletonBlender::* const s_BlendBone[])(BlendedBone* bones, const BoneAnimResult* result, int boneIndex, float weight); static void (SkeletonBlender::* const s_ApplyTo[])(SkeletonObj* skeleton); static void (SkeletonBlender::* const s_Convert[])();       // 0x1c5e030, 0x1c5e0b0, 0x1c5e0f0, 0x1c5e130
    BlendedBone* bones; u16 maxBoneCount, boneCount; u32 flag; void* memory; ISkeletonBlendCallback* callback;        // 0, 8, 0xa, 0xc, 0x10, 0x18
};
}  // namespace g3d
}  // namespace nn
