// build: lto ../../engine/ResDic.cpp
// flags: -g
// The options of a shader that a class of the engine chooses by number. Names are guesses.
#include "engine/ResDic.h"
#include "engine/Heap.h"
#include "engine/GraphicsResources.h"

namespace nn { namespace g3d {                          // as in sdk/g3d_Shader.h, which has its own dictionary class
class ShadingModelObj;
struct MemoryBlock { MemoryBlock() { Initialize(); } void Initialize() { size = 0; alignment = 8; bias = 0; offset = -1; } size_t size, alignment, bias; ptrdiff_t offset; };
struct MemoryLayout { void Clear() { size = 0; alignment = 0; } size_t size, alignment; };
class ShaderSelector {
public:
    struct InitializeArgument {
        explicit InitializeArgument(const ShadingModelObj* model) : shadingModel(model) { layout.Clear(); }
        void CalculateMemorySize();                     // 0x113d700
        const ShadingModelObj* shadingModel; MemoryLayout layout; MemoryBlock keyBlock, lastKeyBlock, programKeyBlock;
    };
    bool Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize);                // 0x113d7b0
    bool UpdateProgram(void* device);                   // 0x113d8e0
    void WriteDynamicKey(int option, int choice);       // 0x113d9c0
    char _0[0x30];
};
}}
namespace engine {
using nn::util::ResDic;
struct ShaderOption { char _0[8]; const ResDic* mChoices; char _10[10]; uint16_t mBranch; char _1c[12]; };       // 0x28 bytes
struct OptionShading { char _0[0x18]; const ShaderOption* mOptions; const ResDic* mNames; };          // 0x18, 0x20
}
namespace nn { namespace g3d { class ShadingModelObj { public: const engine::OptionShading* resource; }; }}
namespace engine {
struct OptionModel { char _0[0x40]; const nn::g3d::ShadingModelObj* mShading; };       // 0x40
inline void writeNumber(char* text, int number) {
    if (number < 0) { *text++ = '-'; number = -number; }
    size_t last = 0;
    for (int n = number; n >= 10; n /= 10) ++last;
    const size_t digits = last + 1;
    for (char* p = text + last; p >= text; --p, number /= 10) *p = char('0' + number % 10);
    text[digits] = '\0';
}
struct OptionSet {
    virtual ~OptionSet();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void onReady();                             // slot 0x38
    void initialize(const OptionModel* model);
    void set(int index, int value);
    const ShaderOption* getOption(int option) const { return &mModel->mShading->resource->mOptions[option]; }
    nn::g3d::ShaderSelector mSelector;                  // 0x8
    const OptionModel* mModel;                          // 0x38
    int* mOptions;                                      // 0x40
    size_t mOptionSize;
    int* mValues;                                       // 0x50
    size_t mValueSize;
    const char* const* mNames;                          // 0x60
    int mCount;                                         // 0x68
    bool mReady;                                        // 0x6c
};
inline int findOption(const ResDic* names, const char* name) {
    if (__builtin_expect(names != nullptr, 1)) return names->find(name);
    return -1;
}
// OPEN 0xff3880 _ZN6engine9OptionSet10initializeEPKNS_11OptionModelE: two instructions: the block for an empty name stands behind the return in the original
__attribute__((used, noinline)) void OptionSet::initialize(const OptionModel* model) {
    if (mReady) return;
    mModel = model;
    nn::g3d::ShaderSelector::InitializeArgument argument(model->mShading);
    argument.CalculateMemorySize();
    size_t size = argument.layout.size;
    Graphics& graphics = Graphics::instance();
    graphics.mHeap->setGroup(2);
    void* memory = graphics.mHeap->alloc(size, 8);
    mSelector.Initialize(argument, memory, size);
    const OptionShading* shading = model->mShading->resource;
    int* options = mOptions;
    for (int i = 0; i < mCount; ++i) options[i] = findOption(shading->mNames, mNames[i]);
    int* values = mValues;
    for (int i = 0; i < mCount; ++i) values[i] = -1;
    mReady = true;
    onReady();
    mSelector.UpdateProgram(*reinterpret_cast<void* const*>(Graphics::instance().mResources));
}
// family 0xff3ea0 _ZN6engine9OptionSet3setEii
__attribute__((used, noinline)) void OptionSet::set(int index, int value) {
    int option = mOptions[index];
    if (option < 0) return;
    int& current = mValues[index];
    if (current == value) return;
    const ShaderOption* data = getOption(option);
    if (!data || data->mBranch != 0) return;
    char text[16];
    writeNumber(text, value);
    const ResDic* names = data->mChoices;
    if (!names) return;
    int choice = names->find(text);
    if (choice < 0) return;
    mSelector.WriteDynamicKey(option, choice);
    current = value;
}
}
