// build: lto ../../engine/ResDic.cpp
// flags: -g
// A shader of a file with the options that are chosen once, when it is made. Names are guesses.
#include "engine/ResDic.h"
#include "engine/FixedString.h"
#include "engine/Heap.h"
#include "engine/GraphicsResources.h"

namespace nn { namespace g3d {                          // as in sdk/g3d_Shader.h, which has its own dictionary class
using util::ResDic;
struct ResOption { char _0[8]; const ResDic* choices; char _10[0x18]; };       // 0x28 bytes
struct ProgramKeyRange { int mBegin, mEnd; void* mData; };
class ResShadingModel {                                 // 0x100 bytes
public:
    bool FindProgramRange(ProgramKeyRange* range, const uint32_t* staticKey) const;      // 0x113c500
    void* _0; const ResOption* options; const ResDic* optionDic; char _18[0xe8];
};
struct MemoryBlock { MemoryBlock() { Initialize(); } void Initialize() { size = 0; alignment = 8; bias = 0; offset = -1; } size_t size, alignment, bias; ptrdiff_t offset; };
struct MemoryLayout { void Clear() { size = 0; alignment = 0; }  size_t size, alignment; };
struct DirtyFlagSet {                                   // 0x20 bytes
    DirtyFlagSet() : words(nullptr), bufferWords(nullptr), bufferCount(0), wordCount(0), bitCount(0), isDirty(0), dirtyBuffers(0) {}
    uint32_t* words; uint32_t* bufferWords; int bufferCount, wordCount, bitCount; uint8_t isDirty, dirtyBuffers, pad[2];
};
class ShadingModelObj {                                 // 0x88 bytes
public:
    struct InitializeArgument {
        explicit InitializeArgument(const ResShadingModel* model) : resource(model), bufferingCount(1) { layout.Clear(); }
        void CalculateMemorySize();                     // 0x113cc70
        const ResShadingModel* resource; MemoryLayout layout; MemoryBlock staticKeyBlock, branchKeyBlock, dirtyFlagBlock, uniformBlockBlock; int bufferingCount;
    };
    ShadingModelObj() : resource(nullptr), flag(0), staticKey(nullptr), branchKey(nullptr), range(), p30(0), p38(0), uniformBlocks(nullptr), uniformBlockSize(0), bufferingCount(0), p78(0), memory(nullptr) {}
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize);        // 0x113cd70
    size_t CalculateBlockBufferSize(void* device) const;                    // 0x113cf40
    size_t GetBlockBufferAlignment(void* device) const;                     // 0x113ced0
    bool SetupBlockBuffer(void* device, engine::MemoryPool* pool, ptrdiff_t offset, size_t size);         // 0x113d290
    void ClearStaticKey();                              // 0x113d590
    void WriteStaticKey(int option, int choice);        // 0x113d660
    void Calculate(int bufferIndex);                    // 0x113d360
    const ResShadingModel* resource; uint32_t flag; uint32_t *staticKey, *branchKey; ProgramKeyRange range; uint64_t p30, p38;
    void* uniformBlocks; size_t uniformBlockSize; uint8_t bufferingCount; DirtyFlagSet dirtyFlags; uint64_t p78; void* memory;
};
}}

namespace engine {
using nn::util::ResDic;
using nn::g3d::ResShadingModel;
using nn::g3d::ShadingModelObj;
struct ShaderFile {
    const char* mName;                                  // two bytes with the length come first
    void* _8;
    const ResShadingModel* mModels;                     // 0x10
    const ResDic* mModelNames;                          // 0x18
    const ResShadingModel* findModel(const char* name) const {
        int index = -1;
        if (__builtin_expect(mModelNames != nullptr, 1)) index = mModelNames->find(name);
        return index == -1 ? nullptr : &mModels[index];
    }
};
struct OptionValue { const char* mOption; const char* mChoice; };
inline int findOption(const ResDic* names, const char* name) {
    if (__builtin_expect(names != nullptr, 1)) return names->find(name);
    return -1;
}
struct Shading {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void initialize(const ShaderFile* file, const char* name);
    virtual void v5(); virtual void v6(); virtual void v7();
    void setFile(const char* file) noexcept { mFile.assign(file); }
    FixedString<32> mFile;                              // 0x8
    const ResShadingModel* mResource;                   // 0x30
    void* _38;
    ShadingModelObj* mModel;                            // 0x40
    int mBlockSize;                                     // 0x48
    int mMemorySize;                                    // 0x4c
};
struct ShadingWithOptions : Shading {
    void initialize(const ShaderFile* file, const char* name) override;
    virtual const OptionValue* getOptions(int* count) const;        // slot 0x40
    void setOption(const OptionValue& value);
};
inline void* allocateGroup(int group, size_t size, int alignment) {
    Graphics& graphics = Graphics::instance();
    graphics.mHeap->setGroup(group);
    return graphics.mHeap->alloc(size, alignment);
}
// family 0xfde360 _ZN6engine7Shading10initializeEPKNS_10ShaderFileEPKc
__attribute__((used, noinline)) void Shading::initialize(const ShaderFile* file, const char* name) {
    setFile(file->mName + 2);
    mResource = file->findModel(name);
    mModel = new (allocateGroup(0, sizeof(ShadingModelObj), 8)) ShadingModelObj();
    ShadingModelObj::InitializeArgument argument(mResource);
    argument.CalculateMemorySize();
    size_t memorySize = argument.layout.size;
    void* memory = allocateGroup(2, memorySize, 8);
    mModel->Initialize(argument, memory, memorySize);
    mMemorySize = memorySize;
    GraphicsResources* resources = Graphics::instance().mResources;
    void* device = resources->mDevice;
    size_t size = mModel->CalculateBlockBufferSize(device);
    if (size == 0) return;
    size_t alignment = mModel->GetBlockBufferAlignment(device);
    MemoryPool* pool = &resources->mMemory[GraphicsResources::cMemory_ConstantBuffer];
    ptrdiff_t offset = pool->allocate(size, alignment);
    mModel->SetupBlockBuffer(device, pool, offset, size);
    mBlockSize = size;
}
inline void ShadingWithOptions::setOption(const OptionValue& value) {
    ShadingModelObj* model = mModel;
    const ResShadingModel* resource = model->resource;
    int option = findOption(resource->optionDic, value.mOption);
    if (option < 0) return;
    int choice = findOption(resource->options[option].choices, value.mChoice);
    if (choice < 0) return;
    model->WriteStaticKey(option, choice);
}
// OPEN 0x1061dc0 _ZN6engine18ShadingWithOptions10initializeEPKNS_10ShaderFileEPKc: the same code, the cold blocks of the two lookups in another order
__attribute__((used, noinline)) void ShadingWithOptions::initialize(const ShaderFile* file, const char* name) {
    Shading::initialize(file, name);
    int count = 0;
    const OptionValue* values = getOptions(&count);
    const unsigned n = count;
    mModel->ClearStaticKey();
    for (unsigned i = 0; i < n; ++i) setOption(values[i]);
    mModel->resource->FindProgramRange(&mModel->range, mModel->staticKey);
    mModel->Calculate(0);
}
}
