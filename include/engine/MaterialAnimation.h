#pragma once
// Animations of the materials of a model: colors, textures and other values. The names in nn::g3d are the usual ones of
// that library as far as we know them; none is in the game's data. The other names are ours.
#include <memory>
#include "engine/GpuObjects.h"
#include "engine/Heap.h"

namespace nn { namespace g3d {

struct ResModel {
    uint8_t mUnknown0[0x6c];
    uint16_t mMaterialCount;            // +0x6c
};
struct ResMaterialAnim {
    uint32_t mSignature;
    uint16_t mFlags;                    // +0x04
    uint8_t mUnknown6[0x5c];
    uint16_t mMaterialCount;            // +0x62
    uint16_t mCurveCount;               // +0x64
    uint16_t mParameterCount;           // +0x66
    uint16_t mPatternCount;             // +0x68
    uint16_t mUnknown6a;
    uint16_t mVisibilityCount;          // +0x6c
};
struct ModelObj {
    const ResModel* mResource;
};

// Counts the frames of an animation. What happens at the end is up to a function.
class AnimFrameCtrl {           // size 0x20
public:
    typedef float (*PlayPolicy)(float, float, float, float, void*);
    static float playOneTime(float, float, float, float, void*);        // 0x11273a0
    static float playLoop(float, float, float, float, void*);           // 0x11273c0
    AnimFrameCtrl() : mFrame(0), mStart(0), mEnd(0), mStep(1) { setPlayPolicy(playOneTime, nullptr); }
    void setPlayPolicy(PlayPolicy policy, void* userData) { mPlayPolicy = policy; mUserData = userData; }
    float mFrame, mStart, mEnd, mStep;
    PlayPolicy mPlayPolicy;
    void* mUserData;
};

class AnimObj {                 // size 0x58
public:
    AnimObj() : mFrameCtrl(nullptr) { mFrameCtrl = &mDefaultFrameCtrl; }
    virtual ~AnimObj() {}
    AnimFrameCtrl* mFrameCtrl;          // +0x08
    AnimFrameCtrl mDefaultFrameCtrl;    // +0x10
    void* mUnknown30 = nullptr;
    void* mUnknown38 = nullptr;
    int mUnknown40 = 0;
    void* mUnknown48 = nullptr;
    void* mMemory = nullptr;            // +0x50
};
class AnimBindTable {
public:
    AnimBindTable() : mBindings(nullptr), mFlags(0) {}
    uint32_t* mBindings;
    size_t mFlags;                      // and the sizes
};
class ModelAnimObj : public AnimObj {           // size 0x68
public:
    virtual ~ModelAnimObj() {}
    AnimBindTable mBindTable;           // +0x58
};
class MaterialAnimObj : public ModelAnimObj {        // vtable 0x1c5dc08, size 0xa0
public:
    struct Block {
        size_t mSize = 0;
        size_t mAlignment = 8;
        size_t mUnknown10 = 0;
        ptrdiff_t mOffset = -1;
    };
    struct InitializeArgument {
        InitializeArgument() {}
        void setMaxMaterialCount(int count) { mMaterialCount = count; }
        void reserve(const ResMaterialAnim* resource) {
            mMaterialAnimCount = resource->mMaterialCount;
            mValueCount = resource->mParameterCount + resource->mPatternCount;
            mCurveCount = resource->mCurveCount;
            mVisibilityCount = resource->mVisibilityCount;
            mHasContext = !(resource->mFlags & 1);
        }
        void calculateMemorySize() noexcept;     // 0x1127640

        int mMaterialCount = -1;
        int mMaterialAnimCount = -1;
        int mValueCount = -1;
        int mVisibilityCount = -1;
        int mCurveCount = -1;
        bool mUnknown14 = true;
        bool mHasContext = false;
        size_t mMemorySize = 0;         // +0x18
        size_t mUnknown20 = 0;
        Block mBlocks[6];               // +0x28
    };

    virtual ~MaterialAnimObj() {}
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    virtual bool bind(const ModelObj* model);       // +0x28
    void initialize(const InitializeArgument& argument, void* memory, size_t size);     // 0x1127780
    void setResource(const ResMaterialAnim* resource);      // 0x1127970

    const ResMaterialAnim* mResource = nullptr;     // +0x68
    void* mUnknown70[6] = {};
};

}}  // namespace nn::g3d

namespace engine {

class Model {                   // the one on the scene; only what is needed here
public:
    virtual void unknown0();
    virtual void unknown1();
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    virtual void unknown5();
    virtual void unknown6();
    virtual void unknown7();
    virtual void unknown8();
    virtual void unknown9();
    virtual void unknown10();
    virtual void unknown11();
    virtual void unknown12();
    virtual void unknown13();
    virtual void unknown14();
    virtual void unknown15();
    virtual void unknown16();
    virtual void unknown17();
    virtual void unknown18();
    virtual const nn::g3d::ModelObj* getObject() const;     // +0x98
};

class ModelFile;

// An animation inside a file, which stays loaded as long as someone holds it.
struct AnimationFile {
    std::shared_ptr<ModelFile> mFile;
    const nn::g3d::ResMaterialAnim* mResource;
};

// Destroys what came from the graphics heap; unlike EngineDelete it does not promise not to throw.
struct AnimationDelete {
    template <class T> void operator()(T* p) const { p->~T(); deallocate(p); }
};

class Animation {               // vtable 0x1c351e0, size 0x20
public:
    Animation(AnimationFile file) : mFile(file.mFile), mResource(file.mResource) {}
    virtual ~Animation() {}
    std::shared_ptr<ModelFile> mFile;
    const nn::g3d::ResMaterialAnim* mResource;
};

class MaterialAnimation : public Animation {    // vtable 0x1c35150, size 0x28
public:
    static std::shared_ptr<MaterialAnimation> make(const AnimationFile& file, const Model* model);      // 0xfe7170
    MaterialAnimation(AnimationFile file, const Model* model);
    virtual ~MaterialAnimation();
    static void destroy(nn::g3d::MaterialAnimObj* object) {
        deallocate(object->mMemory);
        object->~MaterialAnimObj();
        deallocate(object);
    }

    nn::g3d::MaterialAnimObj* createObject(const Model* model) const;

    nn::g3d::MaterialAnimObj* mObject;  // +0x20
};

}  // namespace engine
