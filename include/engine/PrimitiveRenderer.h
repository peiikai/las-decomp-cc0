#pragma once
// Draws simple shapes (rectangles, lines) whose corners are written anew in every frame. All names are ours.
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "engine/GraphicsStates.h"
#include "engine/Heap.h"
#include "engine/QuadVertices.h"
#include "engine/UniformBlock.h"

namespace nn { namespace gfx { void getAddress(const Buffer* buffer, uint64_t* out) noexcept; }}      // 0x113e5b0

namespace engine {

// Memory for the corners of one frame; it is given out from front to back.
struct FrameMemoryInfo { int mUsage; size_t mSize; int mFrames; };
struct FrameBuffer : nn::gfx::Buffer {
    ~FrameBuffer() noexcept;        // 0x113e400
};
class FrameMemory : public GpuObject {     // size 0xa0, vtable 0x1c35468
public:
    FrameMemory();                              // 0xfe90c0
    ~FrameMemory();                             // 0xfe9240
    const char* getName() const { return "GpuBuffer"; }
    void destroy();                             // 0xfe93b0
    void initialize(void* device, const FrameMemoryInfo& info, struct MemoryPool* pool, ptrdiff_t offset);     // 0xfe8fa0
    void reset() {
        mTotalSize = 0; mFrameCount = 0;
        mSize = mAlignment = 0;
        mFrame = -1;
        mData = nullptr;
        mInitialized = false;
    }
    void* alloc(size_t size) noexcept;          // 0xfe8280
    void* take(size_t size) {
        size_t limit = mSize;
        size_t end = (mUsed + size + mAlignment - 1) & -mAlignment;
        if (end > limit) return nullptr;
        size_t offset = limit * mFrame + mUsed;
        mUsed = end;
        return static_cast<char*>(mData) + offset;
    }
    void getAddress(const void* data, uint64_t* out) const {
        nn::gfx::getAddress(&mBuffer, out);
        out[0] += static_cast<const char*>(data) - static_cast<const char*>(mData);
    }
    void unmap() {
        if (mFrame < 0) return;
        mBuffer.unmap();
        mFrame = -1;
        mUsed = 0;
    }
    void map(int frame) {
        if (mFrame >= 0) return;
        mFrame = frame;
        mData = mBuffer.map();
        mUsed = 0;
    }
    int mUnknown0c;
    FrameBuffer mBuffer;            // +0x10
    size_t mSize;                   // +0x58: for one frame
    size_t mAlignment;              // +0x60
    int mFrameCount;                // +0x68
    size_t mTotalSize;              // +0x70
    int mFrame;                     // +0x78: frame it is mapped for, or -1
    void* mData;                    // +0x80
    bool mInitialized;              // +0x88
    size_t mUsed;                   // +0x90
    ptrdiff_t mOffset;              // +0x98: in the memory pool
};

}  // namespace engine
namespace nn {
namespace util { struct BinaryFileHeader { void* GetFirstBlock(); }; }
namespace gfx {
class CommandBuffer;
namespace util { class PrimitiveShape; }
struct ResShader {
    int initialize(void* device, struct ResShaderProgram* program) noexcept;        // 0x11450d0: 0 when all is well
};
int getInterfaceSlot(const ResShader* shader, int stage, int kind, const char* name) noexcept;       // 0x1145cc0: -1 when there is none
struct ResShaderProgram {
    int initialize(void* device) { return mShader->initialize(device, this); }
    uint64_t mUnknown0[13];
    ResShader* mShader;
};
struct ResShaderVariation {                     // size 0x40
    ResShaderProgram* getProgram(uint32_t type) const { return *reinterpret_cast<ResShaderProgram* const*>(reinterpret_cast<const char*>(this) + sProgramOffsets[type]); }
    static const ptrdiff_t sProgramOffsets[6];  // 0x1c454c0: by type of the code
    ResShaderProgram* mPrograms[8];
};
struct ResShaderContainer {
    void initialize(void* device, void*, ptrdiff_t, size_t) noexcept;       // 0x1144d70
    uint8_t mUnknown0[0x1c];
    int mVariationCount;
    ResShaderVariation* mVariations;            // +0x20
};
struct ResShaderFile : nn::util::BinaryFileHeader {
    static ResShaderFile* cast(void* data) noexcept;        // 0x113df10
};
struct MemoryPoolInfo {                         // size 0x20
    void setDefault() noexcept;                 // 0x113dee0
    int mProperties; int mUnknown4; uint64_t mUnknown8[3];
};
struct MemoryPool { static size_t getAlignment(void* device, const MemoryPoolInfo& info) noexcept; };       // 0x1140580
}}  // namespace nn::gfx
namespace engine {

struct PrimitiveShader {        // size 0xa0
    PrimitiveShader() noexcept {
        memset(mCode, 0, sizeof mCode);
        memset(mSlots, -1, sizeof mSlots);
    }
    __attribute__((noinline)) ~PrimitiveShader() {
        memset(mCode, 0, sizeof mCode);
        memset(mSlots, -1, sizeof mSlots);
    }                                                                       // 0xfed7e0
    bool initialize(void* file, int kind, void* device, void** memory);     // 0xfed150
    void initializeState(bool together, void* device, const nn::gfx::VertexStateInfo& info, const nn::gfx::ResShader* shader, void** memory);
    static void set(nn::gfx::CommandBuffer* commands, const PrimitiveShader& shader, const void* pixel, bool together) noexcept;    // 0xfe8370
    void findSlots();                                                       // 0xfed660
    uint64_t mStages = 0xf;
    int mUnknown8 = 0;
    int mSlots[5];              // +0x0c: View, Model of both stages, User of both stages; -1 until they are looked up
    int mTextures[3];           // +0x20
    void* mCode[6];             // +0x30: of each stage
    nn::gfx::VertexState mSeparate;     // +0x60: every part in a buffer of its own
    nn::gfx::VertexState mTogether;     // +0x80: all parts in one buffer
};
// The corners of one shape.
struct PrimitiveMesh {          // size 0x40, vtable 0x1c454f0
    virtual ~PrimitiveMesh() {}
    class FrameMemory* mMemory = nullptr;       // +0x08
    bool initialize(FrameMemory* buffer, int vertices, int indices, int parts);
    struct Position { float x, y, z; };
    struct Color { float r, g, b, a; };
    struct TexCoord { float u, v; };
    Position* mPositions = nullptr;
    Color* mColors = nullptr;
    TexCoord* mTexCoords = nullptr;
    Position* mNormals = nullptr;
    int* mIndices = nullptr;                    // +0x30
    int mVertexCount = 0, mIndexCount = 0;
};
class PrimitiveMeshes {         // size 0xa68
public:
    PrimitiveMeshes() noexcept;                     // 0xfeb000
    void initialize(FrameMemory* buffer, void** memory, size_t memorySize);         // 0xfec4c0
    static size_t getBufferSize(size_t alignment);  // 0xfeb490
    static size_t getMemorySize();                  // PrimitiveMeshes.cpp
    static bool createPoint(FrameMemory* buffer, PrimitiveMesh* out);               // 0xfec2e0
    static bool createLine(FrameMemory* buffer, PrimitiveMesh* out);                // 0xfec3a0
    static bool createTriangle(bool outline, FrameMemory* buffer, PrimitiveMesh* out);      // 0xfec0f0
    static void createQuad(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory);     // 0xfec840
    static void createCube(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory);     // 0xfec920
    static void createSphere(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory, int slices, int stacks);     // 0xfeca00
    static void createCircle(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory, int slices);     // 0xfecaf0
    static void createCone(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory);     // 0xfecbe0
    static void createPipe(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory);     // 0xfeccd0
    static void createCylinder(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory);     // 0xfecdc0
    static void createCapsule(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory);     // 0xfeceb0
    nn::gfx::util::PrimitiveShape* mShapes[37];        // by kind; those without a shape have a mesh
    PrimitiveMesh mMeshes[37];                      // +0x128
};

void createFrameMemory(GpuPtr<FrameMemory>* out, size_t size, size_t frames, int usage);     // 0xfe8c10

template <> __attribute__((noinline)) inline GpuPtr<FrameMemory>::~GpuPtr() { if (mObject) mObject->release(); }    // 0xfe7f40

// Corners of shapes that never change (boxes, balls and so on).
class PrimitiveShapes {         // size 0x19c8
public:
    PrimitiveShapes() noexcept;                     // 0xfe7880
    ~PrimitiveShapes();                             // 0xfe7d00
    static size_t getBufferSize(void* device);      // 0xfe95d0
    static size_t getStateSize();                   // 0xfea9a0
    static size_t getShaderSize();                  // 0xfe9fa0
    inline void initializeBlend(void* device, void** memory, int kind);
    bool initializeStates(void* device, void** memory, size_t memorySize);      // 0xfe9670
    bool initializeShaders(void* device, void** memory, size_t memorySize);     // 0xfe9c80
    bool initializeMeshes(void* device, void** memory, size_t memorySize);      // 0xfecfa0
    void initialize(void* device, void* memory, size_t memorySize, size_t bufferSize);      // 0xfe9500
    void* mUnknown0[20] = {};
    nn::gfx::BlendStateImpl mBlendStates[5];        // +0xa0
    nn::gfx::DepthStencilStateImpl mDepthStates[4];        // +0x168
    nn::gfx::RasterizerStateImpl mRasterizerStates[5][3][3];     // +0x1d8: by kind of shape, side that is left out, filling
    nn::gfx::ResShaderFile* mShaderFile = nullptr;  // +0xa48
    PrimitiveMeshes mMeshes;                        // +0xa50
    PrimitiveShader mShaders[8];                    // +0x14b8
    uint32_t mCodeType;                             // +0x19b8: what the shaders are taken from
    GpuPtr<FrameMemory> mMemory;                    // +0x19c0
};
struct PrimitiveInfo {
    int mUnknown0 = 0x400, mUnknown4 = 0x400, mUnknown8 = 0x40;
    int mFrameCount = 2;
    uint64_t mUnknown10[2];
    void* mUnknown20 = nullptr;
};

class PrimitiveRenderer {       // size 0x170
public:
    PrimitiveRenderer() noexcept;   // 0xfe8120
    void initialize(void* device, const PrimitiveInfo& info, PrimitiveShapes* shapes);     // 0xfe7f80
    void setWidth(int width) { mWidth = width; }
    void setHeight(int height) { mHeight = height; }
    void beginFrame(int frame) {
        mDrawCount = 0;
        mUnknowne0[0] = mUnknowne0[1] = 0;
        mUnknown150 = 0;
        mUnknown140 = mCounts = 0;
        mView = mModel = nullptr;
        mMemory->unmap();
        mMemory->map(frame);
    }
    void resetColor() noexcept;     // 0xfe8220: white

    void updateView() noexcept;     // 0xfe83f0
    void setBlock(nn::gfx::CommandBuffer* commands, int slot, int stage, const void* data, size_t size) noexcept;      // 0xfe82e0
    void setParam(const struct PrimitiveParam& param);
    void setBlocks(nn::gfx::CommandBuffer* commands, const PrimitiveShader& shader, const int64_t* texture, const int64_t* sampler);
    void drawMesh(nn::gfx::CommandBuffer* commands, const PrimitiveMesh* mesh, const PrimitiveParam& param, const int64_t* texture, const int64_t* sampler) noexcept;     // 0xfe8500
    void drawShape(int topology, nn::gfx::CommandBuffer* commands, const nn::gfx::util::PrimitiveShape* shape, const PrimitiveParam& param, const int64_t* texture, const int64_t* sampler) noexcept;     // 0xfe87a0
    void drawQuad(nn::gfx::CommandBuffer* commands, const PrimitiveParam& param, const int64_t* texture, const int64_t* sampler) noexcept;        // 0xfe8a20

    uint64_t mUnknown0;
    PrimitiveShapes* mShapes;       // +0x08
    float mProjection[16];          // +0x10
    float mCamera[16];              // +0x50
    float mMatrix[16];              // +0x90
    uint8_t mUnknownd0[0x10];
    uint64_t mUnknowne0[2];
    float mColor[4];                // +0xf0
    const void* mPixelShader;       // +0x100: in place of the usual one
    uint64_t mUnknown108;
    PrimitiveMeshes* mMeshes;       // +0x110
    GpuPtr<FrameMemory> mMemory;    // +0x118
    int mFrameCount;                // +0x120
    int mDrawCount;                 // +0x124
    int mDrawLimit;                 // +0x128
    const void* mView;              // +0x130: the last view and model that were written
    const void* mModel;
    uint64_t mUnknown140;
    union {
        struct { int mViewCount, mModelCount; };        // +0x148
        uint64_t mCounts;
    };
    int mUnknown150;
    int mUnknown154, mUnknown158, mUnknown15c;
    int mWidth, mHeight;            // +0x160: size of the screen
    uint64_t mUnknown168;
};

inline PrimitiveRenderer& primitiveRenderer() noexcept { return *Graphics::instance().mPrimitives; }

}  // namespace engine
