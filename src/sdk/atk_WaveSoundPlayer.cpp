// nn::atk::detail::driver::WaveSoundPlayer: plays a sound of one wave: loads its files, starts a channel and passes the parameters on. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveSoundPlayer.h"
namespace nn { namespace atk { namespace detail { namespace driver {
// 0x1110920 _ZN2nn3atk6detail6driver15WaveSoundPlayerC2Ev
WaveSoundPlayer::WaveSoundPlayer() : isHeapUsed(false), isRegistered(false), loaderManager(nullptr), loader(nullptr) {}
// 0x1110c90 _ZN2nn3atk6detail6driver15WaveSoundPlayer8FinalizeEv
void WaveSoundPlayer::Finalize() {
    Finish();
    if (isActive) {
        DisposeCallbackManager::GetInstance().Unregister(this);
        if (channel != nullptr) { if (channel->IsActive()) { UpdateChannel(); channel->NoteRelease(); } if (channel != nullptr) { channel->ClearCallback(); channel = nullptr; } }
        SetActive(false);
    }
    if (isHeapUsed) { FreePlayerHeap(); isHeapUsed = false; }
    if (loader != nullptr) loader->Finalize();
    if (loader != nullptr) { loaderManager->Free(loader); loader = nullptr; }
}
// 0x1110ec0 _ZN2nn3atk6detail6driver15WaveSoundPlayer7PrepareERKNS3_9StartInfoERKNS2_16WaveSoundLoadArgE
void WaveSoundPlayer::Prepare(const StartInfo& info, const WaveSoundLoadArg& arg) {
    index = info.index; offsetType = info.offsetType; offset = info.offset;
    delayCount = info.delayCount != 0 ? info.delayCount : static_cast<u32>(info.delayTime) / 5;
    release = info.release; isContextUsed = optionFlags & 2 ? info.isContextUsed : false; loop = info.loop; updateType = info.updateType;
    loadArg = arg; state = State_Requested; SoundThread::GetInstance().RegisterPlayerCallback(this); isRegistered = true;
}
// 0x1110fe0 _ZN2nn3atk6detail6driver15WaveSoundPlayer5PauseEb
void WaveSoundPlayer::Pause(bool b) { isPaused = b; if (channel != nullptr && channel->IsActive() && channel->IsPaused() != b) channel->Pause(b); }
// 0x11110b0 _ZThn192_N2nn3atk6detail6driver15WaveSoundPlayer14InvalidateDataEPKvS5_
void WaveSoundPlayer::InvalidateData(const void* begin, const void* end) { if (isActive && begin <= waveSoundFile && waveSoundFile <= end) Finish(); }
// 0x1111110 _ZN2nn3atk6detail6driver15WaveSoundPlayer6UpdateEv
void WaveSoundPlayer::Update() {
    switch (state) {
    case State_Requested: {
        if (loaderManager == nullptr) return;
        WaveSoundLoader* p = loaderManager->Alloc(); if (p == nullptr) return;
        loader = p; state = State_Loading; loader->Initialize(loadArg);
    }
    case State_Loading: {
        if (!loader->TryLoad()) return;
        if (!loader->loadTask.isSuccess) { Finish(); return; }
        const void* file = loader->loadTask.waveSoundFile; const void* wave = loader->loadTask.waveFile;
        if (isActive) Finish();
        state = State_Ready; waveSoundFile = file; waveFile = wave; waveType = 0; SetActive(true); DisposeCallbackManager::GetInstance().Register(this);
    }
    default: break;
    }
    if (delayCount > 0) { --delayCount; return; }
    if (!isActive || !isStarted) return;
    if (!isPaused) { if (!isChannelStarted) { if (!StartChannel()) { Finish(); return; } } else if (channel == nullptr) { Finish(); return; } }
    UpdateChannel();
}
// 0x11112e0 _ZN2nn3atk6detail6driver15WaveSoundPlayer12StartChannelEv
bool WaveSoundPlayer::StartChannel() {
    WaveInfo info; const u8 p2 = priority; { const WaveFileReader reader(waveFile, waveType); if (!reader.ReadWaveInfo(&info, nullptr)) return false; }
    if (loop.IsLoopEnabled()) info.isLoop = loop.isLoop;
    s64 position = 0;
    switch (offsetType) { case StartOffsetType_Sample: position = offset; break; case StartOffsetType_Millisecond: position = offset * info.sampleRate / 1000; break; default: break; }
    position = static_cast<u32>(position); if (position > static_cast<s64>(info.loopEnd)) return false;
    const int channelPriority = p2 + 64; Channel* p = Channel::Alloc(info.channelCount < 2 ? info.channelCount : 2, channelPriority, ChannelCallback, this); if (p == nullptr) return false;
    { const WaveSoundFileReader file(waveSoundFile); if (!file.ReadWaveSoundInfo(&waveSoundInfo, index)) return false; }
    const int r = optionFlags & 1 ? release : waveSoundInfo.curve.release;
    p->envelope.SetAttack(waveSoundInfo.curve.attack); p->envelope.SetHold(waveSoundInfo.curve.hold); p->envelope.SetDecay(waveSoundInfo.curve.decay); p->envelope.SetSustain(waveSoundInfo.curve.sustain); p->envelope.SetRelease(r);
    p->isPriorityFixed = isPriorityFixed; p->SetPriority(updateType); p->SetOutputReceiver(outputReceiver); p->Start(info, -1, position, isContextUsed);
    channel = p; isChannelStarted = true; return true;
}
// 0x11114b0 _ZN2nn3atk6detail6driver15WaveSoundPlayer13UpdateChannelEv
void WaveSoundPlayer::UpdateChannel() {
    if (channel == nullptr) return;
    const float volume = param.volume; const float pitch = param.pitch * waveSoundInfo.pitch; const float frequency = (waveSoundInfo.lpfFrequency - 64) / 64.0f + param.lpfFrequency;
    int type = waveSoundInfo.biquadType; float value = waveSoundInfo.biquadValue / 127.0f; if (param.biquadType != -1) { type = param.biquadType; value = param.biquadValue; }
    const float pan = (waveSoundInfo.pan < 2 ? waveSoundInfo.pan - 63 : waveSoundInfo.pan - 64) / 63.0f * panRange;
    const float surroundPan = waveSoundInfo.surroundPan <= 63 ? waveSoundInfo.surroundPan / 63.0f : (waveSoundInfo.surroundPan + 1) / 64.0f;
    const float mainSend = waveSoundInfo.mainSend / 127.0f + -1.0f;
    float fxSend[3]; for (int i = 0; i < 3; ++i) fxSend[i] = waveSoundInfo.fxSend[i] / 127.0f;
    ChannelOutputParameter output = param.output; output.pan += pan; output.surroundPan += surroundPan; output.sends[0] += mainSend;
    for (int i = 0; i < 3; ++i) output.sends[i + 1] += fxSend[i];
    channel->SetPanMode(param.panMode); channel->SetPanCurve(param.panCurve); channel->SetUserVolume(volume); channel->SetUserPitchRatio(pitch); channel->SetLfoParameter(lfo); channel->SetUserLpfFrequency(frequency);
    channel->SetBiquadFilter(type, value); channel->SetOutputLine(param.outputLine); channel->SetOutputParameter(output);
    if (param.outputBusMix != nullptr) channel->SetOutputBusMix(param.outputBusMix);
}
} } } }
