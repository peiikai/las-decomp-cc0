// nn::g3d: shading models and their programs. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include <algorithm>
#include <iterator>
#include "sdk/g3d_Shader.h"
namespace nn { namespace g3d {
inline void ResShaderProgram::Cleanup(gfx::detail::Device* device) {
    if (flag & Flag_Setup) {
    gfx::ResShaderVariation* v = variation;
    if (flag & Flag_Specialized) { v->GetResShaderProgram(0)->GetShader()->Finalize(device); }
    if (flag & Flag_Binary) { v->GetResShaderProgram(1)->GetShader()->Finalize(device); }
    if (flag & Flag_Source) { v->GetResShaderProgram(2)->GetShader()->Finalize(device); }
    }
    flag = 0;
}
// 0x113b7d0 _ZN2nn3g3d16ResShaderProgram21InitializeSpecializedEPNS_3gfx6detail6DeviceE
bool ResShaderProgram::InitializeSpecialized(gfx::detail::Device* device) {        // tries the code for this device only
    bool isSupported = false; if (gfx::ResShaderProgram* program = variation->GetResShaderProgram(0)) { if (program->Initialize(device) == 0) { flag |= Flag_Setup | Flag_Specialized; isSupported = true; } }
    Cleanup(device); return isSupported;
}
// 0x113b8c0 _ZN2nn3g3d16ResShaderProgram10InitializeEPNS_3gfx6detail6DeviceEb
void ResShaderProgram::Initialize(gfx::detail::Device* device, bool skipsSpecialized) {
    if (!skipsSpecialized) { if (gfx::ResShaderProgram* program = variation->GetResShaderProgram(0)) { if (program->Initialize(device) == 0) { flag |= Flag_Setup | Flag_Specialized; return; } } }
    if (gfx::ResShaderProgram* program = variation->GetResShaderProgram(1)) { if (program->Initialize(device) == 0) { flag |= Flag_Setup | Flag_Binary; return; } }
    if (gfx::ResShaderProgram* program = variation->GetResShaderProgram(2)) { if (program->Initialize(device) == 0) { flag |= Flag_Setup | Flag_Source; return; } }
}
namespace {
enum { StageCount = 6 }; const int s_Stages[StageCount] = { 0, 3, 4, 5, 1, 2 };
template <int Kind> void SetupSlots(int* locations, const BinString* const* names, int count, const gfx::detail::Shader* shader) {
    for (int i = 0; i < count; ++i, names += StageCount) { for (int stage = 0; stage < StageCount; ++stage) { const BinString* name = names[stage]; locations[i * StageCount + stage] = name != nullptr ? shader->GetInterfaceSlot(s_Stages[stage], Kind, name->GetData()) : -1; } }
}
}
// 0x113b9a0 _ZN2nn3g3d16ResShaderProgram14SetupLocationsEv
void ResShaderProgram::SetupLocations() {
    const ResShadingModel* m = model; const u32 type = flag & Flag_Specialized ? 0 : flag & Flag_Binary ? 1 : flag & Flag_Source ? 2 : 4; const BinString* const* const* names = m->slotNames; const gfx::detail::Shader* shader = variation->GetResShaderProgram(type)->GetShader();
    SetupSlots<2>(locations[0], names[0], m->samplerCount, shader); SetupSlots<5>(locations[1], names[1], m->imageCount, shader); SetupSlots<3>(locations[2], names[2], m->uniformBlockCount, shader); SetupSlots<4>(locations[3], names[3], m->storageBlockCount, shader);
}
// 0x113bf40 _ZN2nn3g3d16ResShaderProgram6UpdateEPNS_3gfx6detail6DeviceE
void ResShaderProgram::Update(gfx::detail::Device* device) {
    if (!(flag & Flag_UpdateRequired)) { return; }
    ResShadingModel* m = model;
    if (os::MutexType* mutex = m->mutex) {
        os::LockMutex(mutex); if (flag & Flag_UpdateRequired) { if (ResShaderArchive::UpdateProgramCallback callback = m->archive->updateProgramCallback) { callback(device, m, static_cast<int>(this - m->programs)); } } os::UnlockMutex(mutex);
    } else { if (ResShaderArchive::UpdateProgramCallback callback = m->archive->updateProgramCallback) { callback(device, m, static_cast<int>(this - m->programs)); } }
}
// 0x113c000 _ZNK2nn3g3d16ResShaderProgram4LoadEPNS_3gfx6detail13CommandBufferE
void ResShaderProgram::Load(gfx::detail::CommandBuffer* commandBuffer) const {
    int type; if (flag & Flag_Specialized) { type = 0; } else if (flag & Flag_Binary) { type = 1; } else if (flag & Flag_Source) { type = 2; } else { return; }
    commandBuffer->SetShader(variation->GetResShaderProgram(type)->GetShader(), 0x3f);
}
// 0x113c050 _ZNK2nn3g3d16ResShaderProgram9GetShaderEv
const gfx::detail::Shader* ResShaderProgram::GetShader() const {
    int type; if (flag & Flag_Specialized) { type = 0; } else if (flag & Flag_Binary) { type = 1; } else if (flag & Flag_Source) { type = 2; } else { return nullptr; }
    return variation->GetResShaderProgram(type)->GetShader();
}
// 0x113c0a0 _ZNK2nn3g3d15ResShaderOption14WriteStaticKeyEPji
void ResShaderOption::WriteStaticKey(u32* key, int choice) const { u32* word = &key[bit32Index]; *word = (*word & ~mask) | choice << shift; }
// 0x113c120 _ZN2nn3g3d15ResShadingModel7CleanupEPNS_3gfx6detail6DeviceE
void ResShadingModel::Cleanup(gfx::detail::Device* device) {
    for (int i = 0, count = GetProgramCount(); i < count; ++i) { GetProgram(i)->Cleanup(device); }
    shaderFile->GetResShaderContainer()->Finalize(device); mutex = nullptr;
}
// 0x113c210 _ZNK2nn3g3d15ResShadingModel21WriteDefaultStaticKeyEPj
void ResShadingModel::WriteDefaultStaticKey(u32* key) const {
    if (defaultProgramIndex == -1) {
        FillKey(key, 0, GetStaticKeyLength());
        for (int i = 0, count = GetStaticOptionCount(); i < count; ++i) { const ResShaderOption* option = GetStaticOption(i); option->WriteStaticKey(key, option->GetDefaultChoice()); }
    } else { const u32* source = reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(keyTable) + static_cast<int>(sizeof(u32)) * (GetKeyLength() * defaultProgramIndex)); CopyKey(source, source + GetStaticKeyLength(), key); }
}
// 0x113c2e0 _ZNK2nn3g3d15ResShadingModel22WriteDefaultDynamicKeyEPj
void ResShadingModel::WriteDefaultDynamicKey(u32* key) const {
    if (defaultProgramIndex == -1) {
        FillKey(key, 0, GetDynamicKeyLength());
        for (int i = 0, count = GetDynamicOptionCount(); i < count; ++i) { const ResShaderOption* option = GetDynamicOption(i); option->WriteDynamicKey(key, option->GetDefaultChoice()); }
    } else { const u32* source = keyTable + GetStaticKeyLength() + GetKeyLength() * defaultProgramIndex; CopyKey(source, source + GetDynamicKeyLength(), key); }
}
// 0x113c3b0 _ZNK2nn3g3d15ResShadingModel22WriteInvalidDynamicKeyEPj
void ResShadingModel::WriteInvalidDynamicKey(u32* key) const { FillKey(key, ~0u, GetDynamicKeyLength()); }
namespace {
class KeyIterator : public std::iterator<std::random_access_iterator_tag, const u32*, ptrdiff_t, const u32* const*, const u32*> {        // walks over the keys in the table of a shading model
public:
    KeyIterator(const u32* key, size_t stride) : key(key), stride(stride) {}
    KeyIterator(const KeyIterator& o) : key(o.key), stride(o.stride) {} KeyIterator& operator=(const KeyIterator& o) { key = o.key; stride = o.stride; return *this; }
    const u32* operator*() const { return key; }
    KeyIterator& operator++() { key += stride; return *this; } KeyIterator& operator--() { key -= stride; return *this; } KeyIterator& operator+=(ptrdiff_t n) { key += n * stride; return *this; }
    KeyIterator operator+(ptrdiff_t n) const { return KeyIterator(key + n * stride, stride); }
    ptrdiff_t operator-(const KeyIterator& other) const { return (key - other.key) / stride; }
    bool operator==(const KeyIterator& other) const { return key == other.key; } bool operator!=(const KeyIterator& other) const { return key != other.key; }
    const u32* key; size_t stride;
};
struct KeyLess {
    explicit KeyLess(size_t length) : length(length) {}
    bool operator()(const u32* a, const u32* b) const { size_t i = 0; while (i < length && a[i] == b[i]) { ++i; } return i < length && a[i] < b[i]; }
    size_t length;
};
}
// 0x113c3e0 _ZNK2nn3g3d15ResShadingModel16FindProgramIndexERKNS0_15ProgramKeyRangeEPKj
int ResShadingModel::FindProgramIndex(const ProgramKeyRange& range, const u32* dynamicKey) const {
    const size_t stride = GetKeyLength(); const KeyLess less(GetDynamicKeyLength()); const KeyIterator end(range.end, stride), it = std::lower_bound(KeyIterator(range.begin, stride), end, dynamicKey, less);
    if (it == end || less(dynamicKey, *it)) { return -1; }
    return static_cast<int>(it - KeyIterator(keyTable + GetStaticKeyLength(), stride));
}
// 0x113c500 _ZNK2nn3g3d15ResShadingModel16FindProgramRangeEPNS0_15ProgramKeyRangeEPKj
bool ResShadingModel::FindProgramRange(ProgramKeyRange* range, const u32* staticKey) const {
    const size_t stride = static_cast<size_t>(GetStaticKeyLength()) + GetDynamicKeyLength(); const KeyIterator begin(keyTable, stride); const std::pair<KeyIterator, KeyIterator> found = std::equal_range(begin, begin + GetProgramCount(), staticKey, KeyLess(GetStaticKeyLength()));
    const size_t offset = GetStaticKeyLength(); const u32* first = *found.first + offset; const u32* last = *found.second + offset; range->begin = first; range->end = last; return found.first != found.second;
}
inline void ResShadingModel::Setup(gfx::detail::Device* device, os::MutexType* mutex) {
    shaderFile->GetResShaderContainer()->Initialize(device, nullptr, nullptr, nullptr); for (int i = 0, count = GetProgramCount(); i < count; ++i) { programs[i].flag |= ResShaderProgram::Flag_UpdateRequired; }
    this->mutex = mutex;
}
namespace { void UpdateProgram(gfx::detail::Device* device, ResShadingModel* model, int index); }
inline void ResShaderArchive::CheckSpecialized(gfx::detail::Device* device) { if (!(flag & Flag_Specialized)) { return; } if (modelCount == 0) { return; } if (flag & Flag_SpecializedSupported) { return; } ResShadingModel* model = &models[0]; if (model->GetProgramCount() == 0) { return; } gfx::ResShaderContainer* container = model->shaderFile->GetResShaderContainer(); container->Initialize(device, nullptr, nullptr, nullptr); const bool isSupported = model->GetProgram(0)->InitializeSpecialized(device); container->Finalize(device); if (isSupported) { flag |= Flag_SpecializedSupported; } }
// 0x113c750 _ZN2nn3g3d16ResShaderArchive5SetupEPNS_3gfx6detail6DeviceEPNS_2os9MutexTypeE
void ResShaderArchive::Setup(gfx::detail::Device* device, os::MutexType* mutexes) {
    updateProgramCallback = UpdateProgram; const int count = modelCount;
    CheckSpecialized(device);
    os::MutexType* mutex = mutexes;
    for (int i = 0; i < count; ++i) { ResShadingModel* model = &models[i]; if (mutexes != nullptr) { os::InitializeMutex(mutex, false, 0); model->Setup(device, mutex++); } else { model->Setup(device, nullptr); } }
    this->mutexes = mutexes; flag |= Flag_Setup;
}
namespace {
// 0x113ca40 _ZN2nn3g3d12_GLOBAL__N_113UpdateProgramEPNS_3gfx6detail6DeviceEPNS0_15ResShadingModelEi
void UpdateProgram(gfx::detail::Device* device, ResShadingModel* model, int index) {
    ResShaderProgram* program = model->GetProgram(index); program->Initialize(device, (model->archive->flag & ResShaderArchive::Flag_SpecializedSupported) == 0);
    const gfx::ResShaderFile* file = model->shaderFile; if (file->GetResShaderContainer()->codeKind == 1) { program->SetupLocations(); }
    __builtin_arm_dmb(10); program->flag &= ~ResShaderProgram::Flag_UpdateRequired;
}
}
} }  // namespace nn::g3d
