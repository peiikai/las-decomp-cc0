// nn::vfx: a loaded file with emitter sets, its textures and models. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include <string.h>
#include "sdk/gfx.h"
#include "sdk/vfx.h"
inline void* operator new[](size_t, void* p) noexcept { return p; }
namespace nn { namespace vfx { namespace detail {
enum { Tag_EmitterSet = 'E' | 'S' << 8 | 'E' << 16 | 'T' << 24, Tag_Emitter = 'E' | 'M' << 8 | 'T' << 16 | 'R' << 24 };
inline ResBlock* GetNext(ResBlock* b) { return b->next == 0xffffffff ? nullptr : reinterpret_cast<ResBlock*>(reinterpret_cast<u8*>(b) + b->next); }
inline ResBlock* GetChild(ResBlock* b) { return b->child == 0xffffffff ? nullptr : reinterpret_cast<ResBlock*>(reinterpret_cast<u8*>(b) + b->child); }
inline ResBlock* Find(ResBlock* b, u32 tag) { while (b != nullptr) { if (b->tag == tag) { return b; } b = GetNext(b); } return nullptr; }
inline int Count(ResBlock* b, u32 tag) { int count = 0; while (b != nullptr) { if (b->tag == tag) { ++count; } b = GetNext(b); } return count; }
inline void SetPool(gfx::ResTextureFile* f, gfx::detail::MemoryPool* pool, u32 offset) { f->container.pool = pool; f->container.poolOffset = offset + static_cast<u32>(reinterpret_cast<uintptr_t>(f->container.data)) + 0x10; }
inline u32 InitializeVariation(gfx::detail::Device* device, gfx::ResShaderVariation* v) {
    gfx::ResShaderProgram* p0 = v->GetResShaderProgram(0); gfx::ResShaderProgram* p1 = v->GetResShaderProgram(1); gfx::ResShaderProgram* p2 = v->GetResShaderProgram(2);
    int result = 3; u32 type = 0; if (p0 != nullptr) { result = p0->Initialize(device); } if (p1 != nullptr && result != 0) { result = p1->Initialize(device); type = 1; } if (p2 != nullptr && result != 0) { result = p2->Initialize(device); type = 2; }
    return type;
}
// 0x119a4f0 _ZN2nn3vfx6detail12ResourceDataD1Ev
// 0x119a840 _ZN2nn3vfx6detail12ResourceDataD0Ev
ResourceData::~ResourceData() { Finalize(nullptr); }
// OPEN 0x119a8b0 _ZN2nn3vfx6detail12ResourceData18InitializeTexturesEPNS1_8ResBlockE: 3 words: the place of one address calculation
void ResourceData::InitializeTextures(ResBlock* block) {
    if (block->size < 0x21) { return; }
    u8* start = file; u8* p = reinterpret_cast<u8*>(block) + block->data; textureDataSize = block->size; textureFile = gfx::ResTextureFile::ResCast(p);
    if (pool != nullptr) { SetPool(textureFile, pool, static_cast<u32>(p - start - reinterpret_cast<intptr_t>(textureFile) + poolOffset)); }
    else {
        gfx::detail::Device* device = static_cast<gfx::detail::Device*>(heap); gfx::ResTextureFile* f = textureFile; gfx::detail::MemoryPoolInfo info; info.flags = 0x21;
        info.SetMemory(f->GetTextureData(), reinterpret_cast<util::BinaryBlockHeader*>(f->container.data)->GetBlockSize() - 0x10); f->container.ownPool->Initialize(device, info); f->SetMemoryPool(f->container.ownPool, 0);
    }
    textureCount = textureFile->container.dictionary->count; for (int i = 0; i < textureCount; ++i) { gfx::ResTexture* t = textureFile->GetResTexture(i); gfx::detail::Device* d = static_cast<gfx::detail::Device*>(heap); const ptrdiff_t offset = t->container->poolOffset - reinterpret_cast<intptr_t>(t->container->data + 0x10) + t->mipOffsets[0]; t->texture->Initialize(d, t->info, t->container->pool, offset, t->size); gfx::detail::TextureViewInfo viewInfo; viewInfo.dimension = t->dimension; viewInfo.channels = t->channels; viewInfo.format = t->info.format; viewInfo.texture = t->texture; viewInfo.arrayLength = t->info.arrayLength; viewInfo.mipCount = t->info.mipCount; t->view->Initialize(d, viewInfo); }
}
// 0x119aff0 _ZN2nn3vfx6detail12ResourceData15ReadEmitterSetsEPNS1_8ResBlockEPNS1_11SizeCounterE
void ResourceData::ReadEmitterSets(ResBlock* block, SizeCounter* sizes) {
    setCount = Count(GetChild(block), Tag_EmitterSet);
    sets = static_cast<EmitterSetData*>(trackedHeap.Allocate(setCount * sizeof(EmitterSetData), 128)); memset(sets, 0, setCount * sizeof(EmitterSetData));
    replacedSets = static_cast<EmitterSetData**>(trackedHeap.Allocate(setCount * sizeof(EmitterSetData*), 128)); memset(replacedSets, 0, setCount * sizeof(EmitterSetData*));
    u32 i = 0; for (ResBlock* b = Find(GetChild(block), Tag_EmitterSet); b != nullptr; b = GetNext(b)) { sets[i].block = b; ReadEmitterSet(&sets[i], sizes); ++i; }
}
// 0x119b1d0 _ZN2nn3vfx6detail12ResourceData11BindEmitterEPNS1_15EmitterResourceE
void ResourceData::BindEmitter(EmitterResource* e) {
    e->InitializeStates(heap); for (int i = 0; i < 3; ++i) { e->textures[i].value = -1; }
    FindTexture(&e->textures[0], e->emitter->texture[0].id); FindTexture(&e->textures[1], e->emitter->texture[1].id); FindTexture(&e->textures[2], e->emitter->texture[2].id);
    if (e->emitter->volume.primitiveId != -1) { e->primitive = FindPrimitive(e->emitter->volume.primitiveId); } else { e->primitive = nullptr; }
    if (e->emitter->p8a9[0] && e->emitter->trimmingId != -1) { e->trimming = FindPrimitive(e->emitter->trimmingId); }
    e->ReserveConstants(&constantMemory); e->InitializeUniforms(this); if (!isBindDelayed) { e->BindShaders(this); }
}
// 0x119b320 _ZN2nn3vfx6detail12ResourceData12BindTexturesEPFbPNS_3gfx6detail14DescriptorSlotEPKcPvES9_
void ResourceData::BindTextures(TextureCallback callback, void* user) {
    if (callback == nullptr) { return; }
    for (int i = 0; i < textureCount; ++i) { gfx::ResTexture* t = textureFile->GetResTexture(i); const char* name = reinterpret_cast<const char*>(t->view); gfx::detail::DescriptorSlot slot; callback(&slot, name, user); t->descriptorSlot = slot; }
    for (int i = 0; i < setCount; ++i) {
        for (int k = 0; k < sets[i].resourceCount; ++k) {
            EmitterResource* e = &sets[i].first[k]; for (int n = 0; n < 3; ++n) { e->textures[n].value = -1; }
            FindTexture(&e->textures[0], e->emitter->texture[0].id); FindTexture(&e->textures[1], e->emitter->texture[1].id); FindTexture(&e->textures[2], e->emitter->texture[2].id);
        }
    }
}
// the function at 0x119b480, which vfx_ResourceFind.cpp holds under another guessed name; not counted here
bool ResourceData::FindTexture(Slot* out, s64 id_) {
    if (id_ == -1) { return false; } const char* name = nullptr;
    if (textureFile != nullptr) {
        const TextureName* n = textureNames; while (n != nullptr) { if (n->id == id_) { name = n->name; break; } n = n->next == 0 ? nullptr : reinterpret_cast<const TextureName*>(reinterpret_cast<const u8*>(n) + n->next); }
        if (name != nullptr) { const int index = textureFile->container.dictionary->IndexOf(name); if (index != -1) { out->value = textureFile->GetResTexture(index)->descriptorSlot.value; return true; } }
    }
    if (parent == nullptr) { return false; } if (parent->FindTexture(out, id_)) { return true; }
    OutputError("Appointed Texture is not found from Resident Resource.\n"); if (name != nullptr) { OutputError("The Texture which was not found is %s.\n", name); } return false;
}
// 0x119d220 _ZN2nn3vfx6detail15GraphicsShaders10InitializeEPNS_3gfx6detail6DeviceEPNS1_4HeapEPNS3_18ResShaderContainerEb
void GraphicsShaders::Initialize(gfx::detail::Device* d, Heap* heap, gfx::ResShaderContainer* c, bool isBindDelayed) {
    container = c; count = c->count; buffer = heap->Allocate(count * sizeof(ShaderProgramData) + 0x20, 128); programs = new (buffer) ShaderProgramData[count];
    if (isBindDelayed) { device = d; for (int i = 0; i < count; ++i) { programs[i].Clear(); } }
    else {
        device = nullptr;
        for (int i = 0; i < count; ++i) {
            gfx::ResShaderVariation* v = &container->variations[i]; const u32 type = InitializeVariation(d, v);
            programs[i].Clear(); programs[i].SetProgram(v, type); programs[i].FindSlots(); programs[i].FindMoreSlots(); codeType = type;
        }
    }
    isValid = true;
}
// 0x119d680 _ZN2nn3vfx6detail14ComputeShaders10InitializeEPNS_3gfx6detail6DeviceEPNS1_4HeapEPNS3_18ResShaderContainerE
void ComputeShaders::Initialize(gfx::detail::Device* d, Heap* heap, gfx::ResShaderContainer* c) {
    container = c; count = c->count; buffer = heap->Allocate(count * sizeof(ComputeProgramData) + 0x20, 128); programs = new (buffer) ComputeProgramData[count];
    for (int i = 0; i < count; ++i) { gfx::ResShaderVariation* v = &container->variations[i]; const u32 type = InitializeVariation(d, v); const gfx::detail::Shader* shader = v->GetResShaderProgram(type)->GetShader(); programs[i].SetShader(shader); codeType = type; }
    isValid = true;
}
// 0x119d450 _ZN2nn3vfx6detail15GraphicsShaders8FinalizeEPNS_3gfx6detail6DeviceEPNS1_4HeapE
void GraphicsShaders::Finalize(gfx::detail::Device* d, Heap* heap) {
    if (programs == nullptr) { return; }
    for (int i = 0; i < count; ++i) { if (programs[i].isValid) { container->variations[i].GetResShaderProgram(codeType)->GetShader()->Finalize(d); programs[i].Finalize(); } }
    heap->Free(buffer); programs = nullptr; buffer = nullptr;
}
// 0x119d530 _ZN2nn3vfx6detail15GraphicsShaders10GetProgramEi
ShaderProgramData* GraphicsShaders::GetProgram(int index) {
    if (!isValid) { return nullptr; }
    if (!programs[index].isValid) {
        gfx::ResShaderVariation* v = &container->variations[index]; gfx::ResShaderProgram* p0 = v->GetResShaderProgram(0); gfx::ResShaderProgram* p1 = v->GetResShaderProgram(1); gfx::ResShaderProgram* p2 = v->GetResShaderProgram(2);
        int result = 3; u32 type = 0; if (p0 != nullptr) { result = p0->Initialize(device); } if (p1 != nullptr && result != 0) { result = p1->Initialize(device); type = 1; } if (p2 != nullptr && result != 0) { result = p2->Initialize(device); type = 2; }
        programs[index].Clear(); programs[index].SetProgram(v, type); programs[index].FindSlots(); programs[index].FindMoreSlots(); codeType = type;
    }
    return &programs[index];
}
inline u32 MakeTag(u8 a, u8 b, u8 c, u8 d) { return a | b << 8 | c << 16 | d << 24; }
inline bool IsTag(const ResBlock* b, char c0, char c1, char c2, char c3) { const u8* p = reinterpret_cast<const u8*>(b); return MakeTag(p[0], p[1], p[2], p[3]) == MakeTag(c0, c1, c2, c3); }
inline ResBlock* FindIn(ResBlock* block, u32 tag) { for (ResBlock* b = GetChild(block); b != nullptr; b = GetNext(b)) { if (b->tag == tag) { return b; } } return nullptr; }
template <class T> inline T* GetData(ResBlock* b) { if (b == nullptr) { return nullptr; } return reinterpret_cast<T*>(reinterpret_cast<u8*>(b) + b->data); }
struct EmitterSetName { UNKNOWN(0, 0x10); u32 next, p14; char name[1]; const EmitterSetName* GetNext() const { return next == 0 ? nullptr : reinterpret_cast<const EmitterSetName*>(reinterpret_cast<const u8*>(this) + next); } };        // 0x10, 0x18
// OPEN 0x1199fa0 _ZN2nn3vfx6detail12ResourceData4LoadEPNS1_8ResBlockE: the second half matches; in the chain of tag tests the game reads the four letters again for the second and third test, here the joined value is reused
void ResourceData::Load(ResBlock* first) {
    gfx::detail::Device* device = static_cast<gfx::detail::Device*>(heap); emitterCount = 0; SizeCounter sizes; sizes.total = 0;
    { gfx::detail::BufferInfo info; info.SetDefault(); info.GetAccess() = 0x10; sizes.alignment = gfx::detail::Buffer::GetBufferAlignment(device, info); }
    const EmitterSetName* name = nullptr;
    for (ResBlock* b = first; b != nullptr; b = GetNext(b)) {
        if (IsTag(b, 'G', 'R', 'T', 'F')) { const size_t start = trackedHeap.total; InitializeTextures(b); ResBlock* c = FindIn(b, 0x544e5447); textureNames = GetData<const TextureName>(c); usedSizes[1] = trackedHeap.total - start; }
        if (IsTag(b, 'P', 'R', 'M', 'A')) { const size_t start = trackedHeap.total; ReadPrimitives(b); usedSizes[2] = trackedHeap.total - start; }
        if (IsTag(b, 'G', '3', 'P', 'R')) { const size_t start = trackedHeap.total; ResBlock* c = FindIn(b, 0x544e3347); modelNames = GetData<const TextureName>(c); ReadModels(b); usedSizes[4] = trackedHeap.total - start; }
        if (IsTag(b, 'G', 'R', 'S', 'N')) { const size_t start = trackedHeap.total; ReadShaders(b); usedSizes[3] = trackedHeap.total - start; }
        if (IsTag(b, 'E', 'S', 'T', 'A')) { const size_t start = trackedHeap.total; ReadEmitterSets(b, &sizes); usedSizes[5] = trackedHeap.total - start; }
        if (IsTag(b, 'E', 'S', 'F', 'T')) { name = GetData<const EmitterSetName>(b); }
    }
    { const size_t start = trackedHeap.total; if (constantMemory.Initialize(static_cast<gfx::detail::Device*>(heap), &trackedHeap, 0x10, sizes.total)) { constantMemory.buffer.GetGpuAddress(&constantMemory.address); } usedSizes[0] = trackedHeap.total - start; }
    gfx::detail::VertexAttributeInfo attributes[16]; gfx::detail::VertexBufferInfo buffers[16]; gfx::detail::VertexStateInfo info; info.SetDefault(); info.attributeCount = 16; info.bufferCount = 16; info.attributes = attributes; info.buffers = buffers; attributes[0].slot = 15;
    const size_t n = util::AlignUp(gfx::detail::VertexState::GetRequiredMemorySize(info), 8); u8* memory = static_cast<u8*>(trackedHeap.Allocate(n * emitterCount, 8)); p538 = memory; const size_t start = trackedHeap.total;
    constantMemory.offset = 0; constantMemory.data = constantMemory.buffer.Map(); size_t offset = 0;
    for (int i = 0; i < setCount; ++i) {
        for (int k = 0; k < sets[i].resourceCount; ++k) { offset = util::AlignUp(offset, 8); sets[i].first[k].p360 = memory + offset; offset += n; sets[i].first[k].vertexStateSize = n; BindEmitter(&sets[i].first[k]); }
        if (name != nullptr) { sets[i].name = name->name; name = name->GetNext(); }
    }
    constantMemory.buffer.FlushMappedRange(0, constantMemory.size); constantMemory.buffer.Unmap(); usedSizes[6] = trackedHeap.total - start;
}
// OPEN 0x1199d10 _ZN2nn3vfx6detail12ResourceDataC1EPNS_3gfx6detail6DeviceEPNS1_4HeapEPvPNS4_10MemoryPoolElmiPNS1_6SystemEbPS2_: 13 words: the order of the stores of the start values
ResourceData::ResourceData(gfx::detail::Device* device, Heap* heap_, void* file_, gfx::detail::MemoryPool* pool_, ptrdiff_t offset, u64 p, int id_, System* system_, bool isBindDelayed_, ResourceData* parent_) {
    file = static_cast<u8*>(file_); emitterDataSize = 0; system = system_; pool = pool_; isReady = true; p20 = offset; poolOffset = p; heap = device; parent = parent_; usedSizes[6] = 0; p30 = 0; usedSizes[5] = 0; usedSizes[3] = 0; usedSizes[1] = 0; usedSizes[2] = 0; usedSizes[4] = 0; setCount = 0; usedSizes[0] = 0; isBindDelayed = isBindDelayed_; primitiveCount = 0; id = id_; modelCount = 0; sets = nullptr; primitiveDataSize = 0; textureNames = nullptr; shaderDataSize = 0; models = nullptr; p538 = nullptr; modelBuffer = nullptr; p500 = 0; textureCount = 0; emitterCount = 0; shaderFile = nullptr; computeDataSize = 0; primitives = nullptr; textureDataSize = 0; computeFile = nullptr; p4b8 = 0; replacedSets = nullptr; modelFile = nullptr; modelDataSize = 0; textureFile = nullptr; trackedHeap.heap = heap_; primitiveBuffer = nullptr;
    const util::BinaryFileHeaderData* header = static_cast<const util::BinaryFileHeaderData*>(file_);
    if (!header->IsSignatureValid(0x2020202042584656)) { Log("Binary Tag Error.\n"); }
    if (header->major != 0x16) { OutputError("Data    Version:%d\n", header->major); OutputError("Runtime Version:%d\n", 0x16); Log("Binary Version Error!!! Please check your binary file.\n"); }
    if (header->minor != 4) { OutputError("Data    API:%d\n", header->minor); OutputError("Runtime API:%d\n", 4); Log("Graphic API Unmatched Error!!! Please check your binary file.\n"); }
    if (!header->IsAlignmentValid()) { OutputError("Required Alignment:%d\n", header->GetAlignment()); OutputError("               Gap:%d\n", reinterpret_cast<uintptr_t>(file) % header->GetAlignment()); Log("Alignment Unmatched Error!!! Please check your binary file.\n"); }
    Load(reinterpret_cast<ResBlock*>(file + header->firstBlock));
}
} } }
