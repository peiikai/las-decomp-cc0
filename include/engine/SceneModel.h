#pragma once
// Models as the engine draws them. The name RenderEntity is in the game's data; the other names are ours.
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <vector>

#include "actor/TypeInfo.h"
#include "engine/ResDic.h"
#include "engine/GraphicsFrame.h"
#include "engine/GraphicsResources.h"
#include "engine/Heap.h"
#include "engine/Signal.h"
#include "engine/UniformBlock.h"
#include "nn/Vector3f.h"

namespace nn { namespace util {
struct __attribute__((visibility("default"))) Quaternion {
    Vector3f::Lanes mValue;
    static const Quaternion ConstantIdentity;
};
extern __attribute__((visibility("default"))) const Vector3f cVectorOne __asm__("_ZN2nn4util8Vector3f11ConstantOneE");
}}  // namespace nn::util

namespace engine {

class RenderContext;
class ModelFile;

// A set of small numbers, as bits and as a list in the order they came in.
template <class T> struct NumberSet {   // size 0x20
    void add(long number) {
        const T value = number;
        if (!(mBits & 1ull << number)) mList.push_back(value);
        mBits = 1ull << number | mBits;
    }
    void remove(long number) {
        if (mBits & 1ull << number) {
            auto found = std::find(mList.begin(), mList.end(), T(number));
            if (found != mList.end()) mList.erase(found);
        }
        mBits &= ~(1ull << number);
    }
    void clear() {
        mBits = 0;
        mList.clear();
    }
    uint64_t mBits = 0;
    std::vector<T> mList;               // +0x08
};

class RenderEntityVisitor {
public:
    virtual void unknown0();
    virtual void unknown1();
    virtual void unknown2();
    virtual void visit(class SceneModel* model);        // +0x18
};

// Something that can be drawn: it is part of some views, and is drawn by some passes.
class RenderEntity : public std::enable_shared_from_this<RenderEntity> {        // vtable 0x1c346d0, size 0x60
public:
    ROOT_TYPE(RenderEntity)
    virtual ~RenderEntity() {}
    virtual void accept(RenderEntityVisitor* visitor) = 0;
    virtual void addView(long view) { mViews.add(view); }
    virtual void removeView(long view) { mViews.remove(view); }
    virtual int getView(int index) const { return mViews.mList[index]; }
    virtual long getViewCount() const { return int(mViews.mList.size()); }
    virtual void addPass(uint8_t pass) { mPasses.add(pass); }           // +0x48
    virtual void removePass(uint8_t pass) { mPasses.remove(pass); }
    virtual uint8_t getPass(int index) const { return mPasses.mList[index]; }
    virtual uint64_t getPasses() const { return mPasses.mBits; }        // +0x60
    virtual long getPassCount() const { return int(mPasses.mList.size()); }
    virtual void clearPasses() { mPasses.clear(); }                     // +0x70
    virtual const char* getName() const { return "RenderEntity"; }
    virtual void prepare(RenderContext& context) {}                     // +0x80

    int mUnknown18;
    NumberSet<int> mViews;              // +0x20
    NumberSet<uint8_t> mPasses;         // +0x40
};

// The slots of a shader program; six for each block, one per shader stage. -1: not used there.
struct ShaderSlots {                    // nn::g3d::ResShaderProgram, size 0x40
    const int* mTextures;
    const int* mUnknown8;
    const int* mConstants;              // +0x10
    const int* mStorage;                // +0x18
    uint8_t mUnknown20[0x20];
};
struct ShaderBlockInfo { uint8_t mUnknown0[0x1a]; uint16_t mSize; uint8_t mUnknown1c[4]; };
inline int findName(const nn::util::ResDic* names, const char* name) { return names ? names->find(name) : -1; }
struct ShadingInfo {                    // nn::g3d::ResShadingModel
    uint8_t mUnknown0[0x20];
    const nn::util::ResString* const* mTextureNames;                // +0x20: of a view's block, by texture
    const nn::util::ResDic* mTextureSlots;          // +0x28: of a view's block
    uint8_t mUnknown30[0x10];
    const nn::util::ResDic* mSamplerNames;          // +0x40
    const nn::util::ResDic* mSamplerIndices;        // +0x48: of a view's block
    uint8_t mUnknown50[8];
    const ShaderBlockInfo* mBlocks;     // +0x58
    const nn::util::ResDic* mBlockNames;            // +0x60
    uint8_t mUnknown68[0x10];
    const nn::util::ResDic* mStorageNames;          // +0x78
    uint8_t mUnknown80[8];
    const ShaderSlots* mPrograms;       // +0x88
    uint8_t mUnknown90[0x50];
    int mProgram;                       // +0xe0
    uint8_t mUnknowne4[9];
    uint8_t mTextureCount;              // +0xed
    uint8_t mUnknownee[2];
    int8_t mViewBlock;                  // +0xf0
    int8_t mShapeBlock;                 // +0xf1
    int8_t mSkeletonConstants;          // +0xf2
    int8_t mMaterialBlock;              // +0xf3
    uint8_t mUnknownf4[3];
    int8_t mSkeletonBlock;              // +0xf7
};
struct BlockOwner {                     // a material or a shape as the renderers see it
    const ShadingInfo* mInfo;
    uint8_t mFlags;                     // +0x08: bit 0 is set when there is a block
    uint8_t mUnknown9[4];
    uint8_t mViewCount;                 // +0x0d: see getShapeBlock in ShapeBinding.h
    uint8_t mUnknowne[0x12];
    const uint8_t* mShapeBlocks;        // +0x20
    uint8_t mUnknown28[0x18];
    const nn::gfx::Buffer* mBlock;      // +0x40
    size_t mStorageSize;                // +0x48
    uint8_t mUnknown50[0x10];
    size_t mViewSize;                   // +0x60: of a view's block
};
struct MaterialShader {
    void bindSkeleton(nn::gfx::CommandBuffer* commands, int frame, const ShaderSlots* slots, const BlockOwner* skeleton) noexcept;    // 0xfdecd0
    virtual void unknown0();
    virtual void unknown1();
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    virtual void unknown5();
    virtual void unknown6();
    virtual int getEnvironmentBlock();  // +0x38
    uint8_t mUnknown8[0x28];
    const ShadingInfo* mInfo;           // +0x30
    uint8_t mUnknown38[8];
    const BlockOwner* mMaterial;        // +0x40
};
struct DrawMaterial {
    virtual void unknown0();
    virtual void unknown1();
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    virtual void unknown5();
    virtual void unknown6();
    virtual void unknown7();
    virtual void bind(nn::gfx::CommandBuffer* commands, int frame, const ShaderSlots* slots);       // +0x40
    const ShadingInfo* const* mInfo;    // +0x08
    uint8_t mUnknown10[0x18];
    const ShaderSlots* mSlots;          // +0x28: if it does not use the usual one
    uint8_t mUnknown30[8];
    MaterialShader* mShader;            // +0x38
};
struct EnvironmentTexture {             // size 0x90
    GpuPtr<GpuObject> getTexture() const { return mTexture; }
    GpuPtr<GpuObject> mTexture;
    uint8_t mUnknown8[0x78];
    int64_t mSampler[2];                // +0x80
};
struct EnvironmentTextures { uint8_t mUnknown0[0x28]; EnvironmentTexture mSpecular, mLocalSpecular; };
struct WaterTexture { void* mUnknown0; const uint8_t* mTexture; };
struct DrawTextures {
    uint8_t mUnknown0[0xb0];
    const EnvironmentTextures* mEnvironment;            // +0xb0
    uint8_t mUnknownb8[0x18];
    const uint8_t* mTexture;            // +0xd0
    const int64_t* mSampler;            // +0xd8
    uint8_t mUnknowne0[0x40];
    const struct DepthPicture* mDepth;  // +0x120
    const uint8_t* mDepthSampler;       // +0x128
    const WaterTexture *mWaterColor, *mWaterDepth;      // +0x130: for water
    const uint8_t *mWaterColorSampler, *mWaterDepthSampler;
    const WaterTexture* mReflection;    // +0x150
    const uint8_t* mReflectionSampler;
};
struct DepthPicture { void* mUnknown0; const uint8_t* mTexture; };

// What a shape renderer gets.
struct DrawShape {
    int mSubMesh;
    int mFrame;                         // +0x04
    const BlockOwner* mShape;           // +0x08
    const BlockOwner* mSkeleton;        // +0x10
    const BlockOwner* mView;            // +0x18
    DrawMaterial* mMaterial;            // +0x20
    const DrawTextures* mTextures;      // +0x28
    bool mRecorded;                     // +0x30: the commands stay the same
};

// A block of constants that is added to a renderer. All names are ours.
struct ShaderBlockSource {
    virtual void unknown0();
    virtual void unknown1();
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    virtual void unknown5();
    virtual const nn::gfx::Buffer* getBuffer(int frame);        // +0x30
    virtual size_t getSize();           // +0x38
    virtual const std::string& getName();                       // +0x40
};
struct ShaderSlots;
struct BlockIndex {                     // where a source goes in one shader
    const ShaderSlots* mSlots;
    ShaderBlockSource* mSource;
    int mIndex;
};
struct TextureIndex { int mSlot, mTexture; };

// Draws one shape of a model; it has command lists of its own.
class ShapeRenderer {                   // vtable 0x1c47250, size 0xa0
public:
    ROOT_TYPE(ShapeRenderer)
    ShapeRenderer();                    // 0x102ec80
    virtual ~ShapeRenderer();           // 0x102f040
    virtual void draw(nn::gfx::CommandBuffer* commands, struct DrawShape* shape);
    virtual void record(nn::gfx::CommandBuffer* commands, struct DrawShape* shape);
    virtual void bind(nn::gfx::CommandBuffer* commands, struct DrawShape* shape);
    virtual void drawShape(nn::gfx::CommandBuffer* commands, struct DrawShape* shape);

    std::vector<ShaderBlockSource*> mUnknown8;
    std::vector<ShaderBlockSource*> mUnknown20;
    void* mResource = nullptr;          // +0x38
    int mRecorded = 0;                  // +0x40: one bit per frame
    std::vector<GpuPtr<CommandList>> mCommandLists;     // +0x48: per frame
    bool mUnknown60 = false;
    std::vector<TextureIndex> mUnknown68;
    int mUnknown80 = -1;
    int mUnknown84 = -1;
    std::vector<BlockIndex> mUnknown88;
};

// For models that share one, and for water.
class SharedShapeRenderer : public ShapeRenderer {      // vtable 0x1c47e68
public:
    void record(nn::gfx::CommandBuffer* commands, struct DrawShape* shape);       // 0x10425b0
    void bind(nn::gfx::CommandBuffer* commands, struct DrawShape* shape);         // 0x1042c90
};
class DepthShapeRenderer : public ShapeRenderer {       // vtable 0x1c47958
public:
    DERIVED_TYPE(DepthShapeRenderer, ShapeRenderer)
    void record(nn::gfx::CommandBuffer* commands, struct DrawShape* shape);       // 0x103d570
    void bind(nn::gfx::CommandBuffer* commands, struct DrawShape* shape);         // 0x103d860
};
class OtherShapeRenderer : public ShapeRenderer {       // vtable 0x1c479a8
public:
    DERIVED_TYPE(OtherShapeRenderer, ShapeRenderer)
    void record(nn::gfx::CommandBuffer* commands, struct DrawShape* shape);       // 0x103db30
    void bind(nn::gfx::CommandBuffer* commands, struct DrawShape* shape);         // 0x103de20
};

struct ModelShapeInfo {                 // nn::g3d::ResShape
    uint8_t mUnknown0[0x18];
    const struct ModelMesh* mMesh;      // +0x18
    uint8_t mUnknown20[0x32];
    uint16_t mBone;                     // +0x52
    uint16_t mMaterial;
};
struct ModelMesh { uint8_t mUnknown0[0x34]; uint16_t mSubMeshCount; };
struct ModelShape {                     // nn::g3d::ShapeObj, size 0x70
    const ModelShapeInfo* mInfo;
    uint8_t mUnknown8[0x30];
    const Sphere* mBounds;              // +0x38
    const struct SubMeshBounds* mSubMeshBounds;     // +0x40
    uint8_t mUnknown48[0x28];
};
struct ModelSkeleton {                  // nn::g3d::SkeletonObj; only what is needed here
    int getBoneCount() const { return mBoneCount; }
    void setCallbackBone(const int& bone) { mCallbackBone = bone >= 0 && bone < getBoneCount() ? bone : -1; }
    uint8_t mUnknown0[0x50];
    uint16_t mBoneCount;                // +0x50
    int16_t mCallbackBone;              // +0x52: the next one that is told
    class BoneCallback* mCallback;      // +0x58
};
struct ModelMaterial {                  // what the game reads from a material, size 0x38
    int mUnknown0;
    int mBlend;                         // +0x04
    uint8_t mUnknown8[0x20];
    bool mShadow, mUnknown29, mUnknown2a, mUnknown2b, mWater;
    int mUnknown30, mUnknown34;
};
struct ModelData {                      // nn::g3d::ModelObj; only what is needed here
    void calculateView(int view, const void* matrix, int frame) noexcept;        // 0x112a6d0
    bool isBoneVisible(int i) const { return mBoneVisible[i / 32] & 1 << i; }
    bool isMaterialVisible(int i) const { return mMaterialVisible[i / 32] & 1 << i; }
    uint8_t mUnknown0[8];
    const uint32_t* mMaterialVisible;   // +0x08
    const uint32_t* mBoneVisible;       // +0x10
    uint8_t mUnknown18[0x18];
    uint16_t mShapeCount;               // +0x30
    struct ModelSkeleton* mSkeleton;    // +0x38
    const ModelShape* mShapes;          // +0x40
    uint8_t mUnknown48[8];
    const Sphere* mBounds;              // +0x50
    uint8_t mUnknown58[0x60];
    const ModelMaterial* mMaterials;    // +0xb8: per shape
};
class ModelResource : public GpuObject {
public:
    ModelData* mData;                   // +0x10
    uint8_t mUnknown18[0x30];
    void* mUnknown48;                   // +0x48: what the renderers need of it
};

// Where the bones are; for each frame.
class BoneBuffer {                      // vtable 0x1c350a8, size 0x48
public:
    BoneBuffer() {}
    virtual ~BoneBuffer();
    void initialize(int bones, int frames) noexcept;     // 0xfe5b40

    bool mUnknown8 = false;
    int mUnknownc = 0;
    int mBones = 1;                     // +0x10
    std::unique_ptr<float, void (*)(float*)> mMatrices{nullptr, nullptr};       // +0x18
    GpuPtr<GpuBuffer> mBuffer;          // +0x28
    std::vector<uint64_t> mUnknown30;
};

// One model of a loaded file; empty after a move.
struct ModelRef {               // size 0x18
    ModelRef() {}
    ModelRef(const ModelRef&) = default;
    ModelRef(ModelRef&& other) : mFile(std::move(other.mFile)), mResource(other.mResource) { other.mResource = nullptr; }
    ModelRef& operator=(const ModelRef&) = default;
    ModelRef& operator=(ModelRef&& other) {
        mFile = std::move(other.mFile);
        mResource = other.mResource;
        other.mResource = nullptr;
        return *this;
    }

    std::shared_ptr<ModelFile> mFile;
    const void* mResource = nullptr;
};
void loadModel(GpuPtr<ModelResource>* out, const ModelRef& model, int mode);      // 0xff5150
inline GpuPtr<ModelResource> loadModel(ModelRef model, int mode) {
    GpuPtr<ModelResource> result{Uninitialized()};
    loadModel(&result, model, mode);
    return result;
}

// Called after a bone was placed, so that somebody can move it.
struct BoneEvent { class SceneModel* mModel; int mFrame; };
struct BoneArgument { const int* mFrame; int mBone; };      // mBone: the bone, and which one asks next
using BoneSignal = Signal<void(const BoneEvent&)>;
using BoneSignalMap = std::map<int, std::unique_ptr<BoneSignal, void (*)(BoneSignal*)>>;
class BoneCallback {                    // vtable 0x1c47728
public:
    explicit BoneCallback(BoneSignalMap* signals) : mSignals(signals) {}
    virtual ~BoneCallback() {}
    virtual void call(BoneArgument& argument) const noexcept;       // 0x1037190
    BoneSignalMap* mSignals;
    class SceneModel* mModel = nullptr;
};

// One shape that waits to be drawn.
struct DrawItem {                       // vtable 0x1c47870, size 0x90
    virtual ~DrawItem() {}
    uint64_t mPasses;                   // +0x08: the passes it is drawn in, one bit each
    uint64_t mSortKey;                  // +0x10: how far away, and how it is blended
    int mFrame;                         // +0x18
    int mIndex;                         // +0x1c: of the shape
    const ModelShape* mShape;           // +0x20
    const ModelData* mData;
    const class SceneModel* mModel;     // +0x30
    ShapeRenderer* mRenderer;
    ShapeRenderer* mDepthRenderer;
    ShapeRenderer* mOtherRenderer;      // +0x48
    bool mShadow, mUnknown51, mUnknown52, mWater, mUnknown54, mUnknown55, mUnknown56, mUnknown57, mUnknown58, mUnknown59;
    int mUnknown5c;
    bool mInstanced = false;            // +0x60
    int mInstances, mFirstInstance;
    int mUnknown6c = 3;
    std::mutex mMutex;                  // +0x70
};
struct InstanceRange {                  // some of the parts (sub meshes) of a shape; the name is older than that insight
    int mUnknown0 = 0, mUnknown4 = -1;
    int mFirst = 0, mCount = 0;
    int mUnknown10 = 0;
};
struct SubMeshBounds { float32x4_t mMin, mMax; };
bool findSubMeshes(const ModelShape* shape, InstanceRange* range, const ViewFrustum* frustum, int level) noexcept;      // 0x11329a0: the next ones that are seen
// 0x103abe0. The compiler saw that it writes nothing (pure).
__attribute__((pure)) bool castsShadow(const ViewFrustum& frustum, float32x4_t min, float32x4_t max, float32x4_t direction) noexcept;

bool castsShadow(const RenderView& view, float32x4_t center, float radius) noexcept;    // 0x103a4e0: although it is not seen itself

// A model that stands in the scene.
class SceneModel : public RenderEntity {        // vtable 0x1c47640, size 0x398
public:
    using Hook = std::function<void(SceneModel&, int)>;
    DERIVED_TYPE(SceneModel, RenderEntity)
    SceneModel();                       // 0x10365e0
    virtual ~SceneModel();              // 0x1037420
    virtual void accept(RenderEntityVisitor* visitor) { visitor->visit(this); }
    virtual void prepare(RenderContext& context);
    virtual void update(int frame);     // +0x88
    virtual void draw(RenderView& view);
    virtual int getCount() const { return 1; }          // +0x98
    virtual bool isInstanced() const { return false; }
    virtual void* allocate(size_t size);                // +0xa8: until the frame is done
    virtual DrawItem* newItem();
    virtual void drawShape(RenderView& view, int shape, bool noCulling, bool instanced, const InstanceRange* instances);
    virtual bool isVisible(RenderView& view);     // +0xc0
    virtual void updateMatrices(int frame);
    virtual void createRenderers();     // +0xd0

    void initialize(const ModelRef& model);             // 0x10369d0
    void setPassMode(uint8_t mode);     // 0x1036ec0
    void drawSubMeshes(RenderView& view, int shape);    // 0x103a840
    void finalize();                    // 0x103b8c0
    int connect(const char* bone, BoneSignal::Slot slot);       // 0x103bf70: a function that is called when this bone was placed
    int connect(int bone, BoneSignal::Slot slot);               // 0x103c270
    bool disconnect(int bone, int id) {
        auto found = mBoneSignals.find(bone);
        if (found == mBoneSignals.end()) return false;
        return found->second->mState.mSignal->disconnect(id);
    }

    GpuPtr<ModelResource> mResource;    // +0x60
    uint64_t mUnknown68 = 0;
    uint64_t mUnknown70 = 0;
    uint64_t mUnknown78 = 0;
    nn::util::Vector3f mPosition = nn::util::Vector3f::ConstantZero;                    // +0x80
    nn::util::Quaternion mRotation = nn::util::Quaternion::ConstantIdentity;
    nn::util::Vector3f mScale = nn::util::cVectorOne;
    uint64_t mUnknownb0 = 0;
    uint64_t mUnknownb8 = 0;
    std::vector<Owned<ShapeRenderer>> mRenderers;       // +0xc0: per shape
    std::vector<Owned<DepthShapeRenderer>> mDepthRenderers;
    std::vector<Owned<OtherShapeRenderer>> mOtherRenderers;
    SharedShapeRenderer mSharedRenderer; // +0x108
    std::vector<uint64_t> mUnknown1a8;
    std::unique_ptr<BoneBuffer, void (*)(BoneBuffer*)> mBones{nullptr, nullptr};        // +0x1c0
    uint64_t mUnknown1d0[18] = {};
    float mUnknown260 = 1.0f;
    bool mInitialized = false;          // +0x264
    int8_t mFrame = 0;
    bool mVisible = true;
    uint8_t mCullMode = 0;              // +0x267
    bool mUnknown268 = true;
    bool mUnknown269 = true;
    bool mUnknown26a = false;
    bool mUnknown26b = false;
    bool mUnknown26c = false;
    bool mUnknown26d = true;
    bool mUnknown26e = true;
    bool mUnknown26f = false;
    int mUnknown270 = 0x7fffffff;
    int mUnknown274 = 0;
    bool mUnknown278 = true;
    bool mCulled = false;               // +0x279
    int mUnknown27c = 0;
    Signal<void(int)> mSignal;             // +0x280
    BoneSignalMap mBoneSignals;         // +0x2d8
    BoneCallback mBoneCallback{&mBoneSignals};          // +0x2f0
    uint64_t mUnknown308;
    Hook mBeforeUpdate;                 // +0x310
    Hook mAfterUpdate;                  // +0x340
    uint8_t mPassMode = 1;              // +0x370
    std::vector<uint8_t> mShapeVisible; // +0x378
    uint8_t mMainPass = 5;              // +0x390
};
static_assert(sizeof(SceneModel) == 0x3a0 && sizeof(ShapeRenderer) == 0xa0 && sizeof(Signal<void(int)>) == 0x58, "");

}  // namespace engine
