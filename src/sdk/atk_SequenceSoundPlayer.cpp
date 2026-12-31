// nn::atk::detail::driver::SequenceSoundPlayer and SequenceSoundLoader: play a compiled sequence, and load its files on the thread for tasks. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SequenceSoundPlayer.h"
#include "sdk/atk_BasicSound.h"
namespace nn { namespace atk { namespace detail { namespace driver {
volatile s16 SequenceSoundPlayer::globalVariables[VariableCount]; int SequenceSoundPlayer::maxSkipTickCount = 32;   // the number is a guess
// 0x10f3b40 _ZN2nn3atk6detail6driver19SequenceSoundPlayer25InitializeGlobalVariablesEv
void SequenceSoundPlayer::InitializeGlobalVariables() { for (int i = 0; i < VariableCount; i++) { globalVariables[i] = -1; } }
// OPEN 0x10f3b90 _ZN2nn3atk6detail6driver19SequenceSoundPlayerC2Ev: the first zero store of the initializers is scheduled two words earlier in the game
SequenceSoundPlayer::SequenceSoundPlayer() : isReleasePriorityFix(false), panRange(1.0f), tempoRatio(1.0f), tickFraction(0.0f), skipTimeCounter(0.0f), delayCount(0), userProcedure(nullptr), userProcedureArgument(nullptr), tickCounter(0), isInitialized(false), isRegistered(false), loaderManager(nullptr), loader(nullptr) {
    for (int i = 0; i < VariableCount; i++) { localVariables[i] = -1; }
    for (int i = 0; i < TrackCount; i++) { tracks[i] = nullptr; }
}
// 0x10f3d00 _ZN2nn3atk6detail6driver19SequenceSoundPlayerD2Ev
SequenceSoundPlayer::~SequenceSoundPlayer() { SequenceSoundPlayer::Finalize(); }
// OPEN 0x10f3f60 _ZN2nn3atk6detail6driver19SequenceSoundPlayer10InitializeEPv: 8 words, order of the constant stores
void SequenceSoundPlayer::Initialize(void* receiver) {
    BasicSoundPlayer::Initialize(receiver);
    isStarted = false; isPaused = false; isReleasePriorityFix = false; SetActive(false);
    panRange = 1.0f; delayCount = 0; skipTimeCounter = 0.0f; tickCounter = 0; parserParam.tempo = DefaultTempo; tickFraction = 0.0f; parserParam.timebase = DefaultTimebase; updateType = 0; userProcedureArgument = nullptr; parserParam.volume.Initialize(127); parserParam.callback = nullptr; tempoRatio = 1.0f; skipTickCounter = 0; parserParam.priority = DefaultPriority; userProcedure = nullptr;
    for (int i = 0; i < VariableCount; i++) { localVariables[i] = -1; }
    for (int i = 0; i < TrackCount; i++) { tracks[i] = nullptr; }
    isRegistered = false; isInitialized = true;
}
// 0x10f4050 _ZN2nn3atk6detail6driver19SequenceSoundPlayer8FinalizeEv
void SequenceSoundPlayer::Finalize() {
    isFinished = true; FinishPlayer();
    if (isActive) { DisposeCallbackManager::GetInstance().Unregister(this); SetActive(false); }
    for (int i = 0; i < BankCount; i++) { banks[i].Finalize(); waveArchives[i].Finalize(); }
    if (isInitialized) { FreePlayerHeap(); isInitialized = false; }
    if (loader != nullptr) loader->Finalize();
    if (loader != nullptr) { loaderManager->Free(loader); loader = nullptr; }
}
// 0x10f4180 _ZN2nn3atk6detail6driver19SequenceSoundPlayer12FinishPlayerEv
void SequenceSoundPlayer::FinishPlayer() {
    if (isRegistered) { SoundThread::GetInstance().UnregisterPlayerCallback(this); isRegistered = false; }
    if (isStarted) isStarted = false;
    for (int i = 0; i < TrackCount; i++) { CloseTrack(i); }
}
// 0x10f4400 _ZN2nn3atk6detail6driver19SequenceSoundPlayer5SetupERKNS3_8SetupArgE
void SequenceSoundPlayer::Setup(const SetupArg& arg) {
    parserParam.callback = arg.callback;
    int count = 0; for (u32 flags = arg.trackFlags; flags != 0; flags >>= 1) { if (flags & 1) count++; }
    if (count > arg.trackAllocator->GetAllocatableTrackCount()) { Finalize(); return; }
    int trackNo = 0; for (u32 flags = arg.trackFlags; flags != 0; trackNo++, flags >>= 1) { if (flags & 1) { SequenceTrack* track = arg.trackAllocator->AllocTrack(this); SetPlayerTrack(trackNo, track); } }
    trackAllocator = arg.trackAllocator;
}
// 0x10f44e0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer14GetPlayerTrackEi
SequenceTrack* SequenceSoundPlayer::GetPlayerTrack(int trackNo) { if (trackNo > TrackCount - 1) return nullptr; return tracks[trackNo]; }
// 0x10f4500 _ZN2nn3atk6detail6driver19SequenceSoundPlayer5StartEv
void SequenceSoundPlayer::Start() { isStarted = true; }
// 0x10f4510 _ZN2nn3atk6detail6driver19SequenceSoundPlayer4StopEv
void SequenceSoundPlayer::Stop() { FinishPlayer(); }
// 0x10f4520 _ZN2nn3atk6detail6driver19SequenceSoundPlayer5PauseEb
void SequenceSoundPlayer::Pause(bool b) { isPaused = b; for (int i = 0; i < TrackCount; i++) { SequenceTrack* track = tracks[i]; if (track != nullptr) track->PauseAllChannels(b); } }
// 0x10f4650 _ZN2nn3atk6detail6driver19SequenceSoundPlayer4SkipENS3_15StartOffsetTypeEi
void SequenceSoundPlayer::Skip(StartOffsetType type, int offset) {
    if (!isActive) return;
    switch (type) { case StartOffsetType_Tick: skipTickCounter += offset; break; case StartOffsetType_Millisecond: skipTimeCounter += offset; break; }
}
// 0x10f4690 _ZN2nn3atk6detail6driver19SequenceSoundPlayer13SetTempoRatioEf
void SequenceSoundPlayer::SetTempoRatio(float value) { tempoRatio = value; }
// 0x10f46a0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer18SetChannelPriorityEi
void SequenceSoundPlayer::SetChannelPriority(int value) { parserParam.priority = value; }
// 0x10f46b0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer21SetReleasePriorityFixEb
void SequenceSoundPlayer::SetReleasePriorityFix(bool value) { isReleasePriorityFix = value; }
// 0x10f46c0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer16SetUserProcedureEPFvtPNS1_30SequenceUserProcedureParameterEPvES6_
void SequenceSoundPlayer::SetUserProcedure(SequenceUserProcedure procedure, void* argument) { userProcedure = procedure; userProcedureArgument = argument; }
// 0x10f46d0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer17CallUserProcedureEtPNS2_13SequenceTrackE
void SequenceSoundPlayer::CallUserProcedure(u16 id, SequenceTrack* track) {
    if (userProcedure == nullptr) return;
    SequenceTrack::ParserTrackParam& trackParam = track->GetParameter(); SequenceUserProcedureParameter parameter; parameter.localVariables = localVariables; parameter.globalVariables = globalVariables; parameter.trackVariables = track->GetVariable(0); parameter.compareFlag = trackParam.isCompared;
    userProcedure(id, &parameter, userProcedureArgument); trackParam.isCompared = parameter.compareFlag;
}
// 0x10f4750 _ZN2nn3atk6detail6driver19SequenceSoundPlayer11GetVariableEi
volatile s16* SequenceSoundPlayer::GetVariable(int index) { if (index < VariableCount) { return &localVariables[index]; } else if (index < VariableCount * 2) { return &globalVariables[index - VariableCount]; } else { return nullptr; } }
// 0x10f4790 _ZN2nn3atk6detail6driver19SequenceSoundPlayer16SetLocalVariableEis
void SequenceSoundPlayer::SetLocalVariable(int index, s16 value) { localVariables[index] = value; }
// 0x10f47a0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer17SetGlobalVariableEis
void SequenceSoundPlayer::SetGlobalVariable(int index, s16 value) { globalVariables[index] = value; }
// 0x10f47b0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer12SetTrackMuteEjNS2_12SequenceMuteE
void SequenceSoundPlayer::SetTrackMute(u32 trackFlags, SequenceMute mute) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetMute(mute); }); }
// 0x10f4810 _ZN2nn3atk6detail6driver19SequenceSoundPlayer15SetTrackSilenceEmbi
void SequenceSoundPlayer::SetTrackSilence(unsigned long trackFlags, bool isSilent, int fadeTime) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetSilence(isSilent, fadeTime); }); }
// 0x10f4880 _ZN2nn3atk6detail6driver19SequenceSoundPlayer14SetTrackVolumeEjf
void SequenceSoundPlayer::SetTrackVolume(u32 trackFlags, float value) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetVolume(value); }); }
// 0x10f48c0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer13SetTrackPitchEjf
void SequenceSoundPlayer::SetTrackPitch(u32 trackFlags, float value) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetPitch(value); }); }
// 0x10f4900 _ZN2nn3atk6detail6driver19SequenceSoundPlayer20SetTrackLpfFrequencyEjf
void SequenceSoundPlayer::SetTrackLpfFrequency(u32 trackFlags, float value) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetLpfFrequency(value); }); }
// 0x10f4940 _ZN2nn3atk6detail6driver19SequenceSoundPlayer20SetTrackBiquadFilterEjif
void SequenceSoundPlayer::SetTrackBiquadFilter(u32 trackFlags, int type, float value) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetBiquadFilter(type, value); }); }
// 0x10f49b0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer17SetTrackBankIndexEji
bool SequenceSoundPlayer::SetTrackBankIndex(u32 trackFlags, int index) { if (!banks[index].isInitialized) return false; ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetBankIndex(index); }); return true; }
// 0x10f4a50 _ZN2nn3atk6detail6driver19SequenceSoundPlayer17SetTrackTransposeEja
void SequenceSoundPlayer::SetTrackTranspose(u32 trackFlags, s8 value) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetTranspose(value); }); }
// 0x10f4ab0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer21SetTrackVelocityRangeEjh
void SequenceSoundPlayer::SetTrackVelocityRange(u32 trackFlags, u8 value) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetVelocityRange(value); }); }
// 0x10f4b10 _ZN2nn3atk6detail6driver19SequenceSoundPlayer18SetTrackOutputLineEjj
void SequenceSoundPlayer::SetTrackOutputLine(u32 trackFlags, u32 value) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetOutputLine(value); }); }
// 0x10f4b70 _ZN2nn3atk6detail6driver19SequenceSoundPlayer20ResetTrackOutputLineEj
void SequenceSoundPlayer::ResetTrackOutputLine(u32 trackFlags) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetOutputLine(0xffffffff); }); }
// 0x10f4bd0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer20SetTrackOutputVolumeEjf
void SequenceSoundPlayer::SetTrackOutputVolume(u32 trackFlags, float value) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetOutputVolume(value); }); }
// 0x10f4c10 _ZN2nn3atk6detail6driver19SequenceSoundPlayer18SetTrackChannelMixEjjRKNS0_12MixParameterE
void SequenceSoundPlayer::SetTrackChannelMix(u32 trackFlags, u32 channel, const MixParameter& mix) {
    SetTrackChannelMixValue(trackFlags, channel, 0, mix.front[0]); SetTrackChannelMixValue(trackFlags, channel, 1, mix.front[1]); SetTrackChannelMixValue(trackFlags, channel, 2, mix.rear[0]);
    SetTrackChannelMixValue(trackFlags, channel, 3, mix.rear[1]); SetTrackChannelMixValue(trackFlags, channel, 4, mix.center); SetTrackChannelMixValue(trackFlags, channel, 5, mix.bass);
}
// 0x10f4de0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer11SetTrackPanEjf
void SequenceSoundPlayer::SetTrackPan(u32 trackFlags, float value) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetPan(value); }); }
// 0x10f4e20 _ZN2nn3atk6detail6driver19SequenceSoundPlayer19SetTrackSurroundPanEjf
void SequenceSoundPlayer::SetTrackSurroundPan(u32 trackFlags, float value) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetSurroundPan(value); }); }
// 0x10f4e60 _ZN2nn3atk6detail6driver19SequenceSoundPlayer16SetTrackMainSendEjf
void SequenceSoundPlayer::SetTrackMainSend(u32 trackFlags, float value) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetMainSend(value); }); }
// 0x10f4ea0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer14SetTrackFxSendEjif
void SequenceSoundPlayer::SetTrackFxSend(u32 trackFlags, int bus, float value) {
    for (int i = 0; i < TrackCount && trackFlags != 0; i++, trackFlags >>= 1) { if (trackFlags & 1) { SequenceTrack* track = tracks[i]; if (track != nullptr) track->SetFxSend(bus, value); } }
}
// 0x10f4ee0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer14InvalidateDataEPKvS5_
void SequenceSoundPlayer::InvalidateData(const void* begin, const void* end) {
    if (!isActive) return;
    for (int i = 0; i < TrackCount; i++) { SequenceTrack* track = tracks[i]; if (track == nullptr) continue; const void* base = track->GetBaseAddress(); if (begin <= base && base <= end) { Finalize(); break; } }
    for (int i = 0; i < BankCount; i++) { const void* file = banks[i].header; if (begin <= file && file <= end) { banks[i].Finalize(); } }
}
// 0x10f5170 _ZN2nn3atk6detail6driver19SequenceSoundPlayer22UpdateChannelParameterEv
void SequenceSoundPlayer::UpdateChannelParameter() { for (int i = 0; i < TrackCount; i++) { SequenceTrack* track = tracks[i]; if (track != nullptr) track->UpdateChannelParameter(); } }
// 0x10f5260 _ZN2nn3atk6detail6driver19SequenceSoundPlayer6UpdateEj
void SequenceSoundPlayer::Update(u32 frames) {
    switch (state) {
    case State_Requested: {
        if (loaderManager == nullptr) return;
        SequenceSoundLoader* p = loaderManager->Alloc(); if (p == nullptr) return;
        loader = p; state = State_Loading; loader->Initialize(loadArg);
    }
    case State_Loading: {
        if (!loader->TryLoad()) return;
        if (!loader->loadTask.isSuccess) { isFinished = true; FinishPlayer(); return; }
        PrepareArg arg; const SequenceSoundData& data = loader->loadTask.data; arg.sequenceFile = data.sequenceFile; arg.sequenceOffset = startInfo.sequenceOffset; arg.delayTime = startInfo.delayTime; arg.delayCount = startInfo.delayCount; arg.updateType = startInfo.updateType;
        for (int i = 0; i < BankCount; i++) { arg.bankFiles[i] = data.bankFiles[i]; arg.waveArchiveFiles[i] = data.waveArchiveFiles[i]; arg.isWaveArchiveIndividual[i] = data.isWaveArchiveIndividual[i]; }
        PrepareForPlayer(arg); Skip(startInfo.offsetType, startInfo.offset);
    }
    default: break;
    }
    if (delayCount > 0) { --delayCount; return; }
    if (!isActive || !isStarted) return;
    if (skipTickCounter != 0 || skipTimeCounter > 0.0f) { SkipTick(); } else if (!isPaused) { UpdateTick(frames); }
    UpdateChannelParameter();
}
// 0x10f5670 _ZN2nn3atk6detail6driver19SequenceSoundPlayer16PrepareForPlayerERKNS3_10PrepareArgE
void SequenceSoundPlayer::PrepareForPlayer(const PrepareArg& arg) {
    if (isActive) FinishPlayer();
    SequenceTrack* track = tracks[0]; if (track == nullptr) { Finalize(); return; }
    { const SequenceSoundFileReader reader(arg.sequenceFile); track->SetSequenceData(reader.GetSequenceData(), arg.sequenceOffset); } track->Open();
    for (int i = 0; i < BankCount; i++) { banks[i].Initialize(arg.bankFiles[i]); waveArchives[i].Initialize(arg.waveArchiveFiles[i], arg.isWaveArchiveIndividual[i]); }
    state = State_Ready; delayCount = arg.delayCount != 0 ? arg.delayCount : static_cast<u32>(arg.delayTime) / 5;
    SetActive(true); DisposeCallbackManager::GetInstance().Register(this); isRegistered = true; updateType = arg.updateType;
}
// 0x10f57d0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer8SkipTickEv
void SequenceSoundPlayer::SkipTick() {
    for (int i = 0; i < TrackCount; i++) { SequenceTrack* track = tracks[i]; if (track != nullptr) { track->ReleaseAllChannels(SequenceTrack::PauseReleaseValue); track->FreeAllChannels(); } }
    int count = 0;
    while (skipTickCounter != 0 || skipTimeCounter * CalculateTickPerMillisecond() >= 1.0f) {
        if (count >= maxSkipTickCount) return;
        if (skipTickCounter != 0) { --skipTickCounter; } else { skipTimeCounter -= 1.0f / CalculateTickPerMillisecond(); }
        if (ParseNextTick(false) != 0) { FinishPlayer(); isFinished = true; return; }
        ++count; ++tickCounter;
    }
    skipTimeCounter = 0.0f;
}
// 0x10f5b40 _ZN2nn3atk6detail6driver19SequenceSoundPlayer10UpdateTickEi
void SequenceSoundPlayer::UpdateTick(int frames) {
    float tickPerMillisecond = CalculateTickPerMillisecond(); if (tickPerMillisecond == 0.0f) return;
    u64 rest = static_cast<s64>(frames) * (5 << 16); u64 next = static_cast<u64>(tickFraction * 65536.0f / tickPerMillisecond);
    while (next < rest) {
        rest -= next;
        if (ParseNextTick(true) != 0) { FinishPlayer(); isFinished = true; return; }
        ++tickCounter; tickPerMillisecond = CalculateTickPerMillisecond(); if (tickPerMillisecond == 0.0f) return; next = static_cast<u64>(65536.0f / tickPerMillisecond);
    }
    next -= rest; tickFraction = next * tickPerMillisecond / 65536.0f;
}
// 0x10f5cd0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer6NoteOnEhRKNS2_10NoteOnInfoE
Channel* SequenceSoundPlayer::NoteOn(u8 bankIndex, const NoteOnInfo& info) { return parserParam.callback->NoteOn(this, bankIndex, info); }
// 0x10f5cf0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer7PrepareERKNS3_10PrepareArgE
void SequenceSoundPlayer::Prepare(const PrepareArg& arg) {
    if (isActive) FinishPlayer();
    SequenceTrack* track = tracks[0]; if (track == nullptr) { Finalize(); return; }
    { const SequenceSoundFileReader reader(arg.sequenceFile); track->SetSequenceData(reader.GetSequenceData(), arg.sequenceOffset); } track->Open();
    for (int i = 0; i < BankCount; i++) { banks[i].Initialize(arg.bankFiles[i]); waveArchives[i].Initialize(arg.waveArchiveFiles[i], arg.isWaveArchiveIndividual[i]); }
    state = State_Ready; delayCount = arg.delayCount != 0 ? arg.delayCount : static_cast<u32>(arg.delayTime) / 5;
    SetActive(true); DisposeCallbackManager::GetInstance().Register(this); SoundThread::GetInstance().RegisterPlayerCallback(this); isRegistered = true; updateType = arg.updateType;
}
// 0x10f5e60 _ZN2nn3atk6detail6driver19SequenceSoundPlayer7PrepareERKNS3_9StartInfoERKNS2_20SequenceSoundLoadArgE
void SequenceSoundPlayer::Prepare(const StartInfo& info, const SequenceSoundLoadArg& arg) {
    startInfo = info; loadArg = arg; state = State_Requested; delayCount = 0; SoundThread::GetInstance().RegisterPlayerCallback(this); isRegistered = true;
}
// 0x10f5f10 _ZN2nn3atk6detail6driver19SequenceSoundLoader8LoadInfoC2EPKNS0_12SoundArchiveEPKNS0_16SoundDataManagerEPNS1_8LoadItemESC_PNS2_11SlotManagerE
SequenceSoundLoader::LoadInfo::LoadInfo(const SoundArchive* a, const SoundDataManager* m, LoadItem* s, LoadItem* b, SlotManager* p) : archive(a), manager(m), sequence(s), slots(p) { for (int i = 0; i < 4; i++) { banks[i] = &b[i]; } }
// 0x10f5f30 _ZN2nn3atk6detail6driver19SequenceSoundLoaderD2Ev
SequenceSoundLoader::~SequenceSoundLoader() { loadTask.event.Wait(); freeTask.event.Wait(); }
inline void SequenceSoundLoader::Initialize(const SequenceSoundLoadArg& arg) {
    loadTask.event.Wait(); freeTask.event.Wait();
    loadTask.status = Task::Status_Free; loadTask.data.Reset(); loadTask.isSuccess = false; loadTask.arg = arg; loadTask.slot = nullptr; loadTask.loader = &loader;
    freeTask.status = Task::Status_Free; freeTask.arg = arg; freeTask.slot = nullptr; freeTask.loader = &loader;
}
inline void SequenceSoundLoader::Finalize() { freeTask.slot = loadTask.slot; TaskManager::GetInstance().AppendTask(&freeTask, TaskManager::Priority_Middle); }
inline bool SequenceSoundLoader::TryLoad() {
    if (loadTask.slot == nullptr) { loadTask.slot = loadTask.arg.slots->Alloc(); if (loadTask.slot == nullptr) return false; }
    if (loadTask.status == Task::Status_Done || loadTask.status == Task::Status_Cancel) return true;
    if (loadTask.status == Task::Status_Free) TaskManager::GetInstance().AppendTask(&loadTask, TaskManager::Priority_Middle);
    return false;
}
// 0x10f5f80 _ZN2nn3atk6detail6driver19SequenceSoundLoader7IsInUseEv
bool SequenceSoundLoader::IsInUse() { if (!loadTask.event.TryWait()) return true; if (!freeTask.event.TryWait()) return true; return false; }
// 0x10f5fd0 _ZN2nn3atk6detail6driver19SequenceSoundLoader8LoadTask7ExecuteERNS1_17TaskProfileLoggerE
void SequenceSoundLoader::LoadTask::Execute(TaskProfileLogger&) {
    loader->Initialize(arg.archive);
    if (arg.sequence.address == nullptr) {
        const u32 id = arg.sequence.itemId;
        if (id != 0xffffffff) { if (!loader->LoadData(id, slot, FileManager::LoadFlag_Sequence, 0)) { slot->state = 2; isSuccess = false; return; } arg.sequence.address = loader->GetFile(id); }
    }
    LoadItem waveArchives[4]; bool isIndividual[4] = {};
    for (int i = 0; i < 4; i++) {
        if (arg.banks[i].address == nullptr) {
            const u32 id = arg.banks[i].itemId;
            if (id != 0xffffffff) { if (!loader->LoadData(id, slot, FileManager::LoadFlag_Bank, 0)) { slot->state = 2; isSuccess = false; return; } arg.banks[i].address = loader->GetFile(id); }
        }
        if (arg.banks[i].itemId != 0xffffffff && arg.banks[i].address != nullptr) {
            const WaveArchiveResult result = ReadWaveArchiveFromBank(&waveArchives[i], &isIndividual[i], arg.banks[i].address, *arg.archive, *arg.manager);
            if (result == WaveArchiveResult_PartlyLoaded || result == WaveArchiveResult_NotLoaded) {
                if (!loader->LoadWaveArchiveByBankFile(arg.banks[i].address, slot)) { slot->state = 2; isSuccess = false; return; }
                ReadWaveArchiveFromBank(&waveArchives[i], &isIndividual[i], arg.banks[i].address, *arg.archive, *loader);
            }
        }
    }
    data.sequenceFile = arg.sequence.address;
    for (int i = 0; i < 4; i++) { data.bankFiles[i] = arg.banks[i].address; data.waveArchiveFiles[i] = waveArchives[i].address; data.isWaveArchiveIndividual[i] = isIndividual[i]; }
    slot->state = 2; isSuccess = true;
}
// 0x10f6450 _ZN2nn3atk6detail6driver19SequenceSoundLoader8FreeTask7ExecuteERNS1_17TaskProfileLoggerE
void SequenceSoundLoader::FreeTask::Execute(TaskProfileLogger&) { if (slot != nullptr) { reinterpret_cast<PlayerHeap*>(slot)->Clear(); arg.slots->Free(slot); } loader->Finalize(); }
// 0x10f6490 _ZN2nn3atk6detail6driver19SequenceSoundPlayer15ChannelCallbackEPNS2_7ChannelE
void SequenceSoundPlayer::ChannelCallback(Channel*) {}
// 0x10f64a0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer24OnUpdateFrameSoundThreadEj
void SequenceSoundPlayer::OnUpdateFrameSoundThread(u32 frames) { Update(frames); }
// 0x10f64b0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer42OnUpdateFrameSoundThreadWithAudioFrequencyEj
void SequenceSoundPlayer::OnUpdateFrameSoundThreadWithAudioFrequency(u32 frames) { if (updateType == UpdateType_AudioFrame) Update(frames); }
// 0x10f64c0 _ZN2nn3atk6detail6driver19SequenceSoundPlayer21OnShutdownSoundThreadEv
void SequenceSoundPlayer::OnShutdownSoundThread() { Stop(); }
} } } }
