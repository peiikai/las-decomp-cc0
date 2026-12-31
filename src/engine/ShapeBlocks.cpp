// build: lto ShaderBlocks.cpp ResDic.cpp
// flags: -g
// The blocks, textures and vertices that all shape renderers set.
#include <algorithm>
#include <string>

#include "engine/SceneModel.h"
#include "engine/ShaderBlocks.h"

#define USED __attribute__((used))      // called from other files

namespace nn { namespace gfx {
void setVertexState(CommandBuffer* commands, const void* state) noexcept;       // 0x113edd0
void setVertexBuffer(CommandBuffer* commands, int index, const GpuAddress* address, ptrdiff_t stride, size_t size) noexcept;     // 0x113ef40
}}  // namespace nn::gfx

namespace engine {

inline std::vector<BlockIndex>::iterator findBlock(std::vector<BlockIndex>& list, const ShaderSlots* slots, ShaderBlockSource* source) {
    return std::find_if(list.begin(), list.end(), [&](const BlockIndex& x) { return x.mSlots == slots && x.mSource == source; });
}
__attribute__((always_inline)) inline int getBlock(std::vector<BlockIndex>& list, const ShaderSlots* slots, ShaderBlockSource* source, const nn::util::ResDic* const& names) {
    std::vector<BlockIndex>::iterator found = findBlock(list, slots, source);
    if (found == list.end()) {
        const char* name = source->getName().c_str();
        int index = findName(names, name);
        list.push_back({slots, source, index});
        found = findBlock(list, slots, source);
    }
    return found->mIndex;
}

// 0x1030670 _ZN6engine7bindOneEPNS_13ShapeRendererEPN2nn3gfx13CommandBufferEimPKNS_11ShaderSlotsEPKNS_11ShadingInfoE
USED void bindOne(ShapeRenderer* renderer, nn::gfx::CommandBuffer* commands, int frame, uint64_t block, const ShaderSlots* slots, const ShadingInfo* info) {
    ShaderBlockSource* source = reinterpret_cast<ShaderBlockSource*>(block);
    int index = getBlock(renderer->mUnknown88, slots, source, info->mBlockNames);
    if (index >= 0) setConstantBlock(commands, slots, index, source->getBuffer(frame), source->getSize());
}

inline std::vector<BlockIndex>::iterator findStorage(std::vector<BlockIndex>& list, const ShaderSlots* slots, ShaderBlockSource* source) {
    return std::find_if(list.begin(), list.end(), [&](const BlockIndex& x) { return x.mSlots == slots && x.mSource == source; });
}
__attribute__((always_inline)) inline int getStorage(std::vector<BlockIndex>& list, const ShaderSlots* slots, ShaderBlockSource* source, const nn::util::ResDic* const& names) {
    std::vector<BlockIndex>::iterator found = findStorage(list, slots, source);
    if (found == list.end()) {
        const char* name = source->getName().c_str();
        int index = findName(names, name);
        list.push_back({slots, source, index});
        found = findStorage(list, slots, source);
    }
    return found->mIndex;
}

// 0x1030eb0 _ZN6engine7bindOwnEPNS_13ShapeRendererEPN2nn3gfx13CommandBufferEiPKNS_11ShaderSlotsEPKPKNS_11ShadingInfoE
USED void bindOwn(ShapeRenderer* renderer, nn::gfx::CommandBuffer* commands, int frame, const ShaderSlots* slots, const ShadingInfo* const* info) {
    const ShadingInfo* own = *info;
    for (ShaderBlockSource* source : renderer->mUnknown20) {
        int index = getStorage(renderer->mUnknown88, slots, source, own->mStorageNames);
        if (index >= 0) setStorageBlock(commands, slots, index, source->getBuffer(frame), source->getSize());
    }
}

struct MaterialInfo {                   // what a material uses. Names are ours
    uint8_t mUnknown0[0x20];
    const ShadingInfo* mShading;        // +0x20: its texture names and slots
    uint8_t mUnknown28[0x20];
    const nn::util::ResDic* mTextures;  // +0x48
};

static inline const char* getText(const nn::util::ResString* text) { return text->mText; }

static inline void setTexture(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, int slot, int64_t texture, int64_t sampler) { setTextureBlock(commands, slots, slot, &texture, &sampler); }
// 0x1030b70 _ZNSt3__16vectorIN6engine12TextureIndexENS_9allocatorIS2_EEE21__push_back_slow_pathIS2_EEvOT_
// 0x102fd20 _ZN6engine9bindOtherEPNS_13ShapeRendererEPN2nn3gfx13CommandBufferEPKNS_11ShaderSlotsEPKNS_10BlockOwnerEPKPKNS_11ShadingInfoE
USED void bindOther(ShapeRenderer* renderer, nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, const BlockOwner* view, const ShadingInfo* const* info) {
    if (!renderer->mUnknown60) {
        const ShadingInfo* own = *info;
        int count = own->mTextureCount;
        const MaterialInfo* material = reinterpret_cast<const MaterialInfo*>(view->mInfo);
        const ShadingInfo* shading = material->mShading;
        std::vector<TextureIndex>& textures = renderer->mUnknown68;
        textures.clear();
        textures.reserve(count);
        for (int i = 0; i < count; i++) {
            const char* name = own->mSamplerNames ? getText(own->mSamplerNames->mEntries[i + 1].mKey) : nullptr;
            int found = findName(shading->mTextureSlots, name);
            if (found != -1) {
                int texture = findName(material->mTextures, getText(shading->mTextureNames[found]));
                textures.push_back({i, texture});
            }
        }
        renderer->mUnknown60 = true;
    }
    std::vector<TextureIndex>& textures = renderer->mUnknown68;
    for (size_t i = 0; textures.size() > i; i++) {
        int slot = textures[i].mSlot, index = textures[i].mTexture;
        int64_t sampler = reinterpret_cast<const int64_t*>(view->mInfo->mPrograms)[index], texture = reinterpret_cast<const int64_t* const&>(view->mUnknown50[8])[index];
        setTexture(commands, slots, slot, texture, sampler);
    }
}

// 0x1031770 _ZN6engine12bindSkeletonEPN2nn3gfx13CommandBufferEiPKNS_11ShaderSlotsEaPKNS_10BlockOwnerE
USED void bindSkeleton(nn::gfx::CommandBuffer* commands, int frame, const ShaderSlots* slots, int8_t block, const BlockOwner* skeleton) noexcept {
    const uint8_t* blocks = reinterpret_cast<const uint8_t*>(skeleton->mBlock);
    const nn::gfx::Buffer* buffer = blocks ? reinterpret_cast<const nn::gfx::Buffer*>(blocks + long(frame) * 0x48) : nullptr;
    if (block >= 0 && skeleton->mFlags & 1) setStorageBlockWide(commands, slots, block, buffer, skeleton->mStorageSize);
}

struct VertexInfo {
    struct Size { uint32_t mSize; uint8_t mUnknown4[12]; };
    struct Stride { int mStride; uint8_t mUnknown4[12]; };
    uint8_t mUnknown0[0x28];
    const nn::gfx::Buffer* const* mBuffers;         // +0x28
    const Size* mSizes;                 // +0x30
    const Stride* mStrides;             // +0x38
    uint8_t mUnknown40[0xd];
    uint8_t mBufferCount;               // +0x4d
};
struct ShapeInfo { uint8_t mUnknown0[0x10]; const VertexInfo* mVertices; };
const nn::gfx::Buffer* getVertexBuffer(const BlockOwner* shape, int index, int frame) noexcept;      // 0x1132970

// 0x1030cb0 _ZN6engine12bindVerticesEPvPN2nn3gfx13CommandBufferEiPKNS_10BlockOwnerE
USED void bindVertices(void* resource, nn::gfx::CommandBuffer* commands, int subMesh, const BlockOwner* shape) noexcept {
    nn::gfx::setVertexState(commands, static_cast<const void* const*>(resource)[subMesh]);
    const VertexInfo* vertices = reinterpret_cast<const ShapeInfo*>(shape->mInfo)->mVertices;
    int count = vertices->mBufferCount;
    if (shape->mFlags & 4) {
        for (int i = 0; i < count; i++) {
            nn::gfx::GpuAddress address{};
            nn::gfx::getAddress(getVertexBuffer(shape, i, Graphics::instance().mResources->mFrame), &address);
            nn::gfx::setVertexBuffer(commands, i, &address, vertices->mStrides[i].mStride, vertices->mSizes[i].mSize);
        }
    } else {
        for (int i = 0; i < count; i++) {
            nn::gfx::GpuAddress address{};
            nn::gfx::getAddress(vertices->mBuffers[i], &address);
            nn::gfx::setVertexBuffer(commands, i, &address, vertices->mStrides[i].mStride, vertices->mSizes[i].mSize);
        }
    }
}

}  // namespace engine
