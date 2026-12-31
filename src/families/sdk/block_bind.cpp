// build: lto ../../engine/ResDic.cpp
// flags: -g
// Binding a buffer to the block of the same name in a shader, in every stage that has it. Names are guesses.
#include <string>
#include "engine/ResDic.h"

namespace nn { namespace gfx { namespace detail {       // as in sdk/gfx.h, which has its own dictionary class
struct GpuAddress { void* data = nullptr; uint64_t offset = 0; };
class Buffer { public: void GetGpuAddress(GpuAddress* out) const; };
class CommandBuffer {
public:
    void SetConstantBuffer(int slot, int stage, const GpuAddress& address, size_t size);
    void SetUnorderedAccessBuffer(int slot, int stage, const GpuAddress& address, size_t size);
};
}}}

namespace engine {
using nn::util::ResDic;
struct Shading {
    char _0[0x60];
    const ResDic* mBlocks;                              // 0x60
    char _68[0x10];
    const ResDic* mStorageBlocks;                       // 0x78
};
struct ShadingModel { char _0[0x40]; const Shading* const* mShading; };             // 0x40
enum { StageCount = 6 };
struct ShaderSlotTable {
    char _0[0x10];
    const int* mBlocks;                                 // 0x10: of block * StageCount + stage; -1: the stage does not use it
    const int* mStorageBlocks;                          // 0x18
};
struct ShaderProgram { char _0[0x28]; const ShaderSlotTable* mSlots; char _30[8]; const ShadingModel* mModel; };       // 0x28, 0x38
struct FrameBuffer {                                    // a buffer for each frame
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual const nn::gfx::detail::Buffer* getBuffer(int frame) const;              // slot 0x30
    virtual size_t getSize() const;                     // slot 0x38
    virtual const std::string& getName() const;         // slot 0x40
};
using nn::gfx::detail::CommandBuffer;
#define BIND(FUNCTION, SLOTS, INDEX) \
    if (SLOTS[INDEX * StageCount + 0] != -1) commands->FUNCTION(SLOTS[INDEX * StageCount + 0], 0, address, size); \
    if (SLOTS[INDEX * StageCount + 1] != -1) commands->FUNCTION(SLOTS[INDEX * StageCount + 1], 3, address, size); \
    if (SLOTS[INDEX * StageCount + 2] != -1) commands->FUNCTION(SLOTS[INDEX * StageCount + 2], 4, address, size); \
    if (SLOTS[INDEX * StageCount + 3] != -1) commands->FUNCTION(SLOTS[INDEX * StageCount + 3], 5, address, size)

struct MaterialShaders {
    struct Entry { char _0[0x18]; const ShaderProgram* program; };
    void bindBlock(CommandBuffer* commands, int frame, const FrameBuffer* buffer) const;
    void bindStorageBlock(CommandBuffer* commands, int frame, const FrameBuffer* buffer) const;
    const ShaderProgram* getProgram() const { return mEntries[mCurrent].program; }
    Entry mEntries[2];
    char _40[8];
    int mCurrent;                                       // 0x48
};
inline int findBlock(const ResDic* names, const char* name) {
    if (__builtin_expect(names != nullptr, 1)) return names->find(name);
    return -1;
}
// family 0x1028160 _ZNK6engine15MaterialShaders9bindBlockEPN2nn3gfx6detail13CommandBufferEiPKNS_11FrameBufferE
__attribute__((used, noinline)) void MaterialShaders::bindBlock(CommandBuffer* commands, int frame, const FrameBuffer* buffer) const {
    const ShaderProgram* program = getProgram();
    const ShaderSlotTable* slots = program->mSlots;
    const ShadingModel* model = program->mModel;
    const char* name = buffer->getName().c_str();
    int index = findBlock((*model->mShading)->mBlocks, name);
    if (index < 0) return;
    const nn::gfx::detail::Buffer* data = buffer->getBuffer(frame);
    size_t size = buffer->getSize();
    nn::gfx::detail::GpuAddress address;
    data->GetGpuAddress(&address);
    BIND(SetConstantBuffer, slots->mBlocks, index);
}
// family 0x10284c0 _ZNK6engine15MaterialShaders16bindStorageBlockEPN2nn3gfx6detail13CommandBufferEiPKNS_11FrameBufferE
__attribute__((used, noinline)) void MaterialShaders::bindStorageBlock(CommandBuffer* commands, int frame, const FrameBuffer* buffer) const {
    const ShaderProgram* program = getProgram();
    const ShaderSlotTable* slots = program->mSlots;
    const ShadingModel* model = program->mModel;
    const char* name = buffer->getName().c_str();
    int index = findBlock((*model->mShading)->mStorageBlocks, name);
    if (index < 0) return;
    const nn::gfx::detail::Buffer* data = buffer->getBuffer(frame);
    size_t size = buffer->getSize();
    nn::gfx::detail::GpuAddress address;
    data->GetGpuAddress(&address);
    BIND(SetUnorderedAccessBuffer, slots->mStorageBlocks, index);
}

template <int Id, int Model, int Buffer> struct BlockBinder {           // a class with one buffer of its own
    void bind(CommandBuffer* commands, int frame, const ShaderSlotTable* slots) const;
    char _0[Model];
    const ShadingModel* mModel;
    char _8[Buffer - Model - 8];
    const FrameBuffer* mBuffer;
};
template <int Id, int Model, int Buffer> __attribute__((used, noinline)) void BlockBinder<Id, Model, Buffer>::bind(CommandBuffer* commands, int frame, const ShaderSlotTable* slots) const {
    const Shading* shading = *mModel->mShading;
    const char* name = mBuffer->getName().c_str();
    int index = findBlock(shading->mBlocks, name);
    if (index == -1) return;
    const nn::gfx::detail::Buffer* data = mBuffer->getBuffer(frame);
    size_t size = mBuffer->getSize();
    nn::gfx::detail::GpuAddress address;
    data->GetGpuAddress(&address);
    BIND(SetConstantBuffer, slots->mBlocks, index);
}
// family 0xff3210 _ZNK6engine11BlockBinderILi1ELi56ELi128EE4bindEPN2nn3gfx6detail13CommandBufferEiPKNS_15ShaderSlotTableE
template struct BlockBinder<1, 0x38, 0x80>;
// family 0xff4a80 _ZNK6engine11BlockBinderILi2ELi56ELi112EE4bindEPN2nn3gfx6detail13CommandBufferEiPKNS_15ShaderSlotTableE
template struct BlockBinder<2, 0x38, 0x70>;
// family 0x1041ca0 _ZNK6engine11BlockBinderILi3ELi56ELi128EE4bindEPN2nn3gfx6detail13CommandBufferEiPKNS_15ShaderSlotTableE
template struct BlockBinder<3, 0x38, 0x80>;

struct BlockUser {
    void bindMore(CommandBuffer* commands, int frame, const ShaderSlotTable* slots, void* a, void* b, void* c) const;       // 0xfde980
    void bind(CommandBuffer* commands, int frame, const ShaderSlotTable* slots, void* a, void* b, void* c) const;
    char _0[0x40];
    const Shading* const* mShading;                     // 0x40
    char _48[8];
    const FrameBuffer* mBuffer;                         // 0x50
};
// family 0xff2030 _ZNK6engine9BlockUser4bindEPN2nn3gfx6detail13CommandBufferEiPKNS_15ShaderSlotTableEPvS9_S9_
__attribute__((used, noinline)) void BlockUser::bind(CommandBuffer* commands, int frame, const ShaderSlotTable* slots, void* a, void* b, void* c) const {
    bindMore(commands, frame, slots, a, b, c);
    const Shading* shading = *mShading;
    const char* name = mBuffer->getName().c_str();
    int index = findBlock(shading->mBlocks, name);
    if (index < 0) return;
    const nn::gfx::detail::Buffer* data = mBuffer->getBuffer(frame);
    size_t size = mBuffer->getSize();
    nn::gfx::detail::GpuAddress address;
    data->GetGpuAddress(&address);
    BIND(SetConstantBuffer, slots->mBlocks, index);
}
}
