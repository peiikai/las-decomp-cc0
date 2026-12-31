// build: lto GpuObject.cpp
// Draws simple shapes.
#include "engine/PrimitiveRenderer.h"
#include "engine/PrimitiveShape.h"
#include "engine/NewBuffer.h"
#include "engine/ScreenQuad.h"

namespace nn { namespace gfx {
void setShader(CommandBuffer* commands, const void* shader, int stages) noexcept;        // 0x113ee30
void setConstantBuffer(CommandBuffer* commands, int slot, int stage, const uint64_t* address, size_t size) noexcept;        // 0x113fe40
}}

namespace engine {

// What the shaders get for one shape.
struct PrimitiveParam { float mValues[29]; };       // size 0x74

// 0x0fe80a0 _ZN6engine13getMemorySizeERKNS_13PrimitiveInfoEPv
__attribute__((used, noinline)) size_t getMemorySize(const PrimitiveInfo& info, void* device) {
    nn::gfx::BufferInfo buffer{};
    buffer.setDefault();
    buffer.mUsage = 0x10;
    size_t alignment = nn::gfx::Buffer::getAlignment(device, buffer);
    size_t view = (0xc0 + alignment - 1) & -alignment;
    size_t param = (sizeof(PrimitiveParam) + alignment - 1) & -alignment;
    size_t user = (4 + alignment - 1) & -alignment;
    return param * info.mUnknown0 + view * info.mUnknown4 + user * info.mUnknown8;
}

// 0x0fe7f80 _ZN6engine17PrimitiveRenderer10initializeEPvRKNS_13PrimitiveInfoEPNS_15PrimitiveShapesE
__attribute__((used)) void PrimitiveRenderer::initialize(void* device, const PrimitiveInfo& info, PrimitiveShapes* shapes) {
    mShapes = shapes;
    mMeshes = &shapes->mMeshes;
    mUnknown150 = 0;
    mUnknowne0[0] = mUnknowne0[1] = 0;
    mUnknown140 = mCounts = 0;
    mView = mModel = nullptr;
    mFrameCount = info.mFrameCount;
    mDrawLimit = info.mUnknown0;
    mUnknown158 = info.mUnknown0;
    mUnknown154 = info.mUnknown4;
    mUnknown15c = info.mUnknown8;
    GpuPtr<FrameMemory> memory{Uninitialized()};
    size_t size = getMemorySize(info, device);
    createFrameMemory(&memory, size + reinterpret_cast<size_t>(info.mUnknown20), mFrameCount, 0x1c);
    mMemory = memory;
}

// 0x0fe8280 _ZN6engine11FrameMemory5allocEm
__attribute__((used, noinline)) void* FrameMemory::alloc(size_t size) noexcept {
    if (mUsed + size > mSize) return nullptr;
    size_t end = (mUsed + size + mAlignment - 1) & -mAlignment;
    if (end > mSize) return nullptr;
    size_t offset = mSize * mFrame + mUsed;
    mUsed = end;
    return static_cast<char*>(mData) + offset;
}

inline void setVertices(nn::gfx::CommandBuffer* commands, int slot, const FrameMemory* memory, const void* data, int stride, size_t size) {
    uint64_t address[2] = {};
    memory->getAddress(data, address);
    nn::gfx::setVertexBuffer(commands, slot, address, stride, size);
}

// 0x0fe8370 _ZN6engine15PrimitiveShader3setEPN2nn3gfx13CommandBufferERKS0_PKvb
__attribute__((used, noinline)) void PrimitiveShader::set(nn::gfx::CommandBuffer* commands, const PrimitiveShader& shader, const void* pixel, bool together) noexcept {
    nn::gfx::setShader(commands, shader.mCode[0], 1);
    if (pixel) nn::gfx::setShader(commands, pixel, 0x10);
    else nn::gfx::setShader(commands, shader.mCode[4], 0x10);
    nn::gfx::setVertexState(commands, reinterpret_cast<const nn::gfx::VertexBufferState*>(together ? &shader.mTogether : &shader.mSeparate));
}

// 0x0fe82e0 _ZN6engine17PrimitiveRenderer8setBlockEPN2nn3gfx13CommandBufferEiiPKvm
__attribute__((used, noinline)) void PrimitiveRenderer::setBlock(nn::gfx::CommandBuffer* commands, int slot, int stage, const void* data, size_t size) noexcept {
    if (slot == -1) return;
    uint64_t address[2] = {};
    mMemory->getAddress(data, address);
    nn::gfx::setConstantBuffer(commands, slot, stage, address, size);
}

__attribute__((always_inline)) inline void PrimitiveRenderer::setParam(const PrimitiveParam& param) {
    auto* copy = static_cast<PrimitiveParam*>(mMemory->alloc(sizeof(PrimitiveParam)));
    if (copy) {
        *copy = param;
        mModel = copy;
        mModelCount++;
    }
    mUnknowne0[1] = reinterpret_cast<uintptr_t>(copy);
}
__attribute__((always_inline)) inline void PrimitiveRenderer::setBlocks(nn::gfx::CommandBuffer* commands, const PrimitiveShader& shader, const int64_t* texture, const int64_t* sampler) {
    int view = shader.mSlots[0], model = shader.mSlots[1], pixelModel = shader.mSlots[2];
    setBlock(commands, view, 0, mView, 0xc0);
    setBlock(commands, model, 0, mModel, sizeof(PrimitiveParam));
    setBlock(commands, pixelModel, 4, mModel, sizeof(PrimitiveParam));
    if (texture && sampler && shader.mTextures[0] != -1) nn::gfx::setTexture(commands, shader.mTextures[0], 4, texture, sampler);
}

// 0x0fe8500 _ZN6engine17PrimitiveRenderer8drawMeshEPN2nn3gfx13CommandBufferEPKNS_13PrimitiveMeshERKNS_14PrimitiveParamEPKlSC_
__attribute__((used, noinline)) void PrimitiveRenderer::drawMesh(nn::gfx::CommandBuffer* commands, const PrimitiveMesh* mesh, const PrimitiveParam& param, const int64_t* texture, const int64_t* sampler) noexcept {
    if (!mesh || !mesh->mIndices) return;
    if (mDrawCount >= mDrawLimit) return;
    updateView();
    setParam(param);
    PrimitiveShapes* shapes = mShapes;
    PrimitiveShader& shader = shapes->mShaders[2];
    PrimitiveShader::set(commands, shader, mPixelShader, false);
    int slot = 0;
    uint64_t address[2] = {};
    if (mesh->mPositions) {
        size_t size = sizeof(float[3]) * mesh->mVertexCount;
        mesh->mMemory->getAddress(mesh->mPositions, address);
        nn::gfx::setVertexBuffer(commands, 0, address, 12, size);
        slot = 1;
    }
    if (mesh->mTexCoords) {
        size_t size = sizeof(float[2]) * mesh->mVertexCount;
        mesh->mMemory->getAddress(mesh->mTexCoords, address);
        nn::gfx::setVertexBuffer(commands, slot, address, 8, size);
    }
    setBlocks(commands, shader, texture, sampler);
    int count = mesh->mIndexCount;
    uint64_t indices[2] = {};
    mesh->mMemory->getAddress(mesh->mIndices, indices);
    nn::gfx::drawIndexed(commands, 3, 2, indices, count, 0);
    mDrawCount++;
}

inline void getIndexAddress(const nn::gfx::util::PrimitiveShape* shape, const FrameMemory* memory, uint64_t* out) noexcept { memory->getAddress(shape->getIndices(), out); }

// 0x0fe87a0 _ZN6engine17PrimitiveRenderer9drawShapeEiPN2nn3gfx13CommandBufferEPKNS2_4util14PrimitiveShapeERKNS_14PrimitiveParamEPKlSD_
__attribute__((used, noinline)) void PrimitiveRenderer::drawShape(int topology, nn::gfx::CommandBuffer* commands, const nn::gfx::util::PrimitiveShape* shape, const PrimitiveParam& param, const int64_t* texture, const int64_t* sampler) noexcept {
    if (mDrawCount >= mDrawLimit) return;
    updateView();
    setParam(param);
    PrimitiveShader& shader = mShapes->mShaders[2];
    PrimitiveShader::set(commands, shader, mPixelShader, true);
    FrameMemory* memory = mShapes->mMemory.mObject;
    uint64_t vertices[2] = {};
    size_t stride = shape->getStride();
    size_t size = shape->getVertexSize();
    memory->getAddress(shape->getVertices(), vertices);
    nn::gfx::setVertexBuffer(commands, 0, vertices, stride, size);
    setBlocks(commands, shader, texture, sampler);
    int count = shape->getIndexCount();
    uint64_t indices[2] = {};
    getIndexAddress(shape, memory, indices);
    shape->getIndexSize();
    shape->getIndexCount();
    nn::gfx::drawIndexed(commands, topology, shape->getIndexFormat(), indices, count, 0);
    mDrawCount++;
}

// 0x0fe8a20 _ZN6engine17PrimitiveRenderer8drawQuadEPN2nn3gfx13CommandBufferERKNS_14PrimitiveParamEPKlS9_
__attribute__((used)) void PrimitiveRenderer::drawQuad(nn::gfx::CommandBuffer* commands, const PrimitiveParam& param, const int64_t* texture, const int64_t* sampler) noexcept {
    const PrimitiveMeshes* meshes = mMeshes;
    if (const nn::gfx::util::PrimitiveShape* shape = meshes->mShapes[22]) drawShape(shape->getTopology(), commands, shape, param, texture, sampler);
    else drawMesh(commands, &meshes->mMeshes[22], param, texture, sampler);
}

}  // namespace engine
