// build: lto PrimitiveMeshes.cpp GpuObject.cpp
// level: O3
// The corners, shaders and states for drawing simple shapes.
#include "engine/PrimitiveRenderer.h"

#define USED __attribute__((used))      // called from other files

namespace nn { namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); }}

namespace engine {

static_assert(sizeof(PrimitiveShapes) == 0x19c8, "");

extern char sPrimitiveShaders[];        // 0x1c36000: a file with the shaders

inline uintptr_t alignUp(uintptr_t value, size_t alignment) { return (value + alignment - 1) & -alignment; }

// What the vertices of each shader have.
struct VertexParts { bool position, color, texture, normal; };
static const VertexParts sVertexParts[8] = {
    {true, false, false, false},
    {true, false, false, true},
    {true, false, true, false},
    {true, false, true, true},
    {true, true, false, false},
    {true, true, true, false},
    {true, true, true, false},
    {true, true, true, false},
};
inline const VertexParts& getParts(int kind) {
    const VertexParts& parts = sVertexParts[kind];
    if (static_cast<uint32_t>(kind) >= 8) nn::detail::UnexpectedDefaultImpl("", "", 0);
    return parts;
}
inline int hasInput(const nn::gfx::ResShader* shader, const char* name) {
    if (shader) return nn::gfx::getInterfaceSlot(shader, 0, 0, name) != -1;
    return true;
}
// Every part in a buffer of its own.
bool setSeparate(nn::gfx::VertexStateInfo* info, nn::gfx::VertexAttributeStateInfo* attributes, nn::gfx::VertexBufferStateInfo* buffers, int kind, const nn::gfx::ResShader* shader) {
    const VertexParts& parts = getParts(kind);
    info->setDefault();
    uint32_t count = 0;
    int input;
    auto add = [&](const char* name, int format, int size) {
        attributes[count].setDefault();
        attributes[count].mName = name;
        attributes[count].mBuffer = count;
        attributes[count].mOffset = 0;
        attributes[count].mFormat = format;
        buffers[count].setDefault();
        buffers[count].mStride = size;
        count++;
    };
    input = hasInput(shader, "i_Position");
    if (parts.position && input) add("i_Position", 0x1805, 12);
    input = hasInput(shader, "i_Color");
    if (parts.color && input) add("i_Color", 0x1905, 16);
    input = hasInput(shader, "i_TexCoord");
    if (parts.texture && input) add("i_TexCoord", 0x1705, 8);
    input = hasInput(shader, "i_Normal");
    if (parts.normal && input) add("i_Normal", 0x1805, 12);
    if (count == 0) return false;
    info->mAttributes = attributes;
    info->mAttributeCount = count;
    info->mBufferCount = count;
    info->mBuffers = buffers;
    return true;
}
// All parts in one buffer, except for the colour.
bool setTogether(nn::gfx::VertexStateInfo* info, nn::gfx::VertexAttributeStateInfo* attributes, nn::gfx::VertexBufferStateInfo* buffers, int kind, const nn::gfx::ResShader* shader) {
    const VertexParts& parts = getParts(kind);
    info->setDefault();
    uint32_t count = 0;
    int input;
    size_t stride = 0;
    auto add = [&](const char* name, int format, int size) {
        attributes[count].setDefault();
        attributes[count].mName = name;
        attributes[count].mBuffer = 0;
        attributes[count].mOffset = stride;
        attributes[count].mFormat = format;
        stride += size;
        count++;
    };
    if (!shader) add("i_Position", 0x1805, 12);
    else if (hasInput(shader, "i_Position")) add("i_Position", 0x1805, 12);
    input = hasInput(shader, "i_Normal");
    if (parts.normal && input) add("i_Normal", 0x1805, 12);
    input = hasInput(shader, "i_TexCoord");
    if (parts.texture && input) add("i_TexCoord", 0x1705, 8);
    if (count == 0) return false;
    info->mAttributes = attributes;
    info->mAttributeCount = count;
    buffers[0].setDefault();
    buffers[0].mStride = stride;
    info->mBuffers = buffers;
    info->mBufferCount = 1;
    return true;
}

// The ways to mix colours.
enum BlendKind { cBlend_Normal, cBlend_Add, cBlend_Subtract, cBlend_Multiply, cBlend_Opaque, cBlend_Count };
inline void setBlend(nn::gfx::BlendStateInfo* info, nn::gfx::BlendTargetStateInfo* target, int kind) {
    info->setDefault();
    target->setDefault();
    switch (kind) {
    case cBlend_Normal:
        target->mEnabled = true;
        target->mColorSource = 6; target->mColorTarget = 7; target->mColorOp = 0;
        target->mAlphaSource = 6; target->mAlphaTarget = 7; target->mAlphaOp = 0;
        break;
    case cBlend_Add:
        target->mEnabled = true;
        target->mColorSource = 6; target->mColorTarget = 1; target->mColorOp = 0;
        target->mAlphaSource = 6; target->mAlphaTarget = 1; target->mAlphaOp = 0;
        break;
    case cBlend_Subtract:
        target->mEnabled = true;
        target->mColorSource = 6; target->mColorTarget = 1; target->mColorOp = 2;
        target->mAlphaSource = 6; target->mAlphaTarget = 1; target->mAlphaOp = 2;
        break;
    case cBlend_Multiply:
        target->mEnabled = true;
        target->mColorSource = 0; target->mColorTarget = 2; target->mColorOp = 0;
        target->mAlphaSource = 0; target->mAlphaTarget = 2; target->mAlphaOp = 0;
        break;
    case cBlend_Opaque:
        target->mEnabled = false;
        break;
    }
    info->mTargetCount = 1;
    info->mTargets = target;
}

inline void PrimitiveShapes::initializeBlend(void* device, void** memory, int kind) {
    nn::gfx::BlendStateInfo info{};
    nn::gfx::BlendTargetStateInfo target{};
    setBlend(&info, &target, kind);
    size_t size = nn::gfx::BlendStateImpl::getRequiredMemorySize(info);
    *memory = reinterpret_cast<void*>(alignUp(reinterpret_cast<uintptr_t>(*memory), 8));
    mBlendStates[kind].setMemory(*memory, size);
    *memory = static_cast<char*>(*memory) + size;
    mBlendStates[kind].initialize(device, info);
}

// 0x0fe7880 _ZN6engine15PrimitiveShapesC2Ev
USED PrimitiveShapes::PrimitiveShapes() noexcept {}

// 0x0fe9500 _ZN6engine15PrimitiveShapes10initializeEPvS1_mm
USED void PrimitiveShapes::initialize(void* device, void* memory, size_t memorySize, size_t bufferSize) {
    if (getStateSize() + getShaderSize() + PrimitiveMeshes::getMemorySize() > memorySize) return;
    if (getBufferSize(device) > bufferSize) return;
    void* current = memory;
    if (!initializeStates(device, &current, memorySize)) return;
    if (!initializeShaders(device, &current, memorySize + (static_cast<char*>(current) - static_cast<char*>(memory)))) return;
    initializeMeshes(device, &current, memorySize + (static_cast<char*>(current) - static_cast<char*>(memory)));
}

// 0x0fe95d0 _ZN6engine15PrimitiveShapes13getBufferSizeEPv
USED size_t PrimitiveShapes::getBufferSize(void* device) {
    size_t alignment;
    {
        nn::gfx::BufferInfo info{};
        info.setDefault();
        info.mUsage = 0xc;
        alignment = nn::gfx::Buffer::getAlignment(device, info);
    }
    nn::gfx::MemoryPoolInfo info{};
    info.setDefault();
    info.mProperties = 0x22;
    size_t size = PrimitiveMeshes::getBufferSize(alignment);
    return alignUp(size, nn::gfx::MemoryPool::getAlignment(device, info)) + alignment;
}

inline size_t getBlendSize(int kind) {
    nn::gfx::BlendStateInfo info{};
    nn::gfx::BlendTargetStateInfo target{};
    setBlend(&info, &target, kind);
    return nn::gfx::BlendStateImpl::getRequiredMemorySize(info);
}
// 0x0fea9a0 _ZN6engine15PrimitiveShapes12getStateSizeEv
USED size_t PrimitiveShapes::getStateSize() {
    size_t size = 0;
    for (int i = 0; i < cBlend_Count; i++) size += getBlendSize(i) + 8;
    return size;
}

// 0x0fe9670 _ZN6engine15PrimitiveShapes16initializeStatesEPvPS1_m
USED bool PrimitiveShapes::initializeStates(void* device, void** memory, size_t memorySize) {
    if (getStateSize() > memorySize) return false;
    initializeBlend(device, memory, cBlend_Normal);
    initializeBlend(device, memory, cBlend_Add);
    initializeBlend(device, memory, cBlend_Subtract);
    initializeBlend(device, memory, cBlend_Multiply);
    initializeBlend(device, memory, cBlend_Opaque);
    for (int i = 0; i < 4; i++) {
        nn::gfx::DepthStencilStateInfo info{};
        info.setDefault();
        info.mDepthCompare = 3;
        info.mDepthTest = i == 0 || i == 2;
        info.mDepthWrite = i == 0 || i == 1;
        mDepthStates[i].initialize(device, info);
    }
    for (int shape = 0; shape < 5; shape++) {
        for (int cull = 0; cull < 3; cull++) {
            for (int fill = 0; fill < 3; fill++) {
                nn::gfx::RasterizerStateInfo info{};
                info.setDefault();
                info.mTopology = shape;
                info.mCull = cull;
                info.mFill = fill;
                mRasterizerStates[shape][cull][fill].initialize(device, info);
            }
        }
    }
    return true;
}

// 0x0fe9c80 _ZN6engine15PrimitiveShapes17initializeShadersEPvPS1_m
USED bool PrimitiveShapes::initializeShaders(void* device, void** memory, size_t memorySize) {
    if (getShaderSize() > memorySize) return false;
    mShaderFile = nn::gfx::ResShaderFile::cast(sPrimitiveShaders);
    auto* container = static_cast<nn::gfx::ResShaderContainer*>(mShaderFile->GetFirstBlock());
    container->initialize(device, nullptr, 0, 0);
    nn::gfx::ResShaderVariation* variation = container->mVariations;
    mCodeType = 0;
    if (variation->getProgram(0)->initialize(device) != 0) {
        mCodeType = 2;
        variation->getProgram(2)->initialize(device);
    }
    for (int i = 1, count = container->mVariationCount; i < count; i++) container->mVariations[i].getProgram(mCodeType)->initialize(device);
    for (int i = 0; i < 8; i++) {
        if (!mShaders[i].initialize(mShaderFile, i, device, memory)) return false;
        mShaders[i].findSlots();
    }
    return true;
}

// 0x0fe9fa0 _ZN6engine15PrimitiveShapes13getShaderSizeEv
USED size_t PrimitiveShapes::getShaderSize() {
    size_t size = 0;
    for (int i = 0; i < 8; i++) {
        nn::gfx::VertexStateInfo info{};
        nn::gfx::VertexAttributeStateInfo attributes[4]{};
        nn::gfx::VertexBufferStateInfo buffers[4]{};
        setSeparate(&info, attributes, buffers, i, nullptr);
        size += nn::gfx::VertexState::getRequiredMemorySize(info) + 8;
        setTogether(&info, attributes, buffers, i, nullptr);
        size += nn::gfx::VertexState::getRequiredMemorySize(info) + 8;
    }
    return size;
}

inline void PrimitiveShader::initializeState(bool together, void* device, const nn::gfx::VertexStateInfo& info, const nn::gfx::ResShader* shader, void** memory) {
    size_t size = nn::gfx::VertexState::getRequiredMemorySize(info);
    *memory = reinterpret_cast<void*>(alignUp(reinterpret_cast<uintptr_t>(*memory), 8));
    (together ? mTogether : mSeparate).setMemory(*memory, size);
    *memory = static_cast<char*>(*memory) + size;
    (together ? mTogether : mSeparate).initialize(device, info, shader);
}

// 0x0fed150 _ZN6engine15PrimitiveShader10initializeEPviS1_PS1_
bool PrimitiveShader::initialize(void* file, int kind, void* device, void** memory) {
    auto* container = static_cast<nn::gfx::ResShaderContainer*>(static_cast<nn::gfx::ResShaderFile*>(file)->GetFirstBlock());
    nn::gfx::ResShaderVariation* variation = &container->mVariations[kind];
    if (!variation) return false;
    nn::gfx::ResShader* shader = variation->getProgram(0)->mShader;
    mCode[0] = shader;
    mCode[4] = shader;
    nn::gfx::VertexStateInfo info{};
    nn::gfx::VertexAttributeStateInfo attributes[4]{};
    nn::gfx::VertexBufferStateInfo buffers[4]{};
    if (!setSeparate(&info, attributes, buffers, kind, shader)) return false;
    initializeState(false, device, info, shader, memory);
    if (!setTogether(&info, attributes, buffers, kind, shader)) return false;
    initializeState(true, device, info, shader, memory);
    findSlots();
    return true;
}

inline size_t getShapeAlignment(void* device) {
    nn::gfx::BufferInfo info{};
    info.setDefault();
    info.mUsage = 0xc;
    return nn::gfx::Buffer::getAlignment(device, info);
}

// 0x0fecfa0 _ZN6engine15PrimitiveShapes16initializeMeshesEPvPS1_m
USED bool PrimitiveShapes::initializeMeshes(void* device, void** memory, size_t memorySize) {
    size_t size = PrimitiveMeshes::getBufferSize(getShapeAlignment(device));
    {
        GpuPtr<FrameMemory> buffer{Uninitialized()};
        createFrameMemory(&buffer, size, 1, 0xc);
        mMemory = buffer;
    }
    mMemory->map(0);
    mMeshes.initialize(mMemory.mObject, memory, memorySize);
    if (!PrimitiveMeshes::createPoint(mMemory.mObject, &mMeshes.mMeshes[13])) return false;
    if (!PrimitiveMeshes::createLine(mMemory.mObject, &mMeshes.mMeshes[12])) return false;
    if (!PrimitiveMeshes::createTriangle(false, mMemory.mObject, &mMeshes.mMeshes[14])) return false;
    if (!PrimitiveMeshes::createTriangle(true, mMemory.mObject, &mMeshes.mMeshes[15])) return false;
    mMemory->unmap();
    return true;
}

// 0x0fed7e0 _ZN6engine15PrimitiveShaderD2Ev
// 0x0fe7d00 _ZN6engine15PrimitiveShapesD2Ev
USED PrimitiveShapes::~PrimitiveShapes() {}

}  // namespace engine
