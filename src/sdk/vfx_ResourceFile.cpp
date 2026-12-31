// nn::vfx: how the parts of a loaded file are set up and given back. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include <new>
#include "sdk/g3d.h"
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
enum { Tag_Primitive = 'P' | 'R' << 8 | 'I' << 16 | 'M' << 24, Tag_Emitter = 'E' | 'M' << 8 | 'T' << 16 | 'R' << 24, Tag_ComputeShader = 'G' | 'R' << 8 | 'S' << 16 | 'C' << 24 };
inline ResBlock* GetNext(ResBlock* b) { return b->next == 0xffffffff ? nullptr : reinterpret_cast<ResBlock*>(reinterpret_cast<u8*>(b) + b->next); }
inline ResBlock* GetChild(ResBlock* b) { return b->child == 0xffffffff ? nullptr : reinterpret_cast<ResBlock*>(reinterpret_cast<u8*>(b) + b->child); }
inline ResBlock* Find(ResBlock* b, u32 tag) { while (b != nullptr) { if (b->tag == tag) { return b; } b = GetNext(b); } return nullptr; }
inline ResBlock* FindIn(ResBlock* block, u32 tag) { for (ResBlock* b = GetChild(block); b != nullptr; b = GetNext(b)) { if (b->tag == tag) { return b; } } return nullptr; }
inline int Count(ResBlock* b, u32 tag) { int count = 0; while (b != nullptr) { if (b->tag == tag) { ++count; } b = GetNext(b); } return count; }
inline void* GetData(ResBlock* b) { return reinterpret_cast<u8*>(b) + b->data; }
// OPEN 0x119a550 _ZN2nn3vfx6detail12ResourceData8FinalizeEPNS1_4HeapE: 2 words: two instructions before the last call are swapped
void ResourceData::Finalize(Heap* h) {
    parent = nullptr; if (h == nullptr) { Warning("Heap is not set in the argument of the resource destruction method."); } else { trackedHeap.heap = h; }
    if (p538 != nullptr) { trackedHeap.Free(p538); }
    if (shaderFile != nullptr) { shaderFile->GetResShaderContainer()->Finalize(static_cast<gfx::detail::Device*>(heap)); shaderFile = nullptr; } if (computeFile != nullptr) { computeFile->GetResShaderContainer()->Finalize(static_cast<gfx::detail::Device*>(heap)); computeFile = nullptr; }
    graphicsShaders.Finalize(static_cast<gfx::detail::Device*>(heap), &trackedHeap); computeShaders.Finalize(static_cast<gfx::detail::Device*>(heap), &trackedHeap);
    primitives = nullptr; if (primitiveBuffer != nullptr) { trackedHeap.Free(primitiveBuffer); primitiveBuffer = nullptr; } if (modelBuffer != nullptr) { trackedHeap.Free(modelBuffer); modelBuffer = nullptr; }
    if (modelFile != nullptr) { modelFile->Cleanup(static_cast<gfx::detail::Device*>(heap)); modelFile = nullptr; }
    for (int i = 0; i < textureCount; ++i) { gfx::ResTexture* t = textureFile->GetResTexture(i); gfx::detail::Device* d = static_cast<gfx::detail::Device*>(heap); t->texture->Finalize(d); t->view->Finalize(d); }
    if (textureFile != nullptr) { gfx::ResTextureFile* f = textureFile; if (f->container.pool == f->container.ownPool) { f->container.pool->Finalize(static_cast<gfx::detail::Device*>(heap)); } f->container.pool = nullptr; textureFile = nullptr; }
    for (int i = 0; i < setCount; ++i) {
        for (int k = 0; k < sets[i].resourceCount; ++k) { EmitterResource* e = &sets[i].first[k]; e->FinalizeStates(static_cast<gfx::detail::Device*>(heap)); e->FinalizeUniforms(static_cast<gfx::detail::Device*>(heap)); } trackedHeap.Free(sets[i].resources);
    }
    if (sets != nullptr) { trackedHeap.Free(sets); sets = nullptr; } if (replacedSets != nullptr) { trackedHeap.Free(replacedSets); replacedSets = nullptr; }
    if (constantMemory.isReady) { constantMemory.Finalize(static_cast<gfx::detail::Device*>(heap), &trackedHeap); } if (dynamicMemory.isReady) { dynamicMemory.Finalize(static_cast<gfx::detail::Device*>(heap), &trackedHeap); }
}
// 0x119aa50 _ZN2nn3vfx6detail12ResourceData14ReadPrimitivesEPNS1_8ResBlockE
void ResourceData::ReadPrimitives(ResBlock* block) {
    primitiveCount = Count(GetChild(block), Tag_Primitive); if (primitiveCount == 0) { primitiveBuffer = nullptr; primitives = nullptr; return; }
    primitiveBuffer = trackedHeap.Allocate(primitiveCount * sizeof(FilePrimitive) + 0x20, 128); primitives = new (primitiveBuffer) FilePrimitive[primitiveCount];
    ResBlock* first = Find(GetChild(block), Tag_Primitive); size_t alignment;
    { gfx::detail::Device* device = static_cast<gfx::detail::Device*>(heap); gfx::detail::BufferInfo info; info.SetDefault(); info.access = 4; alignment = gfx::detail::Buffer::GetBufferAlignment(device, info); }
    size_t size = 0; for (ResBlock* b = first; b != nullptr; b = GetNext(b)) { size += (FilePrimitive::GetSize(b) + alignment - 1) & ~(alignment - 1); }
    if (dynamicMemory.Initialize(static_cast<gfx::detail::Device*>(heap), &trackedHeap, 4, size)) { dynamicMemory.buffer.GetGpuAddress(&dynamicMemory.address); }
    dynamicMemory.offset = 0; dynamicMemory.data = dynamicMemory.buffer.Map();
    int i = 0; ResBlock* b = first; while (b != nullptr) { if (primitives[i].Initialize(&dynamicMemory, b)) { primitiveDataSize += b->size; if (b->next == 0xffffffff) { break; } } else { Warning("Faild to initialize primitive: Index %d \n", i); if (b->next == 0xffffffff) { break; } } b = reinterpret_cast<ResBlock*>(reinterpret_cast<u8*>(b) + b->next); ++i; }
    dynamicMemory.buffer.FlushMappedRange(0, dynamicMemory.size); dynamicMemory.buffer.Unmap();
}
// 0x119acf0 _ZN2nn3vfx6detail12ResourceData10ReadModelsEPNS1_8ResBlockE
void ResourceData::ReadModels(ResBlock* block) {
    if (block->size < 0x21) { return; } u8* p = static_cast<u8*>(GetData(block)); if (p == nullptr) { return; }
    u8* start = file; modelDataSize = block->size; modelFile = g3d::ResFile::ResCast(p); gfx::detail::Device* device = static_cast<gfx::detail::Device*>(heap);
    if (pool != nullptr) { modelFile->Setup(device, pool, poolOffset + (p - start), p20); } else { modelFile->Setup(device); }
    g3d::ResFile* f = modelFile; modelCount = f->GetModelCount(); if (modelCount == 0) { modelBuffer = nullptr; models = nullptr; return; }
    modelBuffer = trackedHeap.Allocate(modelCount * sizeof(ModelPrimitive) + 0x20, 128); models = new (modelBuffer) ModelPrimitive[modelCount];
    const TextureName* name = modelNames; for (int i = 0; i < modelCount; i++) { this->models[i].Initialize(f->models + i, name); name = name->next == 0 ? nullptr : reinterpret_cast<const TextureName*>(reinterpret_cast<const u8*>(name) + name->next); }
}
// 0x119ae90 _ZN2nn3vfx6detail12ResourceData11ReadShadersEPNS1_8ResBlockE
void ResourceData::ReadShaders(ResBlock* block) {
    shaderDataSize = block->size; void* data = GetData(block); u8* start = file; shaderFile = gfx::ResShaderFile::ResCast(data); gfx::ResShaderContainer* c = shaderFile->GetResShaderContainer();
    if (pool != nullptr) { c->Initialize(static_cast<gfx::detail::Device*>(heap), pool, reinterpret_cast<void*>(poolOffset + (reinterpret_cast<u8*>(c) - start)), reinterpret_cast<void*>(p20)); } else { c->Initialize(static_cast<gfx::detail::Device*>(heap), nullptr, nullptr, nullptr); }
    graphicsShaders.Initialize(static_cast<gfx::detail::Device*>(heap), &trackedHeap, c, isBindDelayed);
    ResBlock* b = FindIn(block, Tag_ComputeShader); computeDataSize = 0; if (b != nullptr) {
    computeDataSize = b->size; computeFile = gfx::ResShaderFile::ResCast(GetData(b)); gfx::ResShaderContainer* k = computeFile->GetResShaderContainer();
    if (pool != nullptr) { k->Initialize(static_cast<gfx::detail::Device*>(heap), pool, reinterpret_cast<void*>(reinterpret_cast<u8*>(k) - start + poolOffset), reinterpret_cast<void*>(p20)); } else { k->Initialize(static_cast<gfx::detail::Device*>(heap), nullptr, nullptr, nullptr); }
    computeShaders.Initialize(static_cast<gfx::detail::Device*>(heap), &trackedHeap, k);
    }
}
inline ResBlock* FindNext(ResBlock* b, u32 tag) { if (b->next == 0xffffffff) { return nullptr; } b = reinterpret_cast<ResBlock*>(reinterpret_cast<u8*>(b) + b->next); do { if (b->tag == tag) { return b; } b = GetNext(b); } while (b != nullptr); return nullptr; }
inline void Link(EmitterResource* previous, EmitterResource* e) { e->next = nullptr; if (previous != nullptr) { previous->next = e; } }
inline void CountSizes(SizeCounter* sizes, const EmitterResource* e) {
    sizes->Add(0x750); if (e->customShaderData != nullptr) { sizes->Add(e->customShaderSize); } if (e->pluginData != nullptr) { sizes->Add(0x80); } if (e->hasField) { sizes->Add(0x120); }
}
inline void SetData(EmitterResource* e, ResBlock* b) { u8* p = static_cast<u8*>(GetData(b)); e->emitter = reinterpret_cast<ResEmitter*>(p); e->uniforms = reinterpret_cast<EmitterUniforms*>(p + 0x50); }
// OPEN 0x119b6e0 _ZN2nn3vfx6detail12ResourceData14ReadEmitterSetEPNS1_14EmitterSetDataEPNS1_11SizeCounterE: the shape is right, the registers in the loop over the emitters are not
void ResourceData::ReadEmitterSet(EmitterSetData* set, SizeCounter* sizes) {
    set->isDrawnAlways = true; set->info = static_cast<const ResEmitterSet*>(GetData(set->block)); emitterCount += set->info->emitterCount;
    set->emitterCount = Count(GetChild(set->block), Tag_Emitter); set->resourceCount = set->info->emitterCount;
    set->resources = static_cast<EmitterResource*>(trackedHeap.Allocate(set->resourceCount * sizeof(EmitterResource) + 0x20, 128)); set->first = new (set->resources) EmitterResource[set->resourceCount];
    ResBlock* b = FindIn(set->block, Tag_Emitter); set->p29 = false; set->p2a = false; int index = 0, number = 0; EmitterResource* previous = nullptr;
    while (b != nullptr) {
        EmitterResource* const e = &set->first[index++]; Link(previous, e); previous = e;
        e->p8 = number; SetData(e, b); e->ReadBlocks(b); CountSizes(sizes, e); emitterDataSize += b->size;
        if (e->emitter->isLifeInfinite) { set->p2a = true; }  if (!e->emitter->isOneTime) { set->p29 = true; } e->childCount = 0; memset(e->children, 0, sizeof(e->children));
        int n = 0; for (ResBlock* c = GetChild(b); c != nullptr; c = GetNext(c)) {
            EmitterResource* child = &set->first[index + n]; child->p8 = n; SetData(child, c); child->ReadBlocks(c); CountSizes(sizes, child); child->isChild = true; if (child->emitter->isLifeInfinite) { set->p2a = true; }
            e->children[n] = child; child->next = nullptr; memset(e->children[n]->children, 0, sizeof(e->children)); ++n;
        }
        index += n; e->childCount = n; ++number; b = FindNext(b, Tag_Emitter);
    }
}
} } }
