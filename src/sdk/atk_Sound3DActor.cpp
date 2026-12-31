// nn::atk::Sound3DActor: a thing with a place that sounds belong to. The names follow older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundActor.h"
#include "sdk/atk_SoundArchivePlayer.h"
#include "sdk/atk_Sound3DAlignment.h"
namespace nn { namespace atk {
using namespace detail;
// 0x10e0620 _ZN2nn3atk12Sound3DActor10InitializeERNS0_18SoundArchivePlayerERNS0_14Sound3DManagerE
void Sound3DActor::Initialize(SoundArchivePlayer& player, Sound3DManager& m) { if (isInitialized) { return; } SoundActor::Initialize(player); manager = &m; archivePlayer = &player; isInitialized = true; isFinalized = false; }
// 0x10e0670 _ZN2nn3atk12Sound3DActorC2Ev
Sound3DActor::Sound3DActor() : manager(nullptr), archivePlayer(nullptr), userParam(0), isPositionReset(true), isInitialized(false), isFinalized(true) { CheckAlignment(&position); CheckAlignment(&velocity); position.v = Float32x4(); velocity.v = Float32x4(); }
// 0x10e0700 _ZN2nn3atk12Sound3DActorD2Ev
// 0x10e0850 _ZN2nn3atk12Sound3DActorD0Ev
// 0x10e07d0 _ZThn208_N2nn3atk12Sound3DActorD1Ev
// 0x10e08c0 _ZThn208_N2nn3atk12Sound3DActorD0Ev
Sound3DActor::~Sound3DActor() { Finalize(); }
// 0x10e0780 _ZN2nn3atk12Sound3DActor8FinalizeEv
void Sound3DActor::Finalize() { if (isFinalized) { return; } ForEachSound(ResetCallback(this), false); SoundActor::Finalize(); isInitialized = false; isFinalized = true; manager = nullptr; archivePlayer = nullptr; }
// 0x10e0930 _ZN2nn3atk10SoundActor12ForEachSoundINS0_12Sound3DActor13ResetCallbackEEET_S5_b
// 0x10e0c30 _ZN2nn3atk12Sound3DActor14StartSoundImplEPNS0_11SoundHandleEjPKNS0_14SoundStartable9StartInfoEPKNS0_10SoundActor13SetupSoundArgE
SoundStartable::StartResult Sound3DActor::StartSoundImpl(SoundHandle* handle, u32 id, const StartInfo* info, const SetupSoundArg* arg) { return Sound3DActor::StartSoundImpl(handle, id, nullptr, info, arg); }
// 0x10e0c60 _ZN2nn3atk12Sound3DActor14StartSoundImplEPNS0_11SoundHandleEjPKcPKNS0_14SoundStartable9StartInfoEPKNS0_10SoundActor13SetupSoundArgE
SoundStartable::StartResult Sound3DActor::StartSoundImpl(SoundHandle* handle, u32 id, const char* archiveName, const StartInfo* info, const SetupSoundArg* arg) {
    if (!isInitialized) { return StartResult(StartResult::ErrorNotInitialized); }
    Sound3DParam param; param.position = position; param.velocity = velocity; param.userParam = userParam;
    if (archivePlayer != nullptr) {
        const SoundArchive& archive = archiveName != nullptr ? archivePlayer->GetSoundArchive(archiveName) : archivePlayer->GetSoundArchive();
        SoundArchive::Sound3DInfo sound3D;
        if (archive.ReadSound3DInfo(&sound3D, id)) {
            param.flags = sound3D.flags; param.decayRatio = sound3D.decayRatio; param.dopplerFactor = sound3D.dopplerFactor;
            switch (sound3D.decayCurve) { case 1: param.decayCurve = 1; break; case 2: param.decayCurve = 2; break; default: param.decayCurve = 1; break; }
        }
        param.soundUserParam = archive.GetSoundUserParam(id);
    }
    BasicSound::AmbientInfo ambient; ambient.paramUpdateCallback = manager; ambient.argUpdateCallback = this; ambient.argAllocatorCallback = manager; ambient.arg = &param; ambient.argSize = sizeof(param);
    const StartResult result = SoundActor::StartSoundImpl(handle, id, archiveName, info, &ambient, arg);
    if (handle->IsAttachedSound()) { handle->sound->SetPanCurve(3); }
    return result;
}
// 0x10e0dd0 _ZN2nn3atk12Sound3DActor11SetPositionERKNS0_8Vector3fE
void Sound3DActor::SetPosition(const Vector3f& p) { if (!isPositionReset) { velocity.v = p.v - position.v; } position = p; isPositionReset = false; }
// 0x10e0e00 _ZN2nn3atk12Sound3DActor16UpdateAmbientArgEPvPKNS0_6detail10BasicSoundE
// 0x10e0e30 _ZThn208_N2nn3atk12Sound3DActor16UpdateAmbientArgEPvPKNS0_6detail10BasicSoundE
void Sound3DActor::UpdateAmbientArg(void* arg, const BasicSound*) { Sound3DParam* param = static_cast<Sound3DParam*>(arg); param->position = position; param->velocity = velocity; param->userParam = userParam; }
} }
