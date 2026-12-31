// nn::gfx: the shader object: from binary code, or compiled at run time by the shader compiler of the driver. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include <algorithm>
#include <string>
#include <stdlib.h>
#include <string.h>
#include "sdk/nvn.h"
#include "sdk/gfx.h"
namespace nn {
namespace os {
struct MutexType { u64 data[4]; }; void InitializeMutex(MutexType* mutex, bool isRecursive, int lockLevel); void LockMutex(MutexType* mutex); void UnlockMutex(MutexType* mutex);
class Mutex { public: explicit Mutex(bool isRecursive) { InitializeMutex(&mutex, isRecursive, 0); } ~Mutex(); void lock() { LockMutex(&mutex); } void unlock() { UnlockMutex(&mutex); } MutexType mutex; };
}
namespace gfx {
// What the shader compiler takes and returns.
struct CompilerVersion { u32 apiMajor, apiMinor, codeMajor, codeMinor, rest[10]; };
struct SectionHeader { u32 size, offset, kind; u32 pc[9]; u32 controlOffset, codeOffset, codeSize, controlSize, scratchSize; u32 p44[19]; };      // 0x90 bytes: 4, 8, 0x30, 0x34, 0x38, 0x3c, 0x40
struct CompilerOutput { u32 p0[17], size, p48; int sectionCount; u32 p50[16]; SectionHeader sections[1]; };       // 0x44, 0x4c, 0x90
struct CompilerStatus { const char* log; u32 logLength; u8 isSuccess, isAllocationError; };        // 0xc, 0xd
struct CompilerResults { const CompilerStatus* status; const CompilerOutput* output; };
struct CompilerFlags { u64 isSeparable : 1, p1 : 1, isBinaryOutput : 1, p3 : 1, isReflectionOutput : 1, language : 4, debugLevel : 3, p12 : 1, isThinOutput : 1, p14 : 3, optimization : 2, p19 : 45; };
struct CompileObject {
    CompilerResults* results; u64 p8[2]; const char* include; CompilerFlags flags; const char* const* includePaths; u32 includePathCount; u64 p38[4]; const char* const* varyings; u32 varyingCount; u64 p68[8]; const char* const* sources; const int* stages; u8 count; u64 pc0[3]; int status; u64 pe0[3];
};       // 0xf8 bytes: 0, 0x18, 0x20, 0x28, 0x30, 0x58, 0x60, 0xa8, 0xb0, 0xb8, 0xd8
struct ShaderCompiler {
    bool IsInitialized() const; bool Initialize();                         // 0x1148710, 0x1148640
    void* functions[2]; u8 (*initialize)(CompileObject* object); void (*finalize)(CompileObject* object); u8 (*compile)(CompileObject* object); CompilerVersion (*getVersion)(); void* rest[2];
};
ShaderCompiler& GetShaderCompiler();                                       // 0x1144980
bool IsOptimizationEnabled();                                              // 0x1148720
struct ControlHeader { u32 p0[5]; int size, p18, p1c, p20; u8 rest[0x7e0]; };
struct ControlParts { const ControlHeader* header; const void* parts[5]; };
struct ShaderCode { u64 address; void* control; u64 p10[2]; const ControlParts* parts; u64 p28, rest; };        // 0, 8, 0x20, 0x30
const ShaderCode* GetShaderCode(const ResShaderProgram* program, u32 stage);       // 0x1144f80
struct ShaderSource { u32 length; const char* text; };
namespace detail {
int GetCompilerStage(int stage);                                           // 0x11440e0
namespace {
enum { StageCount = 6 };
struct ProgramHeader { u8 isSeparable : 1, isExtended : 1, p2 : 6; u8 codeKind; u8 p2_[0x76]; void* interface; };      // 0, 1, 0x78
struct CompiledShader { u64 pool[32]; void* memory; u8* aligned; CompilerOutput* output; NVNshaderData shaders[StageCount]; int count; size_t scratchSize; const SectionHeader* reflection; };       // 0x190 bytes: 0, 0x100, 0x108, 0x110, 0x118, 0x178, 0x180, 0x188
struct ShaderData { u8 state; u8 isSeparable : 1, p1 : 1, isExternal : 1, p3 : 5; int stages; NVNprogram* program; u8 data[0xc0]; void* interface; CompiledShader* compiled; };     // 0, 1, 4, 8, 0x10, 0xd0, 0xd8
template <class T> inline T Align(T value, size_t alignment) { return (value + alignment - 1) & ~(alignment - 1); }
inline const ProgramHeader* Header(const ResShaderProgram* program) { return reinterpret_cast<const ProgramHeader*>(program); }
inline ShaderData* Data(Shader* shader) { return reinterpret_cast<ShaderData*>(shader); }
inline const u8* At(const void* p, ptrdiff_t offset) { return static_cast<const u8*>(p) + offset; }
inline NVNdevice* Driver(Device* device) { return *reinterpret_cast<NVNdevice**>(device); }
inline int CopyOutput(CompiledShader* compiled, Device* device, const CompilerOutput* output) {
    compiled->output = static_cast<CompilerOutput*>(malloc(output->size)); if (!compiled->output) { return 3; }
    memcpy(compiled->output, output, output->size);
    size_t total = 0; compiled->count = 0; size_t sizes[StageCount] = {}; const void* codes[StageCount] = {}; compiled->scratchSize = 0;
    for (int i = 0; i < compiled->output->sectionCount; ++i) {
        const SectionHeader& section = compiled->output->sections[i];
        switch (section.kind) {
        case 0: {
            const size_t size = section.codeSize; const u8* p = At(compiled->output, section.offset); sizes[compiled->count] = size; total = Align(total + size, 0x100);
            codes[compiled->count] = p + section.codeOffset; compiled->shaders[compiled->count].control = p + section.controlOffset; ++compiled->count; compiled->scratchSize = std::max<size_t>(compiled->scratchSize, section.scratchSize);
            break;
        }
        case 3: compiled->reflection = &section; break;
        default: break;
        }
    }
    total = Align(total + 0x400, 0x1000); compiled->memory = malloc(total + 0x1000); if (!compiled->memory) { return 3; }
    compiled->aligned = reinterpret_cast<u8*>(Align(reinterpret_cast<u64>(compiled->memory), 0x1000));
    u8* p = compiled->aligned;
    for (int i = 0; i < compiled->count; ++i) { memcpy(p, codes[i], sizes[i]); p = reinterpret_cast<u8*>(Align(reinterpret_cast<u64>(p + sizes[i]), 0x100)); }
    NVNmemoryPoolBuilder builder; NVNmemoryPool* pool = reinterpret_cast<NVNmemoryPool*>(compiled->pool);
    nvnMemoryPoolBuilderSetDevice(&builder, Driver(device)); nvnMemoryPoolBuilderSetDefaults(&builder); nvnMemoryPoolBuilderSetFlags(&builder, 0x61); nvnMemoryPoolBuilderSetStorage(&builder, compiled->aligned, total); nvnMemoryPoolInitialize(pool, &builder);
    const u64 address = nvnMemoryPoolGetBufferAddress(pool); size_t offset = 0;
    for (int i = 0; i < compiled->count; ++i) { compiled->shaders[i].data = address + offset; offset = Align(offset + sizes[i], 0x100); }
    return 0;
}
inline int KeepResults(ShaderData* shader, Device* device, const CompilerResults* results) {
    if (!results->status->isSuccess) { return 3; }
    CompiledShader* compiled = static_cast<CompiledShader*>(malloc(sizeof(CompiledShader))); shader->compiled = compiled; compiled->aligned = nullptr; compiled->output = nullptr;
    return CopyOutput(compiled, device, results->output);
}
inline int Compile(ShaderData* shader, Device* device, const ResShaderProgram* program) {
    CompileObject object; if (!GetShaderCompiler().initialize(&object) || object.status != 1) { return 3; }
    int result = 3;
    {
        object.flags.isSeparable = Header(program)->isSeparable; object.flags.p1 = 0; object.flags.isBinaryOutput = 1; object.flags.p3 = 0; object.flags.isReflectionOutput = 1; object.flags.language = 0; object.flags.debugLevel = 1; object.flags.p12 = 0; object.flags.isThinOutput = 1; object.flags.p14 = 0; object.flags.optimization = IsOptimizationEnabled();
        object.includePathCount = 0; object.includePaths = nullptr; object.varyingCount = 0; object.varyings = nullptr; object.include = nullptr; object.count = 0;
        std::string texts[StageCount]; const char* sources[StageCount]; int stages[StageCount]; object.sources = sources; object.stages = stages;
        for (int i = 0; i < StageCount; ++i) {
            if (const ShaderSource* source = reinterpret_cast<const ShaderSource*>(GetShaderCode(program, i))) {
                texts[object.count].assign(source->text, source->length); sources[object.count] = &texts[object.count][0]; stages[object.count] = GetCompilerStage(i); ++object.count;
            }
        }
        if (GetShaderCompiler().compile(&object)) { const CompilerResults* results = object.results; if (!results->status->isAllocationError) { result = KeepResults(shader, device, results); } }
    }
    GetShaderCompiler().finalize(&object); if (result != 0) { return result; }
    return nvnProgramSetShaders(shader->program, shader->compiled->count, shader->compiled->shaders) == 1 ? 0 : 3;
}
inline int InitializeSource(ShaderData* shader, Device* device, const ResShaderProgram* program) {
    if (!GetShaderCompiler().IsInitialized()) { GetShaderCompiler().Initialize(); }
    const CompilerVersion version = GetShaderCompiler().getVersion(); int minMajor, maxMajor, minMinor, maxMinor;
    GetInteger(Driver(device), 0x2f, &minMajor); GetInteger(Driver(device), 0x2e, &maxMajor); GetInteger(Driver(device), 0x31, &minMinor); GetInteger(Driver(device), 0x30, &maxMinor);
    if (static_cast<int>(version.codeMajor) < minMajor || static_cast<int>(version.codeMajor) > maxMajor) { return 3; } if (static_cast<int>(version.codeMinor) < minMinor || static_cast<int>(version.codeMinor) > maxMinor) { return 3; }
    return Compile(shader, device, program);
}
inline int InitializeSourceLocked(ShaderData* shader, Device* device, const ResShaderProgram* program) {
    static nn::os::Mutex s_Mutex(false); s_Mutex.lock(); const int result = InitializeSource(shader, device, program); s_Mutex.unlock(); return result;
}
inline void CopyPart(void* control, int offset, const void* part, int size) { if (part) { memcpy(static_cast<u8*>(control) + offset, part, size); } }
inline const int& Number(const ControlHeader* header, int offset) { return *reinterpret_cast<const int*>(reinterpret_cast<const u8*>(header) + offset); }
inline int InitializeBinary(ShaderData* shader, const ResShaderProgram* program) {
    if (!Header(program)->isExtended) {
        NVNshaderData shaders[StageCount]; int count = 0;
        for (int i = 0; i < StageCount; ++i) { if (const ShaderCode* code = GetShaderCode(program, i)) { shaders[count++] = *reinterpret_cast<const NVNshaderData*>(code); } }
        return nvnProgramSetShaders(shader->program, count, shaders) ? 0 : 3;
    }
    NVNshaderDataExt shaders[StageCount]; int count = 0;
    for (int i = 0; i < StageCount; ++i) {
        if (const ShaderCode* code = GetShaderCode(program, i)) {
            NVNshaderDataExt& data = shaders[count++]; data.data = code->address; data.control = code->control; data.rest = code->rest;
            if (const ControlParts* parts = code->parts) {
                const ControlHeader* header = parts->header; void* control = code->control; memcpy(control, header, Number(header, 0x14));
                CopyPart(control, Number(header, 0x14), parts->parts[0], Number(header, 0x18)); CopyPart(control, Number(header, 0x20), parts->parts[3], Number(header, 0x1c));
                CopyPart(control, Number(header, 0x6f0), parts->parts[1], Number(header, 0x6f4)); CopyPart(control, Number(header, 0x7c8), parts->parts[2], Number(header, 0x7cc)); CopyPart(control, Number(header, 0x7e8), parts->parts[4], Number(header, 0x7ec));
            }
        }
    }
    return nvnProgramSetShadersExt(shader->program, count, shaders) ? 0 : 3;
}
}
// OPEN 0x11450d0 _ZN2nn3gfx6detail6Shader10InitializeEPNS1_6DeviceEPKNS0_16ResShaderProgramE: every instruction is there; the failed compile and the failed allocation leave through one block here and through two in the original
int Shader::Initialize(Device* device, const ResShaderProgram* program) {
    ShaderData* self = Data(this); 
    self->program = reinterpret_cast<NVNprogram*>(self->data); reinterpret_cast<u8*>(self)[1] = reinterpret_cast<const u8*>(program)[0]; nvnProgramInitialize(self->program, Driver(device));
    int result;
    switch (Header(program)->codeKind) {
    case 2: result = InitializeSourceLocked(self, device, program); if (result != 0) { return result; } break;
    case 0: result = InitializeBinary(self, program); if (result != 0) { return result; } if (Header(program)->isExtended) { self->interface = Header(program)->interface; } break;
    default: return 1;
    }
    if (!Header(program)->isSeparable) { self->stages = GetShaderCode(program, 5) ? 0x20 : 0x1f; }
    self->isExternal = false; self->state = 1; return 0;
}
// 0x1145c20 _ZN2nn3gfx6detail6Shader8FinalizeEPNS1_6DeviceE
void Shader::Finalize(Device* device) {
    ShaderData* self = Data(this); nvnProgramFinalize(self->program); self->program = nullptr;
    if (CompiledShader* compiled = self->compiled) {
        if (compiled->memory) { nvnMemoryPoolFinalize(reinterpret_cast<NVNmemoryPool*>(compiled->pool)); free(compiled->memory); compiled->memory = nullptr; compiled->aligned = nullptr; }
        if (compiled->output) { free(compiled->output); compiled->output = nullptr; }
        compiled->reflection = nullptr; free(self->compiled); self->compiled = nullptr;
    }
    self->state = 0;
}
} } }
