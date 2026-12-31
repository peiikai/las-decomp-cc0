// build: lto
// Starting an animation of the bones of a model, like src/engine/MaterialAnimation.cpp. The names in nn::g3d are the usual ones; the other
// names are ours.
#include "engine/MaterialAnimation.h"

namespace nn { namespace g3d {
struct ResBones { char _0[0x38]; uint16_t mBoneCount; };
struct ResAnimatedModel { char _0[0x18]; const ResBones* mBones; };
struct ResSkeletonAnim {
    uint32_t mSignature;
    int mFlags;                                         // 0x04
    char _8[0x3c];
    int mCurveCount;                                    // 0x44
    int _48;
    uint16_t mBoneAnimCount;                            // 0x4c
};
struct AnimatedModelObj { const ResAnimatedModel* mResource; };
class SkeletonAnimObj : public ModelAnimObj {           // vtable 0x1c5e160, size 0x90
public:
    struct Block {
        void initialize() { mSize = 0; mAlignment = 8; _10 = 0; mOffset = -1; }
        size_t mSize, mAlignment, _10;
        ptrdiff_t mOffset;
    };
    struct InitializeArgument {
        InitializeArgument() {
            mCurveCount = -1;
            mBoneCount = -1;
            mBoneAnimCount = -1;
            _c = true;
            mHasContext = false;
            mIsRetargeting = false;
            mMemorySize = 0;
            _18 = 0;
            for (Block& block : mBlocks) block.initialize();
        }
        void setMaxBoneCount(int count) { mBoneCount = std::max(mBoneCount, count); }
        void reserve(const ResSkeletonAnim* resource) {
            mBoneAnimCount = std::max(mBoneAnimCount, int(resource->mBoneAnimCount));
            int curveCount = resource->mCurveCount;
            mCurveCount = std::max(mCurveCount, curveCount);
            mHasContext |= !(resource->mFlags & 1);
        }
        void calculateMemorySize() noexcept;                     // 0x1134db0
        int mBoneCount, mBoneAnimCount, mCurveCount;
        bool _c, mHasContext, mIsRetargeting;
        size_t mMemorySize, _18;                // 0x10
        Block mBlocks[4];                              // 0x20
    };
    virtual ~SkeletonAnimObj() {}
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    virtual int bind(const AnimatedModelObj* model);    // 0x28
    void initialize(const InitializeArgument& argument, void* memory, size_t size) noexcept;      // 0x1134ec0
    void setResource(const ResSkeletonAnim* resource) noexcept;  // 0x1134ff0
    const ResSkeletonAnim* mResource = nullptr;         // 0x68
    void* _70[4] = {};
};
}}  // namespace nn::g3d

namespace engine {
struct AnimatedModel {
#define V(n) virtual void v##n();
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18)
#undef V
    virtual const nn::g3d::AnimatedModelObj* getObject() const;      // 0x98
};
struct SkeletonAnimationFile {
    std::shared_ptr<ModelFile> mFile;
    const nn::g3d::ResSkeletonAnim* mResource;
};
template <class T> inline void destroyObject(T* p) { p->~T(); deallocate(p); }
class SkeletonAnimation {                               // size 0x20
public:
    static std::shared_ptr<SkeletonAnimation> make(const SkeletonAnimationFile& file, const AnimatedModel* model);
    SkeletonAnimation(SkeletonAnimationFile file, const AnimatedModel* model);
    ~SkeletonAnimation() {
        deallocate(mObject->mMemory);
        destroyObject(mObject);
        mObject = nullptr;
    }
    nn::g3d::SkeletonAnimObj* mObject = nullptr;
    std::shared_ptr<ModelFile> mFile;
    const nn::g3d::ResSkeletonAnim* mResource;
};
struct SkeletonAnimationDelete {
    __attribute__((noinline)) void operator()(SkeletonAnimation* p) const { p->~SkeletonAnimation(); deallocate(p); }
};

SkeletonAnimation::SkeletonAnimation(SkeletonAnimationFile file, const AnimatedModel* model) : mFile(file.mFile), mResource(file.mResource) {
    mObject = new (PlaceTag<0, 8>{}) nn::g3d::SkeletonAnimObj;
    nn::g3d::SkeletonAnimObj::InitializeArgument argument;
    argument.setMaxBoneCount(model->getObject()->mResource->mBones->mBoneCount);
    argument.reserve(file.mResource);
    argument.calculateMemorySize();
    size_t size = argument.mMemorySize;
    Graphics& graphics = Graphics::instance();
    graphics.mHeap->setGroup(2);
    void* memory = graphics.mHeap->alloc(size, 0x10);
    mObject->initialize(argument, memory, size);
    mObject->setResource(file.mResource);
    mObject->bind(model->getObject());
}

// family 0x1034230 _ZNK6engine23SkeletonAnimationDeleteclEPNS_17SkeletonAnimationE
// family 0x1033cd0 _ZN6engine17SkeletonAnimation4makeERKNS_21SkeletonAnimationFileEPKNS_13AnimatedModelE
__attribute__((noinline)) std::shared_ptr<SkeletonAnimation> SkeletonAnimation::make(const SkeletonAnimationFile& file, const AnimatedModel* model) {
    return std::shared_ptr<SkeletonAnimation>(new (PlaceTag<0, 8>{}) SkeletonAnimation(file, model), SkeletonAnimationDelete());
}
// Only here to keep the function local, as in the game.
__attribute__((used)) void makeSkeletonAnimation(std::shared_ptr<SkeletonAnimation>& out, const SkeletonAnimationFile& file, const AnimatedModel* model) {
    out = SkeletonAnimation::make(file, model);
    out = SkeletonAnimation::make(file, model);
}
}  // namespace engine
