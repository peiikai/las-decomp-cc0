// nn::g3d: shading models, their options and programs. Names after nn::g3d as far as known, others are guesses.
#pragma once
#include "sdk/g3d.h"
namespace nn {
namespace os { struct MutexType { u64 data[4]; }; void InitializeMutex(MutexType* mutex, bool isRecursive, int lockLevel); void LockMutex(MutexType* mutex); void UnlockMutex(MutexType* mutex); }
namespace g3d {
class ResShadingModel; class ResShaderProgram;
inline u32* CopyKey(const u32* first, const u32* last, u32* out) { const size_t n = last - first; if (n > 0) { memmove(out, first, sizeof(u32) * n); } return out + n; }        // as std::copy
inline bool EqualKey(const u32* first, const u32* last, const u32* other) { for (; first != last; ++first, ++other) { if (*first != *other) { return false; } } return true; }        // as std::equal
inline void FillKey(u32* key, u32 value, int count) { for (int i = 0; i < count; ++i) { key[i] = value; } }
class ResShaderOption {                                                    // 0x28 bytes
public:
    int GetDefaultChoice() const { return defaultChoice; } bool IsBranch() const { return (flag & 1) != 0; } int GetBranchOffset() const { return branchOffset - 1; } bool HasBranchOffset() const { return branchOffset != 0; }
    void WriteStaticKey(u32* key, int choice) const; int ReadStaticKey(const u32* key) const;        // 0x113c0a0, 0x113c0d0
    void WriteDynamicKey(u32* key, int choice) const { u32* word = &key[bit32Index - keyOffset]; *word = (*word & ~mask) | choice << shift; }
    const BinString* name; const ResDic* choiceDic; const u32* choiceValues; u8 choiceCount, defaultChoice; u16 branchOffset; u8 flag, keyOffset, bit32Index, shift; u32 mask, pad;       // 0, 8, 0x10, 0x18, 0x19, 0x1a, 0x1c ... 0x1f, 0x20
};
class ResShaderArchive {
public:
    typedef void (*UpdateProgramCallback)(gfx::detail::Device* device, ResShadingModel* model, int index); enum { Flag_Specialized = 1 << 1, Flag_SpecializedSupported = 1 << 3, Flag_Setup = 1 << 7 };
    inline void CheckSpecialized(gfx::detail::Device* device); void Setup(gfx::detail::Device* device, os::MutexType* mutexes);       // 0x113c750; a mutex for each model, or none
    u64 p0[2]; ResShadingModel* models; u64 p18[2]; UpdateProgramCallback updateProgramCallback; os::MutexType* mutexes; u64 p38; u16 modelCount, flag;       // 0x10, 0x28, 0x30, 0x40, 0x42
};
class ResShaderProgram {                                                   // 0x40 bytes
public:
    enum { Flag_UpdateRequired = 1, Flag_Setup = 2, Flag_Specialized = 4, Flag_Source = 8, Flag_Binary = 0x10 };
    void Update(gfx::detail::Device* device);                              // 0x113bf40
    void Load(gfx::detail::CommandBuffer* commandBuffer) const; const gfx::detail::Shader* GetShader() const;       // 0x113c000, 0x113c050
    bool InitializeSpecialized(gfx::detail::Device* device); void Initialize(gfx::detail::Device* device, bool skipsSpecialized); void SetupLocations();       // 0x113b7d0, 0x113b8c0, 0x113b9a0
    void Cleanup(gfx::detail::Device* device); int GetCodeType() const { return flag & Flag_Specialized ? 0 : flag & Flag_Binary ? 1 : flag & Flag_Source ? 2 : -1; }
    int* locations[4]; gfx::ResShaderVariation* variation; ResShadingModel* model; u32 p30; u16 flag, p36; u64 p38;       // 0x20, 0x28, 0x34
};
struct ProgramKeyRange { const u32 *begin, *end; };                         // the keys of the programs that share a static key
struct ResUniformVar { int GetOffset() const { return offsetPlusOne - 1; } const BinString* name; u32 p8; u16 offsetPlusOne; u8 pe, pf; };        // 0x10 bytes: 0xc
struct ResUniformBlockVar {                                                // 0x20 bytes: 0, 8, 0x1a
    __attribute__((always_inline)) const ResUniformVar* FindUniform(const char* name) const { const int index = ResDic::FindIndex(uniformDic, name); return index != ResDic::Npos ? &uniforms[index] : nullptr; }
    const ResUniformVar* uniforms; const ResDic* uniformDic; u64 p10; u16 p18, size; u32 p1c;
};
class ResShadingModel {
public:
    void Cleanup(gfx::detail::Device* device);                             // 0x113c120
    void WriteDefaultStaticKey(u32* key) const; void WriteDefaultDynamicKey(u32* key) const; void WriteInvalidDynamicKey(u32* key) const; int FindProgramIndex(const ProgramKeyRange& range, const u32* dynamicKey) const;       // 0x113c210, 0x113c2e0, 0x113c3b0, 0x113c3e0
    bool FindProgramRange(ProgramKeyRange* range, const u32* staticKey) const; inline void Setup(gfx::detail::Device* device, os::MutexType* mutex);       // 0x113c500
    int GetStaticOptionCount() const { return staticOptionCount; } int GetDynamicOptionCount() const { return dynamicOptionCount; } int GetProgramCount() const { return programCount; }
    int GetStaticKeyLength() const { return staticKeyLength; } int GetDynamicKeyLength() const { return dynamicKeyLength; } int GetKeyLength() const { return GetStaticKeyLength() + GetDynamicKeyLength(); }
    const ResShaderOption* GetStaticOption(int i) const { return &staticOptions[i]; } const ResShaderOption* GetDynamicOption(int i) const { return &dynamicOptions[i]; } ResShaderProgram* GetProgram(int i) const { return &programs[i]; }
    const BinString* name; const ResShaderOption* staticOptions; const ResDic* staticOptionDic; const ResShaderOption* dynamicOptions; const ResDic* dynamicOptionDic; u64 p28[6]; const ResUniformBlockVar* uniformBlocks; u64 p60[5]; ResShaderProgram* programs; const u32* keyTable; ResShaderArchive* archive; const BinString* const* const* slotNames; gfx::ResShaderFile* shaderFile; os::MutexType* mutex; u64 pb8[5]; int defaultProgramIndex; u16 staticOptionCount, dynamicOptionCount, programCount; u8 staticKeyLength, dynamicKeyLength; u8 attributeCount, samplerCount, imageCount, uniformBlockCount; s8 materialBlockIndex, pf1[2], optionBlockIndex; u8 storageBlockCount, pf5[11];       // 8, 0x10, 0x18, 0x20, 0x58, 0x88, 0x90, 0x98, 0xa8, 0xb0, 0xe0, 0xe4, 0xe6, 0xe8, 0xea, 0xeb, 0xf0
};
class ResShaderAssign { public: int GetStaticOptionCount() const { return staticOptionCount; } const char* GetStaticOptionName(int i) const { return staticOptionDic != nullptr ? staticOptionDic->GetKey(i) : nullptr; } const char* GetStaticOption(int i) const { return staticOptions[i]->GetData(); } u64 p0[6]; const BinString* const* staticOptions; const ResDic* staticOptionDic; u32 p40; u16 p44, staticOptionCount; };       // 0x30, 0x38, 0x46
class ShadingModelObj {                                                    // 0x88 bytes
public:
    struct InitializeArgument { void CalculateMemorySize(); ResShadingModel* resource; MemoryLayout layout; MemoryBlock staticKeyBlock, branchKeyBlock, dirtyFlagBlock, uniformBlockBlock; int bufferingCount; };       // 0x113cc70; 0, 8, 0x18 ..., 0x98
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize);        // 0x113cd70
    size_t GetUniformBlockSize() const { const int index = resource->optionBlockIndex; return index < 0 ? 0 : resource->uniformBlocks[index].size; }
    size_t GetBlockBufferAlignment(gfx::detail::Device* device) const { const size_t size = GetUniformBlockSize(); gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(size); info.GetAccess() = 0x10; return gfx::detail::Buffer::GetBufferAlignment(device, info); }
    size_t CalculateBlockBufferSize(gfx::detail::Device* device) const { const int index = resource->optionBlockIndex; if (index < 0) { return 0; } return util::AlignUp(GetUniformBlockSize(), GetBlockBufferAlignment(device)) * bufferingCount; }
    void SetupBlockBufferImpl(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset); void Calculate(int bufferIndex);        // 0x113cfd0, 0x113d360
    void ClearStaticKey(); void WriteStaticKey(int option, int choice); void WriteStaticKey(const ResShaderAssign* assign);       // 0x113d590, 0x113d660, 0x113da00
    ResShadingModel* resource; u32 flag, pc; u32 *staticKey, *branchKey; ProgramKeyRange range; u64 p30, p38; gfx::detail::Buffer* uniformBlocks; size_t uniformBlockSize; u8 bufferingCount, p51[7]; DirtyFlagSet dirtyFlags; u64 p78; void* memory;       // 0, 0x10, 0x18, 0x20, 0x40, 0x50, 0x58, 0x80
};
class ShaderSelector {                                                     // 0x30 bytes
public:
    struct InitializeArgument { void CalculateMemorySize(); ShadingModelObj* shadingModel; MemoryLayout layout; MemoryBlock keyBlock, lastKeyBlock, programKeyBlock; };       // 0x113d700; 0, 8, 0x18, 0x38, 0x58
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize); bool UpdateProgram(gfx::detail::Device* device);       // 0x113d7b0, 0x113d8e0
    ShadingModelObj* shadingModel; u32 *dynamicKey, *lastKey, *programKey; ResShaderProgram* program; void* memory;       // 0, 8, 0x10, 0x18, 0x20, 0x28
};
}  // namespace g3d
}  // namespace nn
