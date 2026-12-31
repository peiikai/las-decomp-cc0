#pragma once
// Blocks of shader constants ("uniform blocks"). Each block keeps its values on the CPU and copies them into a GPU buffer
// that holds one copy per frame in flight. The block names (getName) are in the game's data; the class names follow them
// where one is known, everything else here is named by us.
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <new>
#include <string>
#include "engine/Heap.h"

namespace nn { namespace gfx {
class Buffer {      // size 0x48
public:
    void* map() const noexcept;                                         // 0x113e540
    void unmap() const noexcept;                                        // 0x113e560
    void flushMappedRange(ptrdiff_t offset, size_t size) const noexcept;  // 0x113e570
    Buffer() noexcept;                                                  // 0x113e3e0
    void initialize(void* device, const class BufferInfo& info, void* pool, ptrdiff_t offset, size_t size) noexcept;    // 0x113e410
    void finalize(void* device) noexcept;                               // 0x113e500
    static size_t getAlignment(void* device, const BufferInfo& info) noexcept;      // 0x113e2b0
    uint8_t mData[0x48];
};
struct BufferInfoData { uint32_t mSize; int mUsage; uint64_t mReserved; };
class BufferInfo : public BufferInfoData { public: void setDefault() noexcept; };       // 0x113dea0
void setName(Buffer* buffer, const char* name) noexcept;                // 0x1148a70
}}  // namespace nn::gfx

namespace engine {

// Counted object of the graphics engine.
class GpuObject {        // vtable 0x1c34d90
public:
    GpuObject();                // remembers the object in a list of all of them
    virtual ~GpuObject() {}
    virtual const char* getName() const = 0;
    virtual void destroy() = 0;     // when the last reference is gone
    void addReference() { __atomic_add_fetch(&mReferences, 1, __ATOMIC_ACQ_REL); }
    int getReferences() const { return __atomic_load_n(&mReferences, __ATOMIC_ACQUIRE); }
    void release();             // 0xfe2910
    int mReferences;        // +0x08
};

struct Uninitialized {};
template <class T> class GpuPtr {
public:
    explicit GpuPtr(Uninitialized) {}       // filled by the function that makes the object
    GpuPtr() : mObject(nullptr) {}
    explicit GpuPtr(T* object) : mObject(object) { if (mObject) mObject->addReference(); }
    GpuPtr(const GpuPtr& other) : GpuPtr(other.mObject) {}
    template <class U> explicit GpuPtr(const GpuPtr<U>& other) : GpuPtr(static_cast<T*>(other.mObject)) {}
    ~GpuPtr() { if (mObject) mObject->release(); }
    GpuPtr& operator=(GpuPtr&& other) noexcept {
        if (mObject != other.mObject) {
            if (mObject) mObject->release();
            mObject = other.mObject;
            if (mObject) mObject->addReference();
        }
        return *this;
    }
    GpuPtr& operator=(const GpuPtr& other) {
        if (mObject != other.mObject) {
            if (mObject) mObject->release();
            mObject = other.mObject;
            if (mObject) mObject->addReference();
        }
        return *this;
    }
    T* operator->() const { return mObject; }
    T* mObject;
};

// A piece of memory, given out from the front.
struct ObjectStorage {
    ObjectStorage() noexcept : mSize(0), mBegin(nullptr), mNext(nullptr) {}
    inline void allocate(size_t size);
    template <class T> T* take(int count) {
        T* p = reinterpret_cast<T*>(mNext);
        mNext += count * sizeof(T);
        return p;
    }
    int mSize;
    std::shared_ptr<char> mMemory;
    char* mBegin;
    char* mNext;
};

// One buffer per frame in flight.
class GpuBuffer : public GpuObject {    // vtable 0x1c34cd8, size 0x68
public:
    GpuBuffer() noexcept(false);        // 0xfe0120
    ~GpuBuffer();               // 0xfdfc70
    const char* getName() const { return mName; }
    void destroy();             // 0xfe0060
    void initialize(int usage, int size, int frames, const char* name);       // 0xfdf7f0
    void initialize(uint32_t frames, int usage, uint32_t size, const char* name, const void* data);      // 0x107a230: every copy with the same data
    // Maps the buffer of a frame; null if it is mapped already.
    template <class T> T* map(int frame) {
        if (mMapped >= 0) {
            if (mMapped == frame) return nullptr;
            mBuffers[mMapped].unmap();
            mMapped = -1;
        }
        mMapped = frame;
        return static_cast<T*>(mBuffers[frame].map());
    }
    // The same without the question.
    template <class T> T* remap(int frame) {
        if (mMapped >= 0) {
            mBuffers[mMapped].unmap();
            mMapped = -1;
        }
        mMapped = frame;
        return static_cast<T*>(mBuffers[frame].map());
    }
    void unmap() {
        if (mMapped < 0) return;
        mBuffers[mMapped].flushMappedRange(0, mSize);
        mBuffers[mMapped].unmap();
        mMapped = -1;
    }
    void unmapUnchanged();          // the GPU wrote it, so nothing has to be flushed; name is ours

    int mFrameCount;                // +0x0c
    int mSize;                      // +0x10
    nn::gfx::Buffer* mBuffers;      // +0x18
    ptrdiff_t* mOffsets;            // +0x20: where each buffer is in the pool
    size_t mAlignment;
    int mMapped;                    // +0x30: frame whose buffer is mapped, or -1
    bool mInitialized;
    ObjectStorage mStorage;         // +0x38: of the two arrays
    const char* mName;              // +0x60
};

// Creates a buffer for shader constants, with one copy per frame.
void createUniformBuffer(GpuPtr<GpuBuffer>* out, int size, int frames, const char* name);   // 0xfd7b60
void createUniformBuffer2(GpuPtr<GpuBuffer>* out, int size, int frames, const char* name);  // 0x103fc10, the difference is unknown

class UniformBlock {
public:
    virtual ~UniformBlock() {}
    virtual bool isInitialized() const = 0;
    virtual void unknown3() = 0;
    virtual void unknown4() = 0;
    virtual void update(int frame) = 0;     // copies the values to the GPU
    virtual const nn::gfx::Buffer* getBuffer(int frame) const = 0;
    virtual ptrdiff_t getSize() const = 0;
    virtual const std::string& getName() const = 0;
};

// What every block declares.
#define UNIFORM_BLOCK(Class) \
    virtual ~Class(); \
    bool isInitialized() const; \
    void unknown3(); \
    void unknown4(); \
    void update(int frame); \
    const nn::gfx::Buffer* getBuffer(int frame) const; \
    ptrdiff_t getSize() const; \
    const std::string& getName() const;

// The last members of every block.
#define UNIFORM_BLOCK_MEMBERS UNIFORM_BLOCK_MEMBERS_WITH(createUniformBuffer)
#define UNIFORM_BLOCK_MEMBERS_WITH(create) \
    void createBuffer(const char* name, int size, int frames) { \
        mName = name; \
        Returned<GpuPtr<GpuBuffer>> buffer([&](GpuPtr<GpuBuffer>* out) { create(out, size, frames, mName.c_str()); }); \
        mBuffer = buffer.value; \
    } \
    GpuPtr<GpuBuffer> mBuffer; \
    std::string mName;

typedef float Vector4 __attribute__((vector_size(16)));
typedef float Vector2 __attribute__((vector_size(8)));

// Four numbers as the shaders see them.
struct Float4 {
    explicit Float4(const Vector4& v) {
        x = v[0];
        y = v[1];
        z = v[2];
        w = v[3];
    }
    float x, y, z, w;
};

// Four columns.
struct Matrix {
    void setIdentity(float w) {
        x = Vector4{1.0f, 0.0f, 0.0f, 0.0f};
        y = Vector4{0.0f, 1.0f, 0.0f, 0.0f};
        z = Vector4{0.0f, 0.0f, 1.0f, 0.0f};
        t = Vector4{0.0f, 0.0f, 0.0f, w};
    }
    Vector4 x, y, z, t;
};

// The two depth limits read from a camera (name is ours).
struct ViewRange {
    char mUnknown0[0x1d4];
    float mNear, mFar;      // +0x1d4
};

class MaterialBlock : public UniformBlock {   // vtable 0x1c34888, name is ours
public:
    UNIFORM_BLOCK(MaterialBlock)
    struct Data {
        Data& operator=(const Data& other);     // 0xfd7a50
        uint8_t mUnknown[0x1e0];
    };
    bool mInitialized = false;      // +0x08
    alignas(16) Data mData; // +0x10
    UNIFORM_BLOCK_MEMBERS
};

class DynamicArrayBlock : public UniformBlock {   // vtable 0x1c35050, name is ours
public:
    UNIFORM_BLOCK(DynamicArrayBlock)
    bool mInitialized = false;      // +0x08
    int mCount;             // +0x0c
    std::unique_ptr<float, void (*)(float*)> mValues;   // +0x10
    UNIFORM_BLOCK_MEMBERS
};

class DynamicArrayBlock2 : public UniformBlock {   // vtable 0x1c350a8, name is ours
public:
    UNIFORM_BLOCK(DynamicArrayBlock2)
    bool mInitialized = false;      // +0x08
    int mCount;             // +0x0c
    int mUnknown10;
    std::unique_ptr<float, void (*)(float*)> mValues;   // +0x18
    UNIFORM_BLOCK_MEMBERS
};

class PerObjectBlock : public UniformBlock {   // vtable 0x1c45768, "PerObject"
public:
    UNIFORM_BLOCK(PerObjectBlock)
    void initialize(int frames);
    struct Data {
        uint32_t mValues[12];
    };
    bool mInitialized = false;      // +0x08
    Data mData;             // +0x0c
    UNIFORM_BLOCK_MEMBERS
};

class DynamicOptionBlock : public UniformBlock {   // vtable 0x1c45948, "DynamicOption"
public:
    UNIFORM_BLOCK(DynamicOptionBlock)
    void initialize();
    struct Data {
        uint32_t mValues[12];
    };
    bool mInitialized = false;      // +0x08
    Data mData;             // +0x0c
    UNIFORM_BLOCK_MEMBERS
};

class LightCullingDynamicOptionBlock : public UniformBlock {   // vtable 0x1c45a30, "LightCullingDynamicOption"
public:
    UNIFORM_BLOCK(LightCullingDynamicOptionBlock)
    void initialize();
    struct Data {
        uint32_t mValues[4];
    };
    bool mInitialized = false;      // +0x08
    Data mData;             // +0x0c
    UNIFORM_BLOCK_MEMBERS
};

class GlobalBlock : public UniformBlock {   // vtable 0x1c45c00, "Global"
public:
    UNIFORM_BLOCK(GlobalBlock)
    void initialize(int frames);
    struct Data {
        void reset();       // 0xffabd0
        uint32_t mValues[104];
    };
    bool mInitialized = false;      // +0x08
    Data mData;             // +0x0c
    UNIFORM_BLOCK_MEMBERS
};

class LightListBlock : public UniformBlock {   // vtable 0x1c462f0, name is ours; holds 0x60 bytes per light
public:
    UNIFORM_BLOCK(LightListBlock)
    struct Light {
        uint8_t mUnknown[0x60];
    };
    bool mInitialized = false;      // +0x08
    int mCount = 0;         // +0x0c
    std::unique_ptr<Light, void (*)(Light*)> mLights{nullptr, nullptr};     // +0x10
    UNIFORM_BLOCK_MEMBERS
};

class ShapeAnimParamBlock : public UniformBlock {   // vtable 0x1c471f8, "shape_anim_param_buf"
public:
    UNIFORM_BLOCK(ShapeAnimParamBlock)
    void initialize();
    struct Data {
        uint32_t mUnknown0, mUnknown4, mUnknown8;
    };
    Data mData;             // +0x08
    bool mInitialized = false;      // +0x14
    UNIFORM_BLOCK_MEMBERS
};

class ShapeBlock : public UniformBlock {   // vtable 0x1c472a0, "Shape"
public:
    UNIFORM_BLOCK(ShapeBlock)
    void initialize(int frames);
    struct Data {
        Data& operator=(const Data& other);     // 0x1031b00
        void reset() {
            mWorld.setIdentity(0.0f);
            mUnknown40 = 0;
            for (Vector4& v : mHarmonics) v = Vector4{};
            mUnknowne0 = 0;
            mUnknowne4 = 1.0f;
        }
        Matrix mWorld;
        int mUnknown40;
        Vector4 mHarmonics[9];      // +0x50, the name is a guess
        int mUnknowne0;
        float mUnknowne4;
        Matrix mUnknownf0;
    };
    bool mInitialized = false;      // +0x08
    alignas(16) Data mData; // +0x10
    UNIFORM_BLOCK_MEMBERS
};

class EmptyBlock : public UniformBlock {   // vtable 0x1c47c08, name is ours; nothing is ever copied
public:
    UNIFORM_BLOCK(EmptyBlock)
    bool mInitialized = false;      // +0x08
    int mUnknownC[3];
    UNIFORM_BLOCK_MEMBERS
};

class ViewBlock : public UniformBlock {   // vtable 0x1c47c60, "View"
public:
    UNIFORM_BLOCK(ViewBlock)
    void initialize(int frames);    // 0x1040e70
    bool mInitialized = false;      // +0x08
    struct Data {
        void reset();
        Matrix mUnknown000, mUnknown040;    // from here on the matrices of the camera
        Vector4 mUnknown080;
        Matrix mUnknown090, mUnknown0d0, mUnknown110, mUnknown150, mUnknown190;
        Vector4 mUnknown1d0, mUnknown1e0;
        Matrix mUnknown1f0;
        float mUnknown230[10];
        int mUnknown258, mUnknown25c;
        Vector4 mUnknown260;
        Vector4 mUnknown270;
        Vector4 mUnknown280;
        Matrix mCascades[4];                // +0x290, the name is a guess
        struct Bias {
            float x, y, z, w;
        };
        Bias mBias[4];                      // +0x390
        struct Vector3 {
            uint64_t mValues[2];
        };
        Vector3 mUnknown3d0, mUnknown3e0;
        int mUnknown3f0;
        alignas(16) Vector3 mUnknown400[4];
    };
    alignas(16) Data mData;     // +0x10
    UNIFORM_BLOCK_MEMBERS
};

class WaterDynamicOptionBlock : public UniformBlock {   // vtable 0x1c47dc0, "WaterDynamicOption"
public:
    UNIFORM_BLOCK(WaterDynamicOptionBlock)
    void initialize();
    struct Data {
        uint32_t mValues[8];
    };
    bool mInitialized = false;      // +0x08
    Data mData;             // +0x0c
    UNIFORM_BLOCK_MEMBERS
};

class PFXSrcTexParamBlock : public UniformBlock {   // vtable 0x1c4a570, "PFXSrcTexParam"
public:
    UNIFORM_BLOCK(PFXSrcTexParamBlock)
    void initialize(int frames, uint32_t width, uint32_t height);
    struct Data {
        float mTexelWidth, mTexelHeight;
    };
    bool mInitialized = false;      // +0x08
    Data mData;             // +0x0c
    UNIFORM_BLOCK_MEMBERS
};

class PFXBrightpassParamBlock : public UniformBlock {   // vtable 0x1c4a5c8, "PFXBrightpassParam"
public:
    UNIFORM_BLOCK(PFXBrightpassParamBlock)
    void initialize(int frames);
    struct Pair {
        float x, y;
    };
    struct Data {
        Pair mUnknown0;
        float mUnknown8;
    };
    struct Out {
        Pair mUnknown0;
        float mUnknown8, mUnknownC;
    };
    bool mInitialized = false;      // +0x08
    Data mData;             // +0x0c
    UNIFORM_BLOCK_MEMBERS
};

class PFXBlurParamBlock : public UniformBlock {   // vtable 0x1c4a620, "PFXBlurParam"
public:
    UNIFORM_BLOCK(PFXBlurParamBlock)
    struct Data {
        explicit Data(const Vector4* v) : a(v[0]), b(v[1]), c(v[2]), d(v[3]), e(v[4]) {}
        Float4 a, b, c, d, e;
    };
    bool mInitialized = false;      // +0x08
    Vector4 mValues[5];     // +0x10
    UNIFORM_BLOCK_MEMBERS
};

class PFXCompositeScaleParamBlock : public UniformBlock {   // vtable 0x1c4a740, "PFXCompositeScaleParam"
public:
    UNIFORM_BLOCK(PFXCompositeScaleParamBlock)
    void initialize(int frames);
    bool mInitialized = false;      // +0x08
    Vector4 mData;          // +0x10
    UNIFORM_BLOCK_MEMBERS
};

class PFXAutoExposureParamBlock : public UniformBlock {   // vtable 0x1c4b020, "PFXAutoExposureParam"
public:
    UNIFORM_BLOCK(PFXAutoExposureParamBlock)
    void initialize(int frames);
    struct Data {
        float mUnknown0;
        float mUnknown4, mUnknown8, mUnknownC;
    };
    bool mInitialized = false;      // +0x08
    Data mData;             // +0x0c
    UNIFORM_BLOCK_MEMBERS
    float mFrames;          // +0x40, name is ours
};

class PFXTonemapParamBlock : public UniformBlock {   // vtable 0x1c4b078, "PFXTonemapParam"
public:
    UNIFORM_BLOCK(PFXTonemapParamBlock)
    void initialize(int frames);
    struct Data {
        float mUnknown0;
        float mUnknown4;
    };
    bool mInitialized = false;      // +0x08
    Data mData;             // +0x0c
    int mUnknown14[3];
    UNIFORM_BLOCK_MEMBERS
    float mExposure;        // +0x40, name is ours
};

class PFXDoFParamBlock : public UniformBlock {   // vtable 0x1c4b510, "PFXDoFParam", depth of field
public:
    UNIFORM_BLOCK(PFXDoFParamBlock)
    void initialize(int frames);
    struct Row {
        float x, y, z, w;
    };
    struct Data {
        Row mDepth;     // from the depth buffer to a distance
        Row mNear;      // start, 1 / range, amount
        Row mFar;
        Row mUnknown30;
    };
    bool mInitialized = false;      // +0x08
    Data mData = {};        // +0x0c
    UNIFORM_BLOCK_MEMBERS

    const ViewRange* mCamera = nullptr;   // +0x70
    // The names of these settings are ours.
    float mFocus = 4.0f, mFocusRange = 1.0f, mNearRange = 1.0f, mNearAmount = 1.0f, mFarRange = 1.0f, mFarAmount = 1.0f;
    float mUnknown90 = 1.0f, mUnknown94 = 1.0f;

    void calculate(float zNear, float zFar) {
        float focus = mFocus, focusRange = mFocusRange;
        float nearRange = mNearRange, nearAmount = mNearAmount;
        float farRange = mFarRange, farAmount = mFarAmount;
        float unknown90 = mUnknown90, unknown94 = mUnknown94;
        float scale = -1.0f - (zNear + zFar) / (zFar - zNear);
        float offset = zFar * -2.0f * zNear / (zFar - zNear);
        mData.mDepth.x = scale * 0.5f;
        mData.mDepth.y = offset * 0.5f;
        mData.mNear.x = focus - focusRange;
        mData.mNear.y = -1.0f / nearRange;
        mData.mNear.z = nearAmount;
        mData.mFar.x = focus + focusRange;
        mData.mFar.y = 1.0f / farRange;
        mData.mFar.z = farAmount;
        mData.mUnknown30.x = unknown90;
        mData.mUnknown30.y = unknown94;
    }
};

class PFXTiltShiftParamBlock : public UniformBlock {   // vtable 0x1c4b568, "PFXTiltShiftParam"
public:
    UNIFORM_BLOCK(PFXTiltShiftParamBlock)
    void initialize(int frames);
    struct Pair {
        float x, y;
    };
    struct Row {
        Pair a;
        float z, w;
    };
    // The values as the shader sees them.
    struct Out {
        float mPlane[4];
        Pair mUnknown10;
        float mUnknown18, mUnknown1c;
        float mDepth[2];
        float mUnknown28, mUnknown2c;
        float mAmounts[4];
    };
    bool mInitialized = false;      // +0x08
    Vector4 mPlane;         // +0x10: a point on the sharp line, and its direction
    Row mUnknown20;
    Vector2 mDepth;         // +0x30: from the depth buffer to a distance
    Vector4 mAmounts;       // +0x40
    UNIFORM_BLOCK_MEMBERS

    // The names of these settings are ours.
    float mX = 0.0f, mY = 1.0f;     // +0x70
    float mNear = 0.2f, mFar = 1000.0f;
    float mUnknown80 = 5.0f, mRange = 1.0f, mUnknown88 = 1.0f, mUnknown8c = 0.05f;

    void calculate() {
        float x = mX, y = mY, zNear = mNear, zFar = mFar;
        float unknown80 = mUnknown80, range = mRange, unknown88 = mUnknown88, unknown8c = mUnknown8c;
        float length = std::sqrt(x * x + y * y);
        if (!(length > 0.0f)) length = 1.0f;
        float offset = zFar * -2.0f * zNear;
        mPlane[2] = x / length;
        mPlane[3] = y / length;
        float scale = (zNear + zFar) / (zFar - zNear);
        offset = offset / (zFar - zNear) * 0.5f;
        mDepth = Vector2{(-1.0f - scale) * 0.5f, offset};
        mAmounts = Vector4{unknown80, 1.0f / range, unknown88, unknown8c};
    }
};

class PFXBlurDirParamBlock : public UniformBlock {   // vtable 0x1c4b5c0, "PFXBlurDirParam"
public:
    UNIFORM_BLOCK(PFXBlurDirParamBlock)
    void initialize(int frames, float x, float y);
    bool mInitialized = false;      // +0x08
    Vector2 mDirection;     // +0x10
    float mScale;           // +0x18
    UNIFORM_BLOCK_MEMBERS
};

class FadeParamBlock : public UniformBlock {   // vtable 0x1c4b668, "FadeParam"
public:
    UNIFORM_BLOCK(FadeParamBlock)
    void initialize(int frames);
    bool mInitialized = false;      // +0x08
    Vector4 mColor;         // +0x10
    UNIFORM_BLOCK_MEMBERS
};

class FastSSAOParamBlock : public UniformBlock {   // vtable 0x1c4b710, "FastSSAOParam"
public:
    UNIFORM_BLOCK(FastSSAOParamBlock)
    struct Pair {
        float x, y;
    };
    void initialize(int frames, uint32_t width, uint32_t height);
    struct Data {
        void reset(uint32_t width, uint32_t height);
        void calculateOffsets();
        Vector4 mSize;          // width and height, twice
        Vector2 mUnknown10;
        Pair mUnknown18;
        float mUnknown20, mUnknown24, mUnknown28;
        Vector4 mUnknown30;
        float mRadius;          // +0x40
        Vector2 mOffsets[8];    // +0x48
    };
    // The values as the shader sees them.
    struct Out {
        Out& operator=(const Data& data);
        int mSize[4];
        float mPixel[4];
        float mScale[4];
        Pair mUnknown30;
        float mUnknown38, mUnknown3c;
        float mUnknown40, mUnknown44, mUnknown48, mUnknown4c;
        float mUnknown50[4];
        Pair mOffsets[8];
    };
    bool mInitialized = false;      // +0x08
    Data mData;                     // +0x10
    UNIFORM_BLOCK_MEMBERS_WITH(createUniformBuffer2)
};

class PFXAAParamBlock : public UniformBlock {   // vtable 0x1c4b7b8, "PFXAAParam", antialiasing
public:
    UNIFORM_BLOCK(PFXAAParamBlock)
    void initialize(int frames, uint32_t width, uint32_t height);
    struct Data {
        Vector2 mSize;
        float mUnknown8, mUnknownC, mUnknown10, mUnknown14, mUnknown18;
    };
    // The values as the shader sees them.
    struct Out {
        Out& operator=(const Data& data) noexcept;  // 0x1074940
        float mValues[12];
    };
    bool mInitialized = false;      // +0x08
    Data mData;             // +0x10
    UNIFORM_BLOCK_MEMBERS
};

class PFXSSAOParamBlock : public UniformBlock {   // vtable 0x1c4b8b0, "PFXSSAOParam", ambient occlusion
public:
    UNIFORM_BLOCK(PFXSSAOParamBlock)
    void initialize(int frames, uint32_t width, uint32_t height);
    bool mInitialized = false;      // +0x08
    struct Data {
        void reset(uint32_t width, uint32_t height);    // 0x1078090
        uint32_t mValues[80];
    };
    Data mData;             // +0x0c
    UNIFORM_BLOCK_MEMBERS
};

class PFXQuadParamBlock : public UniformBlock {   // vtable 0x1c4b968, "PFXQuadParam"
public:
    UNIFORM_BLOCK(PFXQuadParamBlock)
    void initialize(int frames);
    bool mInitialized = false;      // +0x08
    Vector4 mData;          // +0x10
    UNIFORM_BLOCK_MEMBERS
};

}  // namespace engine
