// nn::vfx: the order in which the particles of an emitter are drawn. The four comparisons are used with std::sort; names are guesses.
// level: O3 no-exceptions
// flags: -g
#include <stdint.h>
#include <algorithm>
#include "sdk/gfx.h"
#include "sdk/vfx_stripe.h"
#pragma GCC visibility push(default)
namespace nn { namespace vfx { namespace detail {
struct SortSetDescending { bool operator()(const SortEntry& a, const SortEntry& b) const { return a.key > b.key; } };
struct SortAscending {                                                     // equal values keep the order of the particles
    bool operator()(const SortedParticle& a, const SortedParticle& b) const {
        if (a.key > b.key) return false;
        if (a.key < b.key) return true;
        return a.index < b.index;
    }
};
struct SortDescending {
    bool operator()(const SortedParticle& a, const SortedParticle& b) const {
        if (a.key < b.key) return false;
        if (a.key > b.key) return true;
        return a.index < b.index;
    }
};
struct SortDepthAscending {                                                // values below zero are ordered the other way round
    bool operator()(const SortedParticle& a, const SortedParticle& b) const { return a.key < 0.0f && b.key < 0.0f ? a.key > b.key : a.key < b.key; }
};
struct SortDepthDescending {
    bool operator()(const SortedParticle& a, const SortedParticle& b) const { return a.key < 0.0f && b.key < 0.0f ? a.key < b.key : a.key > b.key; }
};
// 0x11a6430 _ZN2nn3vfx6detail6System8DrawSetsEiPNS_3gfx6detail13CommandBufferEbPv
void System::DrawSets(int view, gfx::detail::CommandBuffer* commands, bool isCached, void* user) {
    RenderView* v = &views[view]; if (v->entryCount == 0) { v->usedDrawPaths = 0; return; }
    std::sort(v->entries, v->entries + v->entryCount, SortSetDescending()); View* arg = GetView(view);
    for (int i = 0; i < v->entryCount; ++i) { v->entries[i].set->Draw(commands, v->usedDrawPaths, isCached, user, arg, emitterFilter, emitterDrawCallback); }
    v->entryCount = 0; v->usedDrawPaths = 0;
}
inline bool IsAlive(const Emitter* e, int i, float time) { return time - e->properties[i].createTime < e->properties[i].life; }
// 0x11a6870 _ZN2nn3vfx6detail6System13SortParticlesEPPNS1_14SortedParticleEPiPKNS1_7EmitterEiif
bool System::SortParticles(SortedParticle** out, int* count, const Emitter* e, int type, int view, float time) {
    if (e->particleCount > sortedParticleMax) { Warning("Particle sort has failed. More buffer size is needed. \n"); *out = nullptr; *count = 0; return false; }
    *out = views[view].sortedParticles; *count = 0; const ParticleArrays* p = e->current; if (e->resource->calculationType == 0) { p = &e->particles; }
    switch (type) {
    case 3: {
        for (int i = 0; i < e->particleCount; ++i) { if (IsAlive(e, i, time)) { (*out)[*count].key = p->movement[i].w; (*out)[*count].index = i; ++*count; } }
        std::sort(*out, *out + *count, SortAscending());   break; }
    case 1: {
        for (int i = 0; i < e->particleCount; ++i) { if (IsAlive(e, i, time)) { (*out)[*count].key = p->movement[i].w; (*out)[*count].index = i; ++*count; } }
        std::sort(*out, *out + *count, SortDescending());   break; }
    case 2: {
        const util::Float4* m = views[view].matrix;
        for (int i = 0; i < e->particleCount; ++i) {
            if (time - e->properties[i].createTime < e->properties[i].life) {
                util::Vector3fType position; position.v = util::LoadFloat3(&p->position[i]); util::Matrix4x3fType matrix; LoadFollowMatrix(&matrix, e, e->particles.matrix[0][i], e->particles.matrix[1][i], e->particles.matrix[2][i]); util::VectorTransform(&position, position, matrix);
                (*out)[*count].key = m[2].x * util::VectorGetX(position) + m[2].y * util::VectorGetY(position) + m[2].z * util::VectorGetZ(position) + m[2].w; (*out)[*count].index = i; ++*count;
            }
        }
        if (e->data->emitter->p89b != 0) { std::sort(*out, *out + *count, SortDepthAscending()); } else { std::sort(*out, *out + *count, SortDepthDescending()); }   break; }
    }
    return true;
}
} } }
// 0x11a7c30 _ZNSt3__16__sortIRN2nn3vfx6detail13SortAscendingEPNS3_14SortedParticleEEEvT0_S8_T_
template void std::__sort<nn::vfx::detail::SortAscending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortAscending&);
// 0x11a8330 _ZNSt3__17__sort4IRN2nn3vfx6detail13SortAscendingEPNS3_14SortedParticleEEEjT0_S8_S8_S8_T_
template unsigned std::__sort4<nn::vfx::detail::SortAscending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortAscending&);
// 0x11a8570 _ZNSt3__17__sort5IRN2nn3vfx6detail13SortAscendingEPNS3_14SortedParticleEEEjT0_S8_S8_S8_S8_T_
template unsigned std::__sort5<nn::vfx::detail::SortAscending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortAscending&);
// 0x11a86a0 _ZNSt3__118__insertion_sort_3IRN2nn3vfx6detail13SortAscendingEPNS3_14SortedParticleEEEvT0_S8_T_
template void std::__insertion_sort_3<nn::vfx::detail::SortAscending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortAscending&);
// 0x11a88a0 _ZNSt3__127__insertion_sort_incompleteIRN2nn3vfx6detail13SortAscendingEPNS3_14SortedParticleEEEbT0_S8_T_
template bool std::__insertion_sort_incomplete<nn::vfx::detail::SortAscending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortAscending&);
// 0x11a8d30 _ZNSt3__16__sortIRN2nn3vfx6detail14SortDescendingEPNS3_14SortedParticleEEEvT0_S8_T_
template void std::__sort<nn::vfx::detail::SortDescending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDescending&);
// 0x11a9430 _ZNSt3__17__sort4IRN2nn3vfx6detail14SortDescendingEPNS3_14SortedParticleEEEjT0_S8_S8_S8_T_
template unsigned std::__sort4<nn::vfx::detail::SortDescending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDescending&);
// 0x11a9670 _ZNSt3__17__sort5IRN2nn3vfx6detail14SortDescendingEPNS3_14SortedParticleEEEjT0_S8_S8_S8_S8_T_
template unsigned std::__sort5<nn::vfx::detail::SortDescending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDescending&);
// 0x11a97a0 _ZNSt3__118__insertion_sort_3IRN2nn3vfx6detail14SortDescendingEPNS3_14SortedParticleEEEvT0_S8_T_
template void std::__insertion_sort_3<nn::vfx::detail::SortDescending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDescending&);
// 0x11a99a0 _ZNSt3__127__insertion_sort_incompleteIRN2nn3vfx6detail14SortDescendingEPNS3_14SortedParticleEEEbT0_S8_T_
template bool std::__insertion_sort_incomplete<nn::vfx::detail::SortDescending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDescending&);
// 0x11a9e30 _ZNSt3__16__sortIRN2nn3vfx6detail18SortDepthAscendingEPNS3_14SortedParticleEEEvT0_S8_T_
template void std::__sort<nn::vfx::detail::SortDepthAscending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDepthAscending&);
// 0x11aa5e0 _ZNSt3__17__sort4IRN2nn3vfx6detail18SortDepthAscendingEPNS3_14SortedParticleEEEjT0_S8_S8_S8_T_
template unsigned std::__sort4<nn::vfx::detail::SortDepthAscending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDepthAscending&);
// 0x11aa810 _ZNSt3__17__sort5IRN2nn3vfx6detail18SortDepthAscendingEPNS3_14SortedParticleEEEjT0_S8_S8_S8_S8_T_
template unsigned std::__sort5<nn::vfx::detail::SortDepthAscending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDepthAscending&);
// 0x11aa960 _ZNSt3__118__insertion_sort_3IRN2nn3vfx6detail18SortDepthAscendingEPNS3_14SortedParticleEEEvT0_S8_T_
template void std::__insertion_sort_3<nn::vfx::detail::SortDepthAscending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDepthAscending&);
// 0x11aaba0 _ZNSt3__127__insertion_sort_incompleteIRN2nn3vfx6detail18SortDepthAscendingEPNS3_14SortedParticleEEEbT0_S8_T_
template bool std::__insertion_sort_incomplete<nn::vfx::detail::SortDepthAscending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDepthAscending&);
// 0x11ab060 _ZNSt3__16__sortIRN2nn3vfx6detail19SortDepthDescendingEPNS3_14SortedParticleEEEvT0_S8_T_
template void std::__sort<nn::vfx::detail::SortDepthDescending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDepthDescending&);
// 0x11ab810 _ZNSt3__17__sort4IRN2nn3vfx6detail19SortDepthDescendingEPNS3_14SortedParticleEEEjT0_S8_S8_S8_T_
template unsigned std::__sort4<nn::vfx::detail::SortDepthDescending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDepthDescending&);
// 0x11aba40 _ZNSt3__17__sort5IRN2nn3vfx6detail19SortDepthDescendingEPNS3_14SortedParticleEEEjT0_S8_S8_S8_S8_T_
template unsigned std::__sort5<nn::vfx::detail::SortDepthDescending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDepthDescending&);
// 0x11abb90 _ZNSt3__118__insertion_sort_3IRN2nn3vfx6detail19SortDepthDescendingEPNS3_14SortedParticleEEEvT0_S8_T_
template void std::__insertion_sort_3<nn::vfx::detail::SortDepthDescending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDepthDescending&);
// 0x11abdd0 _ZNSt3__127__insertion_sort_incompleteIRN2nn3vfx6detail19SortDepthDescendingEPNS3_14SortedParticleEEEbT0_S8_T_
template bool std::__insertion_sort_incomplete<nn::vfx::detail::SortDepthDescending&, nn::vfx::detail::SortedParticle*>(nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortedParticle*, nn::vfx::detail::SortDepthDescending&);
// 0x11a6e20 _ZNSt3__16__sortIRN2nn3vfx6detail17SortSetDescendingEPNS3_9SortEntryEEEvT0_S8_T_
template void std::__sort<nn::vfx::detail::SortSetDescending&, nn::vfx::detail::SortEntry*>(nn::vfx::detail::SortEntry*, nn::vfx::detail::SortEntry*, nn::vfx::detail::SortSetDescending&);
// 0x11a76c0 _ZNSt3__17__sort4IRN2nn3vfx6detail17SortSetDescendingEPNS3_9SortEntryEEEjT0_S8_S8_S8_T_
template unsigned std::__sort4<nn::vfx::detail::SortSetDescending&, nn::vfx::detail::SortEntry*>(nn::vfx::detail::SortEntry*, nn::vfx::detail::SortEntry*, nn::vfx::detail::SortEntry*, nn::vfx::detail::SortEntry*, nn::vfx::detail::SortSetDescending&);
// 0x11a7870 _ZNSt3__127__insertion_sort_incompleteIRN2nn3vfx6detail17SortSetDescendingEPNS3_9SortEntryEEEbT0_S8_T_
template bool std::__insertion_sort_incomplete<nn::vfx::detail::SortSetDescending&, nn::vfx::detail::SortEntry*>(nn::vfx::detail::SortEntry*, nn::vfx::detail::SortEntry*, nn::vfx::detail::SortSetDescending&);
