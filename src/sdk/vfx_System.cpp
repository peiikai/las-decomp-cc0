// nn::vfx: small functions of the system. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
#include "sdk/vfx_stripe.h"
namespace nn { namespace vfx { namespace detail {
Heap* GetDynamicHeap(); void SetDynamicHeap(Heap* heap); void SetStaticHeap(Heap* heap); void FreeAllDelayed(); void FreeOldDelayed(); void FinalizeCurlNoiseTexture(gfx::detail::Device* device); void FinalizeRandomTable(); void FinalizePrimitives(gfx::detail::Device* device, Heap* heap);        // 0x1193d80, 0x1193c90, 0x1193d70, 0x1193f10, 0x1193fc0, 0x1199670, 0x1199a50, 0x11af8a0
void FinalizeStripes(Heap* heap); void FinalizeSuperStripes(Heap* heap); void FinalizeConnectionStripes(Heap* heap);        // 0x119e1b0, 0x11a14a0, 0x11acdf0
// 0x11a6720 _ZN2nn3vfx6detail6System15GetDrawCallbackEm
DrawPathCallback System::GetDrawCallback(u64 bit) { if (bit == 0) { return nullptr; } for (int i = 0; i < 8; ++i) { if (drawPathBit[i] & bit) { return drawCallback[i]; } } return nullptr; }
// 0x11a56d0 _ZN2nn3vfx6detail6System15AllocateEmitterEv
Emitter* System::AllocateEmitter() {
    Emitter* e = nullptr; int i = 0; do { ++emitterIndex; if (emitterIndex >= emitterMax) { emitterIndex = 0; } if (emitters[emitterIndex].calculator == nullptr) { e = &emitters[emitterIndex]; break; } ++i; } while (i < emitterMax);
    if (e != nullptr) { --freeEmitterCount; return e; } Warning("There is no available Emitter instance.\n"); return nullptr;
}
// 0x11a6820 _ZN2nn3vfx6detail6System13AddComputeJobEPNS1_7EmitterE
void System::AddComputeJob(Emitter* emitter) {
    for (Emitter* e = firstComputeJob; e != nullptr; e = e->nextComputeJob) { if (e == emitter) { return; } }
    if (firstComputeJob == nullptr) { firstComputeJob = emitter; lastComputeJob = emitter; } else { lastComputeJob->nextComputeJob = emitter; lastComputeJob = emitter; } emitter->nextComputeJob = nullptr;
}
// 0x11a5a00 _ZN2nn3vfx6detail6System13AddDeletedSetEPNS1_10EmitterSetE
void System::AddDeletedSet(EmitterSet* set) {
    if (!set->isCreated) { Warning("EmitterSet has been already deleted.\n"); return; }
    os::LockMutex(&mutex); bool isFound = false; for (int i = 0; i < deletedSetCount; ++i) { if (deletedSets[i] == set) { isFound = true; break; } }
    if (!isFound) { deletedSets[deletedSetCount] = set; ++deletedSetCount; } os::UnlockMutex(&mutex);
}
// 0x11a55d0 _ZN2nn3vfx6detail6System16RegisterResourceEPNS1_4HeapEPvibPNS1_12ResourceDataE
bool System::RegisterResource(Heap* heap, void* file, int id, bool isBindDelayed, ResourceData* parent) {
    if (resources[id] != nullptr) { resources[id]->Finalize(heap); heap->Free(resources[id]); resources[id] = nullptr; Warning("vfx system deleted the registered binary. resource id : %d.\n", id); }
    void* p = heap->Allocate(sizeof(ResourceData), 128); if (p == nullptr) { return false; }
    resources[id] = new (p) ResourceData(device, heap, file, nullptr, 0, 0, id, this, isBindDelayed, parent); return true;
}
inline u32 GetFloat24(float value) {                                       // a float with 24 bits: sign, 7 bits, 16 bits
    union { float value; u32 bits; } u; u.value = value; const u32 bits = u.bits, sign = (bits >> 8) & 0x800000; u32 exponent; if ((bits & 0x7fffffff) == 0) { exponent = 0; } else { const u32 e = (bits >> 23) & 0xff; if (e < 0x40) { return sign; } if (e > 0xbf) { return 0x7f0000; } exponent = e - 0x40; }
    return sign | ((bits >> 7) & 0xffff) | ((exponent & 0x7f) << 16);
}
inline float Dot3(float32x4_t a, float32x4_t b) { const float32x4_t s = vmulq_f32(a, b); const float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); return vget_lane_f32(vpadd_f32(sum, sum), 0); }
// 0x11a4570 _ZN2nn3vfx6detail6SystemC1ERKNS1_12SystemConfigE
System::System(const SystemConfig& config) {
    os::InitializeMutex(&mutex, false, 0); os::InitializeMutex(&mutex2, false, 0); util::ReferSymbol("SDK MW+Nintendo+NintendoWare_Vfx-8_2_0-Release");
    resources = nullptr; sets = nullptr; emitters = nullptr; firstComputeJob = nullptr; lastComputeJob = nullptr; Initialize(config.heap, config.dynamicHeap, config);
}
// 0x11a6250 _ZN2nn3vfx6detail6System11SetMatricesEiPKv
void System::SetMatrices(int view, const void* matrices) {
    memcpy(views[view].matrix, matrices, sizeof(views[view].matrix)); void* p = views[view].buffer.Allocate(&views[view].address, sizeof(views[view].matrix));
    if (p != nullptr) { memcpy(p, matrices, sizeof(views[view].matrix)); views[view].buffer.Flush(); } views[view].isMatrixShared = false;
}
// 0x11a6300 _ZN2nn3vfx6detail6System8SortSetsEiij
void System::SortSets(int view, int groupId, u32 mask) {
    EmitterSet* set = firstSet[groupId]; if (set == nullptr) { return; } RenderView* v = &views[view];
    while (set != nullptr) {
        if ((set->p48 & v->setMask) && (set->drawPathMask & mask) && set->isVisible) {
            const float32x4_t position = set->matrix.v[3]; v->entries[v->entryCount].set = set; util::Vector3fType row; util::VectorSet(&row, v->matrix[2].x, v->matrix[2].y, v->matrix[2].z);
            v->entries[v->entryCount].key = set->alpha << 24 | GetFloat24(Dot3(position, row.v) + v->matrix[2].w); ++v->entryCount;
        }
        set = set->next;
    }
    v->usedDrawPaths |= mask;
}
// 0x11a6c50 _ZN2nn3vfx6detail6System14SetRenderStateEPNS_3gfx6detail13CommandBufferEPNS1_7EmitterEjPvPNS1_4ViewE
bool System::SetRenderState(gfx::detail::CommandBuffer* commands, Emitter* emitter, u32 kind, void* user, View* view) {
    DrawArg arg; arg.commands = commands; arg.user = user; arg.shaderKind = kind; arg.emitter = emitter; arg.view = view; arg.isComputed = kind == 3;
    SetShader(view->index, kind == 3 ? nullptr : emitter->data->shaders[kind], 6);
    if (!SetRenderStates(&arg)) { return false; } if (emitter->drawCallback != nullptr) { emitter->drawCallback(&arg); }
    SetShader(view->index, nullptr, 6); return true;
}
inline void AddSet(EmitterSet** first, EmitterSet** last, int groupId, EmitterSet* set) {
    if (first[groupId] == nullptr) { first[groupId] = set; set->previous = nullptr; } else { last[groupId]->next = set; set->previous = last[groupId]; } set->next = nullptr; last[groupId] = set;
}
// 0x11a52e0 _ZN2nn3vfx6detail6SystemD2Ev
// 0x11a5520 _ZN2nn3vfx6detail6SystemD0Ev
System::~System() {
    for (int i = 0; i < setMax; ++i) { sets[i].Finalize(); }
    for (int i = 0; i < resourceMax; ++i) { if (resources[i] != nullptr) { resources[i]->Finalize(nullptr); Warning("vfx system deleted the registered binary. resource id : %d.", i); } }
    gpuBuffer.Finalize(device); GetDynamicHeap()->Free(p16b0); GetDynamicHeap()->Free(p16b8); constantMemory.Finalize(device, &trackedHeap);
    for (int i = 0; i < emitterMax; ++i) { emitters[i].~Emitter(); }
    if (calculator != nullptr) { calculator->~EmitterCalculator(); } for (int i = 0; i < viewCount; ++i) { views[i].buffer.Finalize(device); }
    trackedHeap.Free(p1208); FinalizeCurlNoiseTexture(device); FinalizeRandomTable(); FreeAllDelayed(); FinalizePrimitives(device, &trackedHeap); SetStaticHeap(nullptr); SetDynamicHeap(nullptr);
    FinalizeStripes(&trackedHeap); FinalizeSuperStripes(&trackedHeap); FinalizeConnectionStripes(&trackedHeap); os::FinalizeMutex(&mutex2); os::FinalizeMutex(&mutex);
}
inline EmitterSet* AllocateSet(System* s) { int i = 0; do { ++s->setIndex; if (s->setIndex >= s->setMax) { s->setIndex = 0; } if (!s->sets[s->setIndex].isCreated) { return &s->sets[s->setIndex]; } ++i; } while (i < s->setMax); return nullptr; }
// 0x11a57a0 _ZN2nn3vfx6detail6System9CreateSetEPNS1_16EmitterSetHandleEiiiiPvb
bool System::CreateSet(EmitterSetHandle* out, int setId, int resourceId, int groupId, int flags, void* user, bool isDelayed) {
    ResourceData* r = resources[resourceId]; if (r == nullptr || !r->isReady) { return false; }
    if (r->GetEmitterCount(setId) > freeEmitterCount) { out->set = nullptr; out->handle = -1; Warning("There is no available Emitter instance.\n"); return false; }
    EmitterSet* set = AllocateSet(this);
    if (set == nullptr) { Warning("There is no available EmitterSet instance.\n"); return false; }
    out->set = set; out->handle = createdSetCount++; if (!set->Initialize(setId, out->handle, resourceId, groupId, flags, user)) { set->Finalize(); return false; }
    if (!isDelayed) { AddSet(firstSet, lastSet, groupId, set); return true; }
    os::LockMutex(&mutex2); os::LockMutex(&mutex2); AddSet(firstDelayedSet, lastDelayedSet, groupId, set); os::UnlockMutex(&mutex2); os::UnlockMutex(&mutex2); set->isDelayed = true; return true;
}
// 0x11a5a90 _ZN2nn3vfx6detail6System9RemoveSetEPNS1_10EmitterSetE
void System::RemoveSet(EmitterSet* set) {
    if (!set->IsLinked() && set->isDelayed) {
        if (firstDelayedSet[set->groupId] == set) { firstDelayedSet[set->groupId] = set->next; if (firstDelayedSet[set->groupId] != nullptr) { firstDelayedSet[set->groupId]->previous = nullptr; } if (lastDelayedSet[set->groupId] == set) { lastDelayedSet[set->groupId] = nullptr; } }
        else { if (lastDelayedSet[set->groupId] == set) { lastDelayedSet[set->groupId] = set->previous; } if (set->next != nullptr) { set->next->previous = set->previous; } if (set->previous != nullptr) { set->previous->next = set->next; } else { Log("EmitterSet Remove Failed.\n"); } }
        set->isDelayed = false;
    } else {
        if (firstSet[set->groupId] == set) { firstSet[set->groupId] = set->next; if (firstSet[set->groupId] != nullptr) { firstSet[set->groupId]->previous = nullptr; } if (lastSet[set->groupId] == set) { lastSet[set->groupId] = nullptr; } }
        else { if (lastSet[set->groupId] == set) { lastSet[set->groupId] = set->previous; } if (set->next != nullptr) { set->next->previous = set->previous; } if (set->previous != nullptr) { set->previous->next = set->next; } else { Log("EmitterSet Remove Failed.\n"); } }
    }
    set->next = nullptr; set->previous = nullptr;
}
// 0x11a5c60 _ZN2nn3vfx6detail6System4SwapEv
void System::Swap() {
    if (!isInitialized) { return; } ++frame; calculatedGroups = 0; statistics.Clear(); firstComputeJob = nullptr; lastComputeJob = nullptr; FreeOldDelayed(); gpuBuffer.Update();
    for (int i = 0; i < viewCount; ++i) { memset(views[i].drawPathMask, 0, sizeof(views[i].drawPathMask)); memset(views[i].viewMask, 0, sizeof(views[i].viewMask)); memset(views[i].mask2, 0, sizeof(views[i].mask2)); }
    os::LockMutex(&mutex); for (int i = 0; i < deletedSetCount; ++i) { deletedSets[i]->Finalize(); RemoveSet(deletedSets[i]); deletedSets[i] = nullptr; } deletedSetCount = 0; os::UnlockMutex(&mutex);
    os::LockMutex(&mutex2); bool isMoved = false;
    for (int i = 0; i < 64; ++i) { EmitterSet* set = firstDelayedSet[i]; if (set != nullptr) { while (set != nullptr) { EmitterSet* next = set->next; AddSet(firstSet, lastSet, i, set); set->isDelayed = false; set = next; } isMoved = true; } }
    os::UnlockMutex(&mutex2); if (isMoved) { memset(firstDelayedSet, 0, sizeof(firstDelayedSet)); memset(lastDelayedSet, 0, sizeof(lastDelayedSet)); }
}
// 0x11a5f90 _ZN2nn3vfx6detail6System12CalculateSetEPNS1_10EmitterSetEfi
bool System::CalculateSet(EmitterSet* set, float step, int bufferIndex) {
    const s64 groupId = set->groupId; if (step != 0.0f) { calculatedGroups |= 1ull << groupId; } if (set->isCalculated == 1) { set->Calculate(step, bufferIndex, false, emitterCalculateCallback); } else { set->Calculate(0.0f, bufferIndex, false, emitterCalculateCallback); }
    if (set->statistics.emitterCount > 0) {
        if (set->isCreated) {
            ++statistics.emitterSetCount; statistics.emitterCount += set->statistics.emitterCount; statistics.calculatedCount += set->statistics.calculatedCount;
            for (int i = 0; i < 3; ++i) { statistics.particleCount[i] += set->statistics.particleCount[i]; } statistics.childCount += set->statistics.childCount;
            for (int i = 0; i < 3; ++i) { statistics.emitterCountOf[i] += set->statistics.emitterCountOf[i]; } for (int i = 0; i < 2; ++i) { statistics.stripeCount[i] += set->statistics.stripeCount[i]; }
            statistics.constantSize += set->statistics.constantSize; statistics.pluginCount += set->statistics.pluginCount; statistics.constantSize += set->statistics.constantSize;
            views[0].drawPathMask[groupId] |= set->drawPathMask; views[0].viewMask[groupId] |= set->viewMask; views[0].mask2[groupId] |= set->p40; return true;
        }
    } else if (set->isCreated) {
        os::LockMutex(&mutex); bool isFound = false; for (int i = 0; i < deletedSetCount; ++i) { if (deletedSets[i] == set) { isFound = true; break; } }
        if (!isFound) { deletedSets[deletedSetCount] = set; ++deletedSetCount; } os::UnlockMutex(&mutex); return false;
    }
    Warning("Invalid EmitterSet has been detected. Invalidates handle."); set->handle = -1; return false;
}
} } }
