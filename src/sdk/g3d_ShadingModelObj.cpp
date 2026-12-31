// nn::g3d: a shading model in use: the keys that select a program. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d_Shader.h"
namespace nn {
namespace gfx { namespace util { void SetBufferDebugLabel(detail::Buffer* buffer, const char* label); } }        // 0x1148a70
namespace g3d {
// OPEN 0x113cc70 _ZN2nn3g3d15ShadingModelObj18InitializeArgument19CalculateMemorySizeEv: 3 words, place of one select
void ShadingModelObj::InitializeArgument::CalculateMemorySize() {
    const ResShadingModel* r = resource; const int optionCount = r->staticOptionCount; staticKeyBlock.Initialize(); branchKeyBlock.Initialize(); dirtyFlagBlock.Initialize(); uniformBlockBlock.Initialize(); staticKeyBlock.size = sizeof(u32) * r->GetStaticKeyLength(); branchKeyBlock.size = sizeof(u32) * r->GetStaticKeyLength(); const int count = bufferingCount; const int setCount = count > 1 ? count + 1 : 1; const int flagSize = static_cast<int>(util::AlignUp(static_cast<u32>(optionCount), 32u) >> 3) * setCount; dirtyFlagBlock.size = flagSize; uniformBlockBlock.size = sizeof(gfx::detail::Buffer) * count;
    layout.Initialize(); layout.Append(&staticKeyBlock); layout.Append(&branchKeyBlock); layout.Append(&dirtyFlagBlock); layout.Append(&uniformBlockBlock);
}
// OPEN 0x113cd70 _ZN2nn3g3d15ShadingModelObj10InitializeERKNS1_18InitializeArgumentEPvm: two selects are branches in the original
bool ShadingModelObj::Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize) {
    if (argument.layout.alignment == 0) { return false; }
    if (argument.layout.size > bufferSize) { return false; }
    ResShadingModel* r = argument.resource; resource = r; flag = 0; bufferingCount = static_cast<u8>(argument.bufferingCount); staticKey = argument.staticKeyBlock.Get<u32>(buffer); branchKey = argument.branchKeyBlock.Get<u32>(buffer); uniformBlocks = argument.uniformBlockBlock.Get<gfx::detail::Buffer>(buffer); uniformBlockSize = 0; p30 = 0; p38 = 0; p78 = 0; memory = buffer;
    dirtyFlags.Initialize(r->GetStaticOptionCount(), bufferingCount, argument.dirtyFlagBlock.Get(buffer), argument.dirtyFlagBlock.size);
    resource->WriteDefaultStaticKey(staticKey); CopyKey(staticKey, staticKey + resource->GetStaticKeyLength(), branchKey);
    range.begin = resource->keyTable + resource->GetStaticKeyLength(); range.end = range.begin + resource->GetKeyLength() * resource->GetProgramCount();
    return true;
}
// 0x113cfd0 _ZN2nn3g3d15ShadingModelObj20SetupBlockBufferImplEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolEl
void ShadingModelObj::SetupBlockBufferImpl(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset) {
    const size_t size = CalculateBlockBufferSize(device) / bufferingCount; dirtyFlags.ClearAll();
    gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(size); info.GetAccess() = 0x10;
    for (int i = 0; i < bufferingCount; ++i) {
        gfx::detail::Buffer* block = &uniformBlocks[i]; new (block) gfx::detail::Buffer(); block->Initialize(device, info, pool, offset, size); gfx::util::SetBufferDebugLabel(block, "g3d_OptionUniformBlock");
        offset += util::AlignUp(size, GetBlockBufferAlignment(device));
    }
    uniformBlockSize = size;
    const int index = resource->optionBlockIndex;
    if (index >= 0) { const ResUniformBlockVar* var = &resource->uniformBlocks[index]; if (var->size > 0) { for (int i = 0; i < bufferingCount; ++i) { gfx::detail::Buffer* block = &uniformBlocks[i]; void* data = block->Map(); memset(data, 0, var->size); block->FlushMappedRange(0, uniformBlockSize); block->Unmap(); } } }
    flag |= 1;
}
// 0x113d360 _ZN2nn3g3d15ShadingModelObj9CalculateEi
void ShadingModelObj::Calculate(int bufferIndex) {
    if (uniformBlockSize == 0) { return; }
    dirtyFlags.Flush(); const u32 bit = 1 << bufferIndex; if (!(dirtyFlags.dirtyBuffers & bit)) { return; }
    void* dest = uniformBlocks[bufferIndex].Map();
    for (int i = 0, count = DirtyFlagSet::GetWordCount(resource->GetStaticOptionCount()); i < count; ++i) {
        u32 bits = dirtyFlags.TakeBufferWords(bufferIndex)[i];
        while (bits != 0) {
            const int place = 31 - CountLeadingZeros(bits); const ResShaderOption* option = resource->GetStaticOption(32 * i + place);
            if (option->HasBranchOffset()) { const u32* values = option->choiceValues; const int choice = option->ReadStaticKey(branchKey); u32* target = reinterpret_cast<u32*>(static_cast<u8*>(dest) + option->GetBranchOffset()); *target = values[choice]; } bits ^= 1 << place;
        }
    }
    dirtyFlags.ClearBuffer(bufferIndex); { const size_t size = uniformBlockSize; uniformBlocks[bufferIndex].FlushMappedRange(0, size); } uniformBlocks[bufferIndex].Unmap();
}
// 0x113d590 _ZN2nn3g3d15ShadingModelObj14ClearStaticKeyEv
void ShadingModelObj::ClearStaticKey() {
    for (int i = 0, count = resource->GetStaticOptionCount(); i < count; ++i) {
        const ResShaderOption* option = resource->GetStaticOption(i); const int choice = option->GetDefaultChoice();
        if (option->IsBranch()) { option->WriteStaticKey(branchKey, choice); if (option->branchOffset != 0) { dirtyFlags.Set(i); } } else { option->WriteStaticKey(staticKey, choice); }
    }
}
// 0x113d660 _ZN2nn3g3d15ShadingModelObj14WriteStaticKeyEii
void ShadingModelObj::WriteStaticKey(int index, int choice) {
    const ResShaderOption* option = resource->GetStaticOption(index);
    if (option->IsBranch()) { option->WriteStaticKey(branchKey, choice); if (option->branchOffset != 0) { dirtyFlags.Set(index); } } else { option->WriteStaticKey(staticKey, choice); }
}
} }  // namespace nn::g3d
