// nn::gfx: where a shader expects a buffer, a texture or an attribute, found by its name, either in the reflection of the shader compiler or in the resource. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
extern "C" int strncmp(const char* a, const char* b, size_t n);
namespace nn { namespace gfx { namespace detail {
int GetCompilerStage(int stage);       // 0x11440e0
namespace {
struct NameRef { u32 offset, length; };
struct ProgramInput { NameRef name; u32 p8[10]; int location, stages; u32 p38[9]; bool IsHidden() const { return false; } int GetBinding(int) const { return location; } };       // 0x5c bytes: 0x30, 0x34
struct ProgramOutput { NameRef name; u32 p8[10]; int location, p34, stages; u32 p3c[8]; bool IsHidden() const { return false; } int GetBinding(int) const { return location; } };       // 0x5c bytes: 0x30, 0x38
struct Uniform { NameRef name; u32 p8[15]; int stages, bindings[6]; u32 p60; bool isInBlock; u32 p68[15]; bool IsHidden() const { return isInBlock; } int GetBinding(int stage) const { return bindings[static_cast<u32>(stage)]; } };       // 0xa4 bytes: 0x44, 0x48, 0x64
struct UniformBlock { NameRef name; u32 p8[10]; int stages, bindings[6]; u32 p4c[8]; bool IsHidden() const { return false; } int GetBinding(int stage) const { return bindings[static_cast<u32>(stage)]; } };       // 0x6c bytes: 0x30, 0x34
struct StorageBlock { NameRef name; u32 p8[10]; int bindings[6], stages; u32 p4c[8]; bool IsHidden() const { return false; } int GetBinding(int stage) const { return bindings[static_cast<u32>(stage)]; } };       // 0x6c bytes: 0x30, 0x48
struct Section { int count; u32 offset; };
struct ReflectionHeader { u32 p0, offset, p8[9]; Section uniformBlocks, uniforms, inputs, outputs, storageBlocks; u32 p54[5]; u32 names; };       // 4, 0x2c, 0x34, 0x3c, 0x44, 0x4c, 0x68
struct CompiledShader { u8 data[0x110]; const u8* reflection; u8 rest[0x70]; const ReflectionHeader* header; };       // 0x110, 0x188
struct SlotDictionary { const nn::util::ResDic* dictionaries[2]; u32 first[2]; };
struct StageInterface { u64 data[7]; const int* slots; u64 p40[3]; const u8* extra; };       // 0x38, 0x58
struct InterfaceTable { u8 data[0x30]; };
extern const ptrdiff_t g_StageOffsets[6]; extern const ptrdiff_t g_DictionaryOffsets[6]; extern const ptrdiff_t g_FirstOffsets[6]; extern const ptrdiff_t g_ExtraDictionaryOffsets[2]; extern const ptrdiff_t g_ExtraFirstOffsets[2];
const ptrdiff_t g_StageOffsets[6] = { 0, 8, 0x10, 0x18, 0x20, 0x28 }; const ptrdiff_t g_DictionaryOffsets[6] = { 0, 8, 0x10, 0x18, 0x20, 0x50 }; const ptrdiff_t g_FirstOffsets[6] = { -1, 0x28, 0x2c, 0x30, 0x34, 0x4c };
const ptrdiff_t g_ExtraDictionaryOffsets[2] = { 0, 8 }; const ptrdiff_t g_ExtraFirstOffsets[2] = { 0x10, 0x14 };
template <class T> const T& At(const void* p, ptrdiff_t offset) { return *reinterpret_cast<const T*>(static_cast<const u8*>(p) + offset); }
template <class T> inline int Find(const u8* reflection, const Section& section, const char* names, int stage, const char* name) {
    const int count = section.count; const T* entries = reinterpret_cast<const T*>(reflection + section.offset);
    const int mask = 1 << stage;
    for (int i = 0; i < count; ++i) { const T& entry = entries[i]; if (!entry.IsHidden() && (entry.stages & mask) && strncmp(name, names + entry.name.offset, entry.name.length) == 0) { const int binding = entry.GetBinding(stage); if (binding >= 0) { return binding; } } }
    return -1;
}
inline int FindInReflection(const CompiledShader* shader, int stage, int kind, const char* name) {
    const ReflectionHeader* header = shader->header; const u8* reflection = shader->reflection + header->offset; const char* names = reinterpret_cast<const char*>(reflection + header->names); const int s = GetCompilerStage(stage);
    switch (kind) {
    case 0: return Find<ProgramInput>(reflection, shader->header->inputs, names, s, name);
    case 1: return Find<ProgramOutput>(reflection, shader->header->outputs, names, s, name);
    case 2: return Find<Uniform>(reflection, shader->header->uniforms, names, s, name);
    case 3: return Find<UniformBlock>(reflection, shader->header->uniformBlocks, names, s, name);
    case 4: return Find<StorageBlock>(reflection, shader->header->storageBlocks, names, s, name);
    case 5: return Find<Uniform>(reflection, shader->header->uniforms, names, s, name);
    default: return -1;
    }
}
inline int FindInResource(const void* table, int stage, int kind, const char* name) {
    const StageInterface* interface = At<const StageInterface*>(table, g_StageOffsets[static_cast<u32>(stage)]); if (!interface) { return -1; }
    const nn::util::ResDic* dictionary; int first;
    if (kind < 6) { dictionary = At<const nn::util::ResDic*>(interface, g_DictionaryOffsets[static_cast<u32>(kind)]); first = kind == 0 ? 0 : At<int>(interface, g_FirstOffsets[static_cast<u32>(kind)]); }
    else { if (!interface->extra) { return -1; } dictionary = At<const nn::util::ResDic*>(interface->extra, g_ExtraDictionaryOffsets[kind - 6]); first = At<int>(interface->extra, g_ExtraFirstOffsets[kind - 6]); }
    if (!dictionary) { return -1; }
    const int index = dictionary->IndexOf(name); return index >= 0 ? interface->slots[first + index] : -1;
}
}
// 0x1145cc0 _ZNK2nn3gfx6detail6Shader16GetInterfaceSlotEiiPKc
int Shader::GetInterfaceSlot(int stage, int kind, const char* name) const {
    const CompiledShader* compiled = At<const CompiledShader*>(this, 0xd8); if (compiled) { return FindInReflection(compiled, stage, kind, name); } return FindInResource(At<const void*>(this, 0xd0), stage, kind, name);
}
// 0x11461c0 _ZN2nn3gfx6detail16GetWorkGroupSizeEPKNS1_6ShaderEPiS5_S5_
void GetWorkGroupSize(const Shader* shader, int* x, int* y, int* z) {
    const CompiledShader* compiled = At<const CompiledShader*>(shader, 0xd8);
    if (compiled) { const u8* program = compiled->reflection; const ReflectionHeader* header = compiled->header; program += header->offset; program += At<u32>(header, 0x6c); *x = At<int>(program, 0xdc); *y = At<int>(program, 0xe0); *z = At<int>(program, 0xe4); }
    else { const StageInterface* program = At<const StageInterface*>(At<const void*>(shader, 0xd0), 0x28); *x = At<int>(program, 0x40); *y = At<int>(program, 0x44); *z = At<int>(program, 0x48); }
}
} } }
