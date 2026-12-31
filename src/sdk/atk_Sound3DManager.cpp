// nn::atk::Sound3DManager: knows the listeners and keeps the data of the sounds with a place. The names follow older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Sound3DListener.h"
#include "sdk/atk_Sound3DAlignment.h"
namespace nn { namespace atk {
using namespace detail;
namespace { Sound3DEngine g_Sound3DEngine; }                              // 0x1ccf778, name is ours
// 0x10e1020 _ZN2nn3atk14Sound3DManagerC2Ev
Sound3DManager::Sound3DManager() : engine(&g_Sound3DEngine), maxPriorityReduction(32), panRange(0.9f), sonicVelocity(0.0f), biquadType(-1), bufferEnd(nullptr), isInitialized(false) { }
// 0x10e1070 _ZNK2nn3atk14Sound3DManager18GetRequiredMemSizeEPKNS0_12SoundArchiveE
size_t Sound3DManager::GetRequiredMemSize(const SoundArchive* archive) const {
    int count = 0; SoundArchive::SoundArchivePlayerInfo info;
    if (archive->ReadSoundArchivePlayerInfo(&info)) { count += info.sequenceSoundCount; count += info.streamSoundCount; count += info.waveSoundCount; }
    return count * sizeof(Sound3DParam);
}
// 0x10e10c0 _ZN2nn3atk14Sound3DManager10InitializeEPKNS0_12SoundArchiveEPvm
bool Sound3DManager::Initialize(const SoundArchive* archive, void* buffer, size_t size) {
    if (isInitialized) { return false; }
    const size_t used = GetRequiredMemSize(archive); pool.CreateImpl(buffer, size, sizeof(Sound3DParam), 16); bufferEnd = reinterpret_cast<const void*>(size - used); isInitialized = true; return true;
}
// 0x10e1160 _ZN2nn3atk14Sound3DManager8FinalizeEv
bool Sound3DManager::Finalize() {
    if (!isInitialized) { return false; }
    engine = &g_Sound3DEngine; maxPriorityReduction = 32; panRange = 0.9f; sonicVelocity = 0.0f; biquadType = -1;
    while (listeners.root.next != &listeners.root) { util::IntrusiveListNode* node = listeners.root.prev; if (&listeners.root != node) { node->Unlink(); // 0x10e1400 _GLOBAL__sub_I_atk_Sound3DManager.cpp
} }
    pool.DestroyImpl(); bufferEnd = nullptr; isInitialized = false; return true;
}
// 0x10e1200 _ZN2nn3atk14Sound3DManager18UpdateAmbientParamEPKvjPNS0_6detail10BasicSound12AmbientParamE
void Sound3DManager::UpdateAmbientParam(const void* arg, u32 id, BasicSound::AmbientParam* param) { if (engine == nullptr) { return; } engine->UpdateAmbientParam(this, static_cast<const Sound3DParam*>(arg), id, param); }
// 0x10e1230 _ZN2nn3atk14Sound3DManager18GetAmbientPriorityEPKvj
int Sound3DManager::GetAmbientPriority(const void* arg, u32 id) { if (engine == nullptr) { return 0; } return engine->GetAmbientPriority(this, static_cast<const Sound3DParam*>(arg), id); }
// 0x10e1260 _ZN2nn3atk14Sound3DManager15AllocAmbientArgEm
// 0x10e12d0 _ZThn8_N2nn3atk14Sound3DManager15AllocAmbientArgEm
void* Sound3DManager::AllocAmbientArg(size_t size) { if (size != sizeof(Sound3DParam)) { return nullptr; } return pool.Alloc(); }
// 0x10e1340 _ZN2nn3atk14Sound3DManager14FreeAmbientArgEPvPKNS0_6detail10BasicSoundE
// 0x10e1350 _ZThn8_N2nn3atk14Sound3DManager14FreeAmbientArgEPvPKNS0_6detail10BasicSoundE
void Sound3DManager::FreeAmbientArg(void* arg, const BasicSound*) { pool.Free(static_cast<Sound3DParam*>(arg)); }
// 0x10e1360 _ZN2nn3atk14Sound3DManager19SetBiquadFilterTypeEi
void Sound3DManager::SetBiquadFilterType(int type) { biquadType = type; }
// 0x10e1370 _ZN2nn3atk12Sound3DParamC2Ev
Sound3DParam::Sound3DParam() : flags(0), userParam(0), soundUserParam(0), decayRatio(0.5f), decayCurve(1), dopplerFactor(0) { CheckAlignment(&position); CheckAlignment(&velocity); }
// 0x10e13d0 _ZN2nn3atk14Sound3DManagerD0Ev
// 0x10e13f0 _ZThn8_N2nn3atk14Sound3DManagerD0Ev
// 0x10e1400 _GLOBAL__sub_I_atk_Sound3DManager.cpp
} }
