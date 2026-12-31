// nn::atk::detail::driver::Channel: one sounding note, and the manager of all of them. The names are guesses, after the functions' work.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Channel.h"
namespace nn { namespace atk { namespace detail {
class SoundSystemLog { public: static SoundSystemLog& GetInstance(); void ReportChannelShortage(int, int, int); };   // 0x10e3cd0, 0x110b1e0
extern const float MinimumDecibel;                                         // 0x1707824
namespace driver {
// 0x110b2b0 _ZN2nn3atk6detail6driver7ChannelC2Ev
Channel::Channel() : isPaused(false), isActive(false), isAllocated(false), outputBusMix(nullptr), voice(nullptr) { disposer.channel = this; DisposeCallbackManager::GetInstance().Register(&disposer); }
// 0x110b440 _ZN2nn3atk6detail6driver7Channel10InitializeEPFvPS3_NS3_14CallbackStatusEPvES6_
void Channel::Initialize(Callback function, void* argument) {
    next = nullptr; callback = function; callbackArgument = argument;
    isPaused = false; isAutoSweep = true; isPriorityFixed = false; isNoteOffIgnored = false; length = 0;
    isLoop = false; originalLoopStart = 0; loopStart = 0;
    key = 60; originalKey = 60; initialPan = 0.0f; initialSurroundPan = 0.0f; tune = 1.0f; cent = 0.0f; centPitch = 1.0f;
    userVolume = 1.0f; userPitchRatio = 1.0f; userPitch = 0.0f; userLpfFrequency = 0.0f; biquadType = 0; biquadValue = 0.0f; outputLine = 1;
    output.volume = 1.0f; output.mixMode = 0; output.pan = 0.0f; output.surroundPan = 0.0f; output.sends[0] = 0.0f; output.sends[1] = 0.0f; output.sends[2] = 0.0f; output.sends[3] = 0.0f;
    if (outputBusMix != nullptr) outputBusMix->Reset();
    silence.Initialize(255);
    sweepPitch = 0.0f; sweepCounter = 0; sweepLength = 0;
    envelope.Reset(MinimumDecibel); isReleaseRequested = false; isUpdated = false;
    for (int i = 0; i < LfoCount; ++i) { lfo[i].parameter.Initialize(); lfoTarget[i] = LfoTarget_Invalid; }
    panMode = 0; panCurve = 0; keyGroup = 0;
    switch (HardwareManager::GetInstance().GetInterpolation()) { case 0: interpolation = 2; break; case 1: interpolation = 1; break; default: interpolation = 0; break; }
    initialVolume = 1.0f; instrumentVolume = 1.0f;
}
inline void Channel::Stop() { if (voice == nullptr) return; voice->Stop(); voice->Free(); voice = nullptr; isPaused = false; isActive = false; }
// 0x110b590 _ZN2nn3atk6detail6driver7Channel6UpdateEb
void Channel::Update(bool isPeriodic) {
    if (!isActive) return;
    if (isPaused) isPeriodic = false;
    silence.Update();
    float volume = 1.0f; volume *= instrumentVolume * instrumentVolume; volume *= initialVolume; volume *= userVolume; volume *= silence.GetValue(); volume *= 1.0f / 255.0f;
    if (envelope.GetStatus() == CurveAdshr::Status_Release && envelope.GetValue() < -90.4f) { Stop(); return; }
    float newCent = static_cast<float>(key - originalKey); newCent += userPitch; newCent += GetSweepValue();
    for (int i = 0; i < LfoCount; ++i) if (lfoTarget[i] == LfoTarget_Pitch) newCent += lfo[i].GetValue();
    float pitch;
    if (newCent == cent) pitch = centPitch;
    else { pitch = CalculatePitchRatio(static_cast<int>(newCent * 256)); cent = newCent; centPitch = pitch; }
    pitch = pitch * tune * userPitchRatio;
    ChannelOutputParameter parameter = output; parameter.pan += initialPan;
    for (int i = 0; i < LfoCount; ++i) if (lfoTarget[i] == LfoTarget_Pan) parameter.pan += lfo[i].GetValue();
    parameter.surroundPan += initialSurroundPan;
    if (isPeriodic) {
        if (isAutoSweep) UpdateSweep(5);
        for (int i = 0; i < LfoCount; ++i) if (lfoTarget[i] != LfoTarget_Invalid) lfo[i].Update(5);
        envelope.Update(5);
        if (isReleaseRequested) { Release(); isReleaseRequested = false; }
    }
    float lpf = 1.0f; lpf += userLpfFrequency;
    volume *= CalculateVolumeRatio(envelope.GetValue());
    for (int i = 0; i < LfoCount; ++i) if (lfoTarget[i] == LfoTarget_Volume) volume *= CalculateVolumeRatio(lfo[i].GetValue() * 6.0f);
    if (voice != nullptr) {
        voice->SetVolume(volume); voice->SetPitch(pitch); voice->SetPanMode(panMode); voice->SetPanCurve(panCurve); voice->SetLpfFrequency(lpf);
        voice->SetBiquadFilter(biquadType, biquadValue); voice->SetOutputLine(outputLine); voice->SetOutputParameter(parameter);
        if (outputBusMix != nullptr) voice->SetOutputBusMix(outputBusMix);
    }
    isUpdated = true;
}
// 0x110bb10 _ZN2nn3atk6detail6driver7Channel11UpdateSweepEi
void Channel::UpdateSweep(int count) { sweepCounter += count; if (sweepCounter > sweepLength) { sweepCounter = sweepLength; } }
// 0x110bc40 _ZN2nn3atk6detail6driver7Channel16AppendWaveBufferERKNS1_8WaveInfoElb
void Channel::AppendWaveBuffer(const WaveInfo& info, s64 offset, bool isContextUsed) {
    isLoop = info.isLoop; loopStart = info.loopStart; originalLoopStart = info.originalLoopStart;
    if (offset > 0 && info.format == SampleFormat_DspAdpcm) offset = static_cast<size_t>(offset) / 14 * 14;
    const int channelCount = voice->GetChannelCount();
    for (int i = 0; i < channelCount; ++i) {
        const WaveInfo::ChannelData& data = info.channel[i]; const void* address = data.address; AdpcmContext& start = context[i].context; AdpcmContext& loop = loopContext[i].context;
        if (info.format == SampleFormat_DspAdpcm) {
            AdpcmParameter parameter;
            for (int j = 0; j < 8; ++j) { u16 first = data.parameter.coefficients[j].first, second = data.parameter.coefficients[j].second; parameter.coefficients[j].first = first; parameter.coefficients[j].second = second; }
            if (offset == 0) { start.scale = data.context.scale; start.history[0] = data.context.history[0]; start.history[1] = data.context.history[1]; }
            else if (isContextUsed) { start.scale = 0; start.history[0] = 0; start.history[1] = 0; }
            else { start.scale = data.context.scale; start.history[0] = data.context.history[0]; start.history[1] = data.context.history[1]; MultiVoiceBase::CalculateOffsetContext(&start, parameter, offset, address); }
            if (info.isLoop) { loop.scale = data.loopContext.scale; loop.history[0] = data.loopContext.history[0]; loop.history[1] = data.loopContext.history[1]; }
            voice->SetAdpcmParameter(i, parameter);
        }
        WaveBuffer& first = waveBuffer[i][0];
        first.address = address; first.size = data.size; first.offset = offset; first.sampleCount = info.loopEnd; first.isLoop = false; first.context = info.format == SampleFormat_DspAdpcm ? &start : nullptr;
        if (info.isLoop) {
            WaveBuffer& second = waveBuffer[i][1];
            second.address = address; second.size = data.size; second.offset = loopStart; second.sampleCount = info.loopEnd; second.isLoop = true; second.context = info.format == SampleFormat_DspAdpcm ? &loop : nullptr;
            voice->AppendWaveBuffer(i, &first, false); voice->AppendWaveBuffer(i, &second, true);
        } else voice->AppendWaveBuffer(i, &first, true);
    }
}
// 0x110bed0 _ZN2nn3atk6detail6driver7Channel7NoteOffEv
void Channel::NoteOff() {
    if (isNoteOffIgnored) return;
    if (isUpdated) Release(); else isReleaseRequested = true;
}
// OPEN 0x110bfc0 _ZN2nn3atk6detail6driver7Channel13VoiceCallbackEPNS2_14MultiVoiceBaseENS4_14CallbackStatusEPv: the game has a jump table, we compare
void Channel::VoiceCallback(MultiVoiceBase* voice, MultiVoiceBase::CallbackStatus status, void* argument) {
    Channel* channel = static_cast<Channel*>(argument);
    CallbackStatus result;
    switch (status) {
    case MultiVoiceBase::CallbackStatus_FinishWave: voice->Free(); result = CallbackStatus_Finish; break;
    case MultiVoiceBase::CallbackStatus_Cancel: voice->Free(); result = CallbackStatus_Cancel; break;
    case MultiVoiceBase::CallbackStatus_DropVoice: result = CallbackStatus_Drop; break;
    case MultiVoiceBase::CallbackStatus_DropRenderer: result = CallbackStatus_Drop; break;
    default: result = CallbackStatus_Finish; break;
    }
    channel->CallCallback(result);
    channel->voice = nullptr; channel->isPaused = false; channel->isActive = false; channel->isAllocated = false;
}
// 0x110c060 _ZN2nn3atk6detail6driver7Channel12CallCallbackENS3_14CallbackStatusE
void Channel::CallCallback(CallbackStatus status) { if (callback == nullptr) return; callback(this, status, callbackArgument); callback = nullptr; callbackArgument = nullptr; }
// 0x110c090 _ZN2nn3atk6detail6driver7Channel5AllocEiiPFvPS3_NS3_14CallbackStatusEPvES6_
Channel* Channel::Alloc(int channelCount, int priority, Callback function, void* argument) {
    Channel* channel = ChannelManager::GetInstance().Alloc();
    if (channel == nullptr) { SoundSystemLog::GetInstance().ReportChannelShortage(0, 0, 0); return nullptr; }
    channel->isAllocated = true;
    MultiVoiceBase* voice = MultiVoiceManager::GetInstance().Alloc(channelCount, priority, VoiceCallback, channel);
    if (voice == nullptr) { ChannelManager::GetInstance().Free(channel); return nullptr; }
    channel->voice = voice; channel->Initialize(function, argument); return channel;
}
// 0x110c150 _ZN2nn3atk6detail6driver7Channel4FreeEv
void Channel::Free() { ChannelManager::GetInstance().Free(this); }
// 0x110c190 _ZN2nn3atk6detail6driver7Channel8Disposer14InvalidateDataEPKvS6_
void Channel::Disposer::InvalidateData(const void* begin, const void* end) {
    if (channel->voice == nullptr) return;
    bool isUsed = false; const int count = channel->voice->GetChannelCount();
    for (int i = 0; i < count; ++i) for (int j = 0; j < 2; ++j) {
        const WaveBuffer& buffer = channel->waveBuffer[i][j];
        if (buffer.status == WaveBuffer::Status_Done) continue;
        const void* last = static_cast<const char*>(buffer.address) + GetByteBySample(buffer.sampleCount, channel->voice->GetFormat());
        if (last >= begin && buffer.address <= end) { isUsed = true; break; }
    }
    if (!isUsed) return;
    channel->CallCallback(CallbackStatus_Cancel); channel->Stop(); Channel* freed = channel; ChannelManager::GetInstance().Free(freed);
}
} } } }
