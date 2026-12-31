// nn::atk::detail::BasicSound: what all sounds have in common. The names follow older sound libraries of the same family.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_BasicSoundCommand.h"
#include "sdk/atk_SoundActor.h"
namespace nn { namespace atk { namespace detail {
using namespace driver;
extern u32 g_InstanceId;                                                   // read over 0x1c94208
namespace { template <class T> inline T Max(T a, T b) { return a > b ? a : b; } inline void ClearSends(float* p, int n) { for (int i = 0; i < n; i++) { p[i] = 0.0f; } } inline float ClampZero(float v) { return v < 0.0f ? 0.0f : v; } }
// 0x10e9480 _ZN2nn3atk6detail10BasicSoundC2Ev
BasicSound::BasicSound() : state(State_None), startTick(0), outputBusMix(nullptr), userParam(nullptr), userParamSize(0), soundStopCallback(nullptr) {}
// OPEN 0x10e9540 _ZN2nn3atk6detail10BasicSound10InitializeEPv: the order of the stores
bool BasicSound::Initialize(void* receiver) {
    instanceId = g_InstanceId++; handle = nullptr; muteState = 0; archive = nullptr; pausingCounter = 0; id = 0xffffffff; playerState = PlayerState_Init; externalSoundPlayer = nullptr; isPlayerAvailable = false; ambientInfo.arg = nullptr; temporaryGeneralHandle = nullptr; playingCounter = 0; isPauseRequested = false; ambientInfo.argSize = 0; isPlaying = false; pauseMode = 0; isFadeOut = false; ambientInfo.argUpdateCallback = nullptr; ambientInfo.paramUpdateCallback = nullptr; pauseState = 0; ambientInfo.argAllocatorCallback = nullptr; soundPlayer = nullptr; playerHeap = nullptr; autoStopCounter = 0; isAutoStop = false; soundActor = nullptr; isStarted = false; fadeVolume.InitValue(1.0f); pauseFadeVolume.InitValue(1.0f); output.surroundPan = 0.0f; lpfFrequency = 0.0f; mainSend = 0.0f; output.pan = 0.0f; volume.InitValue(1.0f); pan = 0.0f; initialVolume = 1.0f; pitch = 1.0f; mixMode = 0; surroundPan = 0.0f; biquadType = -1; muteFadeVolume.InitValue(1.0f); outputLine = 1; output.volume = 1.0f; output.mixMode = 0; ClearSends(output.sends, 4); biquadValue = 0.0f; ClearSends(fxSend, 3);
    if (outputBusMix != nullptr) { outputBusMix->Reset(); }
    ambientParam.Reset(); actorParam.Reset();
    if (userParamSize != 0) { memset(userParam, 0, userParamSize); }
    BasicSoundPlayer* player = &GetPlayer(); DriverCommand& commands = DriverCommand::GetInstance(); PlayerInitializeCommand* command = commands.AllocateCommand<PlayerInitializeCommand>();
    command->id = CommandId_PlayerInitialize; command->player = player; command->receiver = receiver; command->availableFlag = &isPlayerAvailable; commands.PushCommand(command);
    os::ClearEvent(&player->event); OutputReceiver* p = static_cast<OutputReceiver*>(receiver); p->AddReference(1); outputReceiver = p; state = State_Initialized; return true;
}
// 0x10e96e0 _ZN2nn3atk6detail10BasicSound11SetPriorityEii
void BasicSound::SetPriority(int p, int ambientPriority) { priority = p; ambientParam.priority = ambientPriority; }
// 0x10e96f0 _ZN2nn3atk6detail10BasicSound8FinalizeEv
void BasicSound::Finalize() {
    if (state != State_Initialized) { return; }
    id = 0xffffffff; if (IsAttachedHandle()) { DetachHandle(); } if (IsAttachedTemporaryGeneralHandle()) { DetachTemporaryGeneralHandle(); } if (IsAttachedTemporaryHandle()) { DetachTemporaryHandle(); }
    if (soundPlayer != nullptr) { soundPlayer->RemoveSound(this); } if (externalSoundPlayer != nullptr) { externalSoundPlayer->RemoveSound(this); }
    if (ambientInfo.argAllocatorCallback != nullptr) { ambientInfo.argAllocatorCallback->FreeAmbientArg(ambientInfo.arg, this); ambientInfo.arg = nullptr; }
    if (isPlaying) { DriverCommand& commands = DriverCommand::GetInstance(); PlayerFlagCommand* command = commands.AllocateCommand<PlayerFlagCommand>(); command->id = CommandId_PlayerStop; command->player = &GetPlayer(); command->flag = isFadeOut; commands.PushCommand(command); isPlaying = false; }
    isPlayerAvailable = false; playerState = PlayerState_Stopped;
    { DriverCommand& commands = DriverCommand::GetInstance(); PlayerStartCommand* command = commands.AllocateCommand<PlayerStartCommand>(); command->id = CommandId_PlayerFinalize; command->player = &GetPlayer(); commands.PushCommand(command); }
    outputReceiver = nullptr; if (soundStopCallback != nullptr) { soundStopCallback(); soundStopCallback = nullptr; }
    isFadeOut = false; state = State_Finalized;
}
// 0x10e9860 _ZN2nn3atk6detail10BasicSound5SetIdEj
void BasicSound::SetId(u32 value) { id = value; }
// 0x10e9870 _ZNK2nn3atk6detail10BasicSound16IsAttachedHandleEv
bool BasicSound::IsAttachedHandle() const { return handle != nullptr; }
// 0x10e9880 _ZN2nn3atk6detail10BasicSound12DetachHandleEv
void BasicSound::DetachHandle() { handle->DetachSound(); }
// 0x10e9890 _ZNK2nn3atk6detail10BasicSound32IsAttachedTemporaryGeneralHandleEv
bool BasicSound::IsAttachedTemporaryGeneralHandle() const { return temporaryGeneralHandle != nullptr; }
// 0x10e98a0 _ZN2nn3atk6detail10BasicSound28DetachTemporaryGeneralHandleEv
void BasicSound::DetachTemporaryGeneralHandle() { temporaryGeneralHandle->DetachSound(); }
// 0x10e98b0 _ZN2nn3atk6detail10BasicSound13StartPreparedEv
void BasicSound::StartPrepared() { isStarted = true; }
// 0x10e98c0 _ZN2nn3atk6detail10BasicSound4StopEi
void BasicSound::Stop(int fadeFrames) {
    if (fadeFrames <= 0 || pauseState == PauseState_Paused) { Finalize(); return; }
    if (!isStarted && !isPlaying) { Finalize(); return; }
    const float f = fadeFrames; const int frames = static_cast<int>(fadeVolume.GetValue() * f); fadeVolume.SetTarget(0.0f, frames); SetPlayerPriority(0);
    isAutoStop = false; isFadeOut = true; pauseState = PauseState_Normal; muteState = 0; isPauseRequested = false; pauseMode = 0;
}
// 0x10e99a0 _ZN2nn3atk6detail10BasicSound17SetPlayerPriorityEi
void BasicSound::SetPlayerPriority(int p) { priority = p; if (soundPlayer != nullptr) { soundPlayer->UpdatePriority(this); } OnUpdatePlayerPriority(); }
// 0x10e99e0 _ZN2nn3atk6detail10BasicSound5PauseEbi
void BasicSound::Pause(bool isPaused, int fadeFrames) { Pause(isPaused, fadeFrames, 0); }
// 0x10e99f0 _ZN2nn3atk6detail10BasicSound5PauseEbii
void BasicSound::Pause(bool isPaused, int fadeFrames, int mode) {
    if (isPaused) {
        switch (pauseState) {
        case PauseState_Normal: case PauseState_Pausing: case PauseState_Unpausing: { int frames = static_cast<int>(fadeFrames * pauseFadeVolume.GetValue()); if (frames <= 0) { frames = 1; } pauseFadeVolume.SetTarget(0.0f, frames); pauseState = PauseState_Pausing; isPauseRequested = false; pauseMode = mode; break; }
        case PauseState_Paused: default: return;
        }
    } else {
        switch (pauseState) {
        case PauseState_Pausing: case PauseState_Paused: case PauseState_Unpausing: { int frames = static_cast<int>(fadeFrames * (1.0f - pauseFadeVolume.GetValue())); if (frames <= 0) { frames = 1; } pauseFadeVolume.SetTarget(1.0f, frames); pauseState = PauseState_Unpausing; isPauseRequested = true; pauseMode = mode; break; }
        case PauseState_Normal: default: return;
        }
    }
}
// 0x10e9af0 _ZNK2nn3atk6detail10BasicSound8IsPausedEv
bool BasicSound::IsPaused() const { return pauseState == PauseState_Pausing || pauseState == PauseState_Paused; }
// 0x10e9b10 _ZN2nn3atk6detail10BasicSound6UpdateEv
void BasicSound::Update() {
    BasicSoundPlayer& player = GetPlayer();
    if (isPlayerAvailable && GetPlayer().isFinished) { Finalize(); return; }
    if (player.p3c) { DriverCommand& commands = DriverCommand::GetInstance(); PlayerCommand* command = commands.AllocateCommand<PlayerCommand>(); command->id = CommandId_PlayerHeapFree; command->player = &GetPlayer(); commands.PushCommand(command); Finalize(); return; }
    if (!IsPrepared()) { return; }
    if (isAutoStop) { if (autoStopCounter == 0) { switch (pauseState) { case PauseState_Normal: case PauseState_Unpausing: Finalize(); return; } } else { autoStopCounter--; } }
    bool isStart = false;
    if (!isPlaying) { if (!isStarted) { return; } if (!IsPrepared()) { return; } isStart = true; playerState = PlayerState_Playing; }
    if (playerState == PlayerState_Playing) { if (playingCounter != -1) { playingCounter++; } if (pauseState != PauseState_Paused) { if (pausingCounter != -1) { pausingCounter++; } } }
    bool isPauseFinished = pauseFadeVolume.IsFinished();
    switch (pauseState) {
    case PauseState_Pausing: pauseFadeVolume.Update(); break;
    case PauseState_Unpausing: pauseFadeVolume.Update();   // and on
    case PauseState_Normal: UpdateMoveValue(); break;
    }
    if (ambientInfo.argUpdateCallback != nullptr) { ambientInfo.argUpdateCallback->UpdateAmbientArg(ambientInfo.arg, this); }
    if (ambientInfo.paramUpdateCallback != nullptr) {
        AmbientParam p;
        if (playingCounter != 0) { p.volume = ambientParam.volume; p.pitch = ambientParam.pitch; p.lpfFrequency = ambientParam.lpfFrequency; p.biquadValue = ambientParam.biquadValue; p.biquadType = ambientParam.biquadType; p.userData = ambientParam.userData; p.priority = ambientParam.priority; p.outputLine = ambientParam.outputLine; p.output = ambientParam.output; } else { p.userData = 0; }
        ambientInfo.paramUpdateCallback->UpdateAmbientParam(ambientInfo.arg, id, &p);
        ambientParam.volume = p.volume; ambientParam.pitch = p.pitch; ambientParam.lpfFrequency = p.lpfFrequency; ambientParam.biquadValue = p.biquadValue; ambientParam.biquadType = p.biquadType; ambientParam.userData = p.userData; ambientParam.priority = p.priority; ambientParam.outputLine = p.outputLine; ambientParam.output = p.output;
    }
    if (soundActor != nullptr) { actorParam = soundActor->param; }
    UpdateParam();
    if (isFadeOut && fadeVolume.IsFinished()) { isFadeOut = false; Finalize(); return; }
    DriverCommand& commands = DriverCommand::GetInstance();
    if (isStart) { PlayerStartCommand* command = commands.AllocateCommand<PlayerStartCommand>(); command->id = CommandId_PlayerStart; command->player = &GetPlayer(); commands.PushCommand(command); isStarted = false; isPlaying = true; }
    if (pauseMode == 1) { isPauseFinished = pauseFadeVolume.IsFinished(); }
    switch (pauseState) {
    case PauseState_Pausing: if (isPauseFinished) { PlayerFlagCommand* command = commands.AllocateCommand<PlayerFlagCommand>(); command->id = CommandId_PlayerPause; command->player = &GetPlayer(); command->flag = true; commands.PushCommand(command); pauseState = PauseState_Paused; } break;
    case PauseState_Unpausing: if (pauseFadeVolume.IsFinished()) { pauseState = PauseState_Normal; } break;
    }
    if (isPauseRequested) { PlayerFlagCommand* command = commands.AllocateCommand<PlayerFlagCommand>(); command->id = CommandId_PlayerPause; command->player = &GetPlayer(); command->flag = false; commands.PushCommand(command); isPauseRequested = false; }
    switch (muteState) { case 1: if (muteFadeVolume.IsFinished()) { muteState = 2; } break; case 3: if (muteFadeVolume.IsFinished()) { muteState = 0; } break; }
}
// OPEN 0x10ea060 _ZN2nn3atk6detail10BasicSound11UpdateParamEv: right size, the order in which the mix values are read
void BasicSound::UpdateParam() {
    OnUpdateParam();
    const float v = CalculateVolume(); float p = pitch; p *= ambientParam.pitch; p *= actorParam.pitch;
    float lpf = lpfFrequency; lpf += ambientParam.lpfFrequency; lpf += soundPlayer->lpfFrequency; lpf += actorParam.lpfFrequency;
    u32 line = outputLine; { const u32 ambientLine = ambientParam.outputLine; if (ambientLine != 0xffffffff) { line = ambientLine; } }
    int biquad; float value;
    if (biquadType != -1) { biquad = biquadType; value = biquadValue; } else if (soundPlayer->biquadType != -1) { biquad = soundPlayer->biquadType; value = soundPlayer->biquadValue; } else if (actorParam.biquadType != -1) { biquad = actorParam.biquadType; value = actorParam.biquadValue; } else { biquad = ambientParam.biquadType; value = ambientParam.biquadValue; }
    ChannelOutputParameter out; out = output; out.pan += pan; out.surroundPan += surroundPan; out.sends[0] += mainSend; out.sends[1] += fxSend[0]; out.sends[2] += fxSend[1]; out.sends[3] += fxSend[2]; out.mixMode = mixMode; out.volume *= actorParam.outputVolume * (soundPlayer->outputVolume * ambientParam.output.volume); out.pan += actorParam.outputPan + ambientParam.output.pan; out.surroundPan += ambientParam.output.surroundPan; out.sends[0] += soundPlayer->mainSend; out.sends[1] += soundPlayer->fxSend[0] + ambientParam.output.fxSend[0]; out.sends[2] += soundPlayer->fxSend[1] + ambientParam.output.fxSend[1]; out.sends[3] += soundPlayer->fxSend[2] + ambientParam.output.fxSend[2]; 
    DriverCommand& commands = DriverCommand::GetInstance();
    { PlayerParamCommand* command = commands.AllocateCommand<PlayerParamCommand>(); command->id = CommandId_PlayerParam; command->player = &GetPlayer(); command->volume = v; command->pitch = p; command->lpfFrequency = lpf; command->biquadType = biquad; command->biquadValue = value; command->outputLine = line; command->output = out; commands.PushCommand(command); }
    if (outputBusMix == nullptr) { return; }
    if (outputBusMix->HasSends()) {
        const BusSends* sends = outputBusMix->GetSends(); const SoundPlayer* base = soundPlayer;
        for (int i = 0; i < sends->count; i++) { const float send = base != nullptr ? base->GetFxSend(i + 4) : 0.0f; PlayerBusSendCommand* command = commands.AllocateCommand<PlayerBusSendCommand>(); command->id = CommandId_PlayerBusSend; command->player = &GetPlayer(); command->bus = i + 4; command->value = send + sends->values[i]; commands.PushCommand(command); }
    }
    if (outputBusMix->IsMixUsed()) {
        const bool isUsed = outputBusMix->IsEnabled();
        { PlayerFlagCommand* command = commands.AllocateCommand<PlayerFlagCommand>(); command->id = CommandId_PlayerBusMixUsed; command->player = &GetPlayer(); command->flag = isUsed; commands.PushCommand(command); }
        if (isUsed) {
            BusMixVolumes volumes; memcpy(&volumes, outputBusMix->GetMixVolumes(), sizeof(volumes));
            { PlayerBusMixCommand* command = commands.AllocateCommand<PlayerBusMixCommand>(); command->id = CommandId_PlayerBusMix; command->player = &GetPlayer(); command->volumes = volumes; commands.PushCommand(command); }
            for (int i = 0; i < outputBusMix->GetMix()->buses.count; i++) { PlayerBusFlagCommand* command = commands.AllocateCommand<PlayerBusFlagCommand>(); command->id = CommandId_PlayerBusMixFlag; command->player = &GetPlayer(); command->bus = i; command->flag = outputBusMix->IsUsed(i); commands.PushCommand(command); }
        }
    }
    if (outputBusMix->HasVolumes()) {
        PlayerFlagCommand* used = commands.AllocateCommand<PlayerFlagCommand>(); used->id = CommandId_PlayerBusVolumeUsed; used->player = &GetPlayer(); used->flag = IsAnyBusVolumeUsed(); commands.PushCommand(used);
        if (used->flag) {
            const float base = initialVolume; const BusVolumes* volumes = outputBusMix->GetVolumes();
            { PlayerBusVolumeCommand* command = commands.AllocateCommand<PlayerBusVolumeCommand>(); command->id = CommandId_PlayerBusVolume; command->player = &GetPlayer(); command->volume = base; commands.PushCommand(command); }
            for (int i = 0; i < volumes->mute.count; i++) { PlayerBusVolumeFlagCommand* command = commands.AllocateCommand<PlayerBusVolumeFlagCommand>(); command->id = CommandId_PlayerBusVolumeFlag; command->player = &GetPlayer(); command->bus = i; command->flag = volumes->mute.flags[i]; commands.PushCommand(command); }
        }
    }
}
// 0x10ea6e0 _ZN2nn3atk6detail10BasicSound15UpdateMoveValueEv
void BasicSound::UpdateMoveValue() { fadeVolume.Update(); muteFadeVolume.Update(); volume.Update(); }
inline bool BasicSound::IsAnyBusVolumeUsed() const {
    if (outputBusMix != nullptr && outputBusMix->HasVolumes()) { for (int i = 0; i < outputReceiver->GetBusCount(); i++) { const BusVolumes* volumes = outputBusMix->GetVolumes(); if (i < volumes->mute.count && volumes->mute.flags[i]) { return true; } } }
    return false;
}
// 0x10ea750 _ZN2nn3atk6detail10BasicSound15CalculateVolumeEv
float BasicSound::CalculateVolume() {
    if (muteState == 2) { return 0.0f; }
    float v = IsAnyBusVolumeUsed() ? 1.0f : initialVolume; v *= soundPlayer->volume; v *= volume.GetValue(); v *= fadeVolume.GetValue(); v *= pauseFadeVolume.GetValue(); v *= muteFadeVolume.GetValue(); v *= ambientParam.volume; v *= actorParam.volume; return v;
}
// 0x10ea910 _ZN2nn3atk6detail10BasicSound17AttachSoundPlayerEPNS0_11SoundPlayerE
void BasicSound::AttachSoundPlayer(SoundPlayer* p) { soundPlayer = p; }
// 0x10ea920 _ZN2nn3atk6detail10BasicSound17DetachSoundPlayerEPNS0_11SoundPlayerE
void BasicSound::DetachSoundPlayer(SoundPlayer*) { soundPlayer = nullptr; }
// 0x10ea930 _ZN2nn3atk6detail10BasicSound16AttachSoundActorEPNS0_10SoundActorE
void BasicSound::AttachSoundActor(SoundActor* p) { soundActor = p; }
// 0x10ea940 _ZN2nn3atk6detail10BasicSound16DetachSoundActorEPNS0_10SoundActorE
void BasicSound::DetachSoundActor(SoundActor*) { soundActor = nullptr; }
// 0x10ea950 _ZN2nn3atk6detail10BasicSound25AttachExternalSoundPlayerEPNS1_19ExternalSoundPlayerE
void BasicSound::AttachExternalSoundPlayer(ExternalSoundPlayer* p) { externalSoundPlayer = p; }
// 0x10ea960 _ZN2nn3atk6detail10BasicSound25DetachExternalSoundPlayerEPNS1_19ExternalSoundPlayerE
void BasicSound::DetachExternalSoundPlayer(ExternalSoundPlayer*) { externalSoundPlayer = nullptr; }
// 0x10ea970 _ZNK2nn3atk6detail10BasicSound22GetRemainingFadeFramesEv
int BasicSound::GetRemainingFadeFrames() const { return fadeVolume.GetRemainingTime(); }
// 0x10ea980 _ZN2nn3atk6detail10BasicSound16SetInitialVolumeEf
void BasicSound::SetInitialVolume(float value) { initialVolume = ClampZero(value); }
// 0x10ea990 _ZN2nn3atk6detail10BasicSound9SetVolumeEfi
void BasicSound::SetVolume(float value, int frames) { volume.SetTarget(ClampZero(value), frames); }
// 0x10ea9f0 _ZN2nn3atk6detail10BasicSound8SetPitchEf
void BasicSound::SetPitch(float value) { pitch = value; }
// 0x10eaa00 _ZN2nn3atk6detail10BasicSound15SetLpfFrequencyEf
void BasicSound::SetLpfFrequency(float value) { lpfFrequency = value; }
// 0x10eaa10 _ZN2nn3atk6detail10BasicSound23SetOutputLineFromPlayerEv
void BasicSound::SetOutputLineFromPlayer() { outputLine = soundPlayer->outputLine; }
// 0x10eaa20 _ZN2nn3atk6detail10BasicSound14SetSurroundPanEf
void BasicSound::SetSurroundPan(float value) { surroundPan = value; }
// 0x10eaa30 _ZN2nn3atk6detail10BasicSound11SetMainSendEf
void BasicSound::SetMainSend(float value) { mainSend = value; }
// 0x10eaa40 _ZN2nn3atk6detail10BasicSound9SetFxSendEif
void BasicSound::SetFxSend(int bus, float value) { fxSend[bus] = value; }
// 0x10eaa50 _ZN2nn3atk6detail10BasicSound21SetOutputBusMixBufferEiPNS0_12OutputBusMixES4_
void BasicSound::SetOutputBusMixBuffer(int index, OutputBusMix* first, OutputBusMix* second) { (&outputBusMix)[static_cast<u32>(index)] = first; GetPlayer().param.outputBusMix = second; }
// 0x10eaa90 _ZN2nn3atk6detail10BasicSound10SetPanModeEi
void BasicSound::SetPanMode(int mode) { DriverCommand& commands = DriverCommand::GetInstance(); PlayerPanCommand* command = commands.AllocateCommand<PlayerPanCommand>(); command->id = CommandId_PlayerPanMode; command->player = &GetPlayer(); command->mode = mode; commands.PushCommand(command); }
// 0x10eab00 _ZN2nn3atk6detail10BasicSound11SetPanCurveEi
void BasicSound::SetPanCurve(int curve) { DriverCommand& commands = DriverCommand::GetInstance(); PlayerPanCommand* command = commands.AllocateCommand<PlayerPanCommand>(); command->id = CommandId_PlayerPanCurve; command->player = &GetPlayer(); command->curve = curve; commands.PushCommand(command); }
// 0x10eab70 _ZN2nn3atk6detail10BasicSound14SetAmbientInfoERKNS2_11AmbientInfoE
void BasicSound::SetAmbientInfo(const AmbientInfo& info) { void* arg = info.argAllocatorCallback->AllocAmbientArg(info.argSize); if (arg == nullptr) { return; } memcpy(arg, info.arg, info.argSize); ambientInfo = info; ambientInfo.arg = arg; }
// 0x10eabe0 _ZN2nn3atk6detail10BasicSound18GetAmbientPriorityERKNS2_11AmbientInfoEj
int BasicSound::GetAmbientPriority(const AmbientInfo& info, u32 id) { if (info.paramUpdateCallback == nullptr) { return 0; } return info.paramUpdateCallback->GetAmbientPriority(info.arg, id); }
// 0x10eac10 _ZN2nn3atk6detail10BasicSound12SetStartTickERKm
void BasicSound::SetStartTick(const u64& tick) { startTick = tick; }
// 0x10eac20 _ZN2nn3atk6detail10BasicSound15SetSoundArchiveEPKNS0_12SoundArchiveE
void BasicSound::SetSoundArchive(const SoundArchive* p) { archive = p; }
// OPEN 0x10eac50 _ZN2nn3atk6detail10BasicSoundD0Ev: the game stops with the word e7ffdefe, our compiler with brk 1; 253 such functions in the game, none can match
// 0x10eac60 _ZN2nn3atk6detail10BasicSound13OnUpdateParamEv
void BasicSound::OnUpdateParam() {}
} } }
