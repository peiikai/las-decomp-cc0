// nn::atk::SoundActor: a thing that sounds belong to. The names follow older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundActor.h"
#include "sdk/atk_SoundArchivePlayer.h"
namespace nn { namespace atk {
// 0x10e1e50 _ZN2nn3atk10SoundActorC2Ev
SoundActor::SoundActor() : archivePlayer(nullptr), isInitialized(false), isFinalized(true) {}
// 0x10e1ec0 _ZN2nn3atk10SoundActor10InitializeERNS0_18SoundArchivePlayerE
void SoundActor::Initialize(SoundArchivePlayer& player) {
    if (isInitialized) { return; }
    archivePlayer = &player; for (int i = 0; i < ActorPlayerCount; i++) { currentPlayers[i] = &players[i]; players[i].SetPlayableSoundCount(i == 0 ? 0x7fffffff : 1); }
    isInitialized = true; isFinalized = false;
}
// 0x10e1f40 _ZN2nn3atk10SoundActorD2Ev
// 0x10e2090 _ZN2nn3atk10SoundActorD0Ev
SoundActor::~SoundActor() { Finalize(); }
// 0x10e2000 _ZN2nn3atk10SoundActor8FinalizeEv
void SoundActor::Finalize() {
    if (isFinalized) { return; }
    for (int i = 0; i < ActorPlayerCount; i++) { currentPlayers[i]->Finalize(this); currentPlayers[i] = nullptr; }
    isInitialized = false; isFinalized = true; archivePlayer = nullptr; param.Reset();
}
// 0x10e20c0 _ZN2nn3atk10SoundActor12StopAllSoundEi
void SoundActor::StopAllSound(int fadeFrames) { for (int i = 0; i < ActorPlayerCount; i++) { currentPlayers[i]->StopAllSound(fadeFrames); } }
// 0x10e2110 _ZN2nn3atk10SoundActor13PauseAllSoundEbi
void SoundActor::PauseAllSound(bool isPaused, int fadeFrames) { for (int i = 0; i < ActorPlayerCount; i++) { currentPlayers[i]->PauseAllSound(isPaused, fadeFrames); } }
// 0x10e2180 _ZNK2nn3atk10SoundActor20GetPlayingSoundCountEi
int SoundActor::GetPlayingSoundCount(int player) const { return currentPlayers[player]->GetPlayingSoundCount(); }
// 0x10e21c0 _ZN2nn3atk10SoundActor14StartSoundImplEPNS0_11SoundHandleEjPKNS0_14SoundStartable9StartInfoEPKNS1_13SetupSoundArgE
SoundStartable::StartResult SoundActor::StartSoundImpl(SoundHandle* handle, u32 id, const StartInfo* info, const SetupSoundArg* arg) {
    if (!isInitialized) { return StartResult(StartResult::ErrorNotInitialized); } return archivePlayer->SetupSoundImpl(handle, id, nullptr, this, arg->isHold, nullptr, info);
}
// 0x10e2210 _ZN2nn3atk10SoundActor14StartSoundImplEPNS0_11SoundHandleEjPKcPKNS0_14SoundStartable9StartInfoEPKNS1_13SetupSoundArgE
SoundStartable::StartResult SoundActor::StartSoundImpl(SoundHandle* handle, u32 id, const char* archiveName, const StartInfo* info, const SetupSoundArg* arg) {
    if (!isInitialized) { return StartResult(StartResult::ErrorNotInitialized); } return archivePlayer->SetupSoundImpl(handle, id, nullptr, this, arg->isHold, archiveName, info);
}
// 0x10e2250 _ZN2nn3atk10SoundActor14StartSoundImplEPNS0_11SoundHandleEjPKcPKNS0_14SoundStartable9StartInfoEPKNS0_6detail10BasicSound11AmbientInfoEPKNS1_13SetupSoundArgE
SoundStartable::StartResult SoundActor::StartSoundImpl(SoundHandle* handle, u32 id, const char* archiveName, const StartInfo* info, const detail::BasicSound::AmbientInfo* ambientInfo, const SetupSoundArg* arg) {
    if (!isInitialized) { return StartResult(StartResult::ErrorNotInitialized); } return archivePlayer->SetupSoundImpl(handle, id, ambientInfo, this, arg->isHold, archiveName, info);
}
// 0x10e22a0 _ZN2nn3atk10SoundActor10SetupSoundEPNS0_11SoundHandleEjbPKcPKNS0_14SoundStartable9StartInfoE
SoundStartable::StartResult SoundActor::SetupSound(SoundHandle* handle, u32 id, bool isHold, const char* archiveName, const StartInfo* info) {
    SetupSoundArg arg = { isHold }; if (archiveName != nullptr) { return StartSoundImpl(handle, id, archiveName, info, &arg); } return StartSoundImpl(handle, id, info, &arg);
}
} }
