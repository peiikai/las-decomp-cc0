// nn::atk: delay, reverb and user effects.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Effect.h"
namespace nn { namespace atk {
using detail::driver::HardwareManager;
namespace {
inline float Clamp(float value, float low, float high) { return value > high ? high : value < low ? low : value; }
template <class T> const T& Clamp(const T& value, const T& low, const T& high) { return value > high ? high : value < low ? low : value; }
inline void SetDefaultChannel(ChannelIndex* index) {
    index[0] = ChannelIndex_FrontLeft; index[1] = ChannelIndex_FrontRight; index[2] = ChannelIndex_RearLeft; index[3] = ChannelIndex_RearRight; index[4] = ChannelIndex_FrontCenter; index[5] = ChannelIndex_Lfe;
}
inline int GetChannelCount(EffectBase::ChannelMode mode) {
    switch (mode) { case EffectBase::ChannelMode_1Ch: return 1; case EffectBase::ChannelMode_2Ch: return 2; case EffectBase::ChannelMode_4Ch: return 4; case EffectBase::ChannelMode_6Ch: return 6; default: NN_UNEXPECTED_DEFAULT; }
}
inline audio::ReverbType::EarlyMode ConvertEarlyMode(EffectReverb::EarlyMode mode) {
    switch (mode) {
    case EffectReverb::Early0: return audio::ReverbType::Early0; case EffectReverb::Early1: return audio::ReverbType::Early1; case EffectReverb::Early2: return audio::ReverbType::Early2;
    case EffectReverb::Early3: return audio::ReverbType::Early3; case EffectReverb::Early4: return audio::ReverbType::Early4;
    default: NN_UNEXPECTED_DEFAULT;
    }
}
inline audio::ReverbType::LateMode ConvertLateMode(EffectReverb::LateMode mode) {
    switch (mode) {
    case EffectReverb::Late0: return audio::ReverbType::Late0; case EffectReverb::Late1: return audio::ReverbType::Late1; case EffectReverb::Late2: return audio::ReverbType::Late2;
    case EffectReverb::Late3: return audio::ReverbType::Late3; case EffectReverb::Late4: return audio::ReverbType::Late4;
    default: NN_UNEXPECTED_DEFAULT;
    }
}
void* AlignUp(void* p, size_t n) { return reinterpret_cast<void*>((reinterpret_cast<size_t>(p) + n - 1) & ~(n - 1)); }
}

// 0x1113350 _ZN2nn3atk9EffectAux9AddEffectEPNS_5audio19AudioRendererConfigEPKNS2_22AudioRendererParameterEPNS0_11OutputMixerE
bool EffectAux::AddEffect(audio::AudioRendererConfig* config, const audio::AudioRendererParameter* parameter, OutputMixer* mixer) {
    if (active) return false;
    const size_t size = audio::GetRequiredBufferSizeForAuxSendReturnBuffer(parameter, frameCount, channelCount);
    void* send = AlignUp(buffer, 64);
    void* back = AlignUp(static_cast<char*>(send) + size, 64);
    samples = static_cast<s32*>(AlignUp(static_cast<char*>(back) + size, 64));
    count = HardwareManager::GetInstance().GetUpdateCount();
    Result result;
    switch (mixer->GetType()) {
    case OutputMixer::Type_SubMix: result = audio::AddAux(config, &effect, static_cast<SubMix*>(mixer)->GetAudioSubMix(), send, back, size); break;
    case OutputMixer::Type_FinalMix: result = audio::AddAux(config, &effect, static_cast<FinalMix*>(mixer)->GetAudioFinalMix(), send, back, size); break;
    default: NN_UNEXPECTED_DEFAULT;
    }
    if (result.IsFailure()) return false;
    audio::SetAuxEnabled(&effect, enabled);
    active = true;
    return true;
}

// 0x1113470 _ZN2nn3atk9EffectAux10SetChannelEPKaS3_ii
void EffectAux::SetChannel(const s8* bus, const s8*, int, int) {
    s8 list[6];
    for (int i = 0; i < channelCount; ++i) list[i] = bus[channelIndex[i]];
    audio::SetAuxInputOutput(&effect, list, list, channelCount);
}

// 0x1113510 _ZN2nn3atk9EffectAux12RemoveEffectEPNS_5audio19AudioRendererConfigEPNS0_11OutputMixerE
void EffectAux::RemoveEffect(audio::AudioRendererConfig* config, OutputMixer* mixer) {
    if (!active) return;
    switch (mixer->GetType()) {
    case OutputMixer::Type_SubMix: audio::RemoveAux(config, &effect, static_cast<SubMix*>(mixer)->GetAudioSubMix()); break;
    case OutputMixer::Type_FinalMix: audio::RemoveAux(config, &effect, static_cast<FinalMix*>(mixer)->GetAudioFinalMix()); break;
    default: NN_UNEXPECTED_DEFAULT;
    }
    active = false;
}

// 0x11135a0 _ZNK2nn3atk9EffectAux10GetChannelEPNS0_12ChannelIndexEi
void EffectAux::GetChannel(ChannelIndex* out, int) const { for (int i = 0; i < channelCount; ++i) out[i] = channelIndex[i]; }

// 0x11135e0 _ZN2nn3atk9EffectAux15SetEffectBufferEPvm
void EffectAux::SetEffectBuffer(void* memory, size_t size) { buffer = memory; bufferSize = size; }

// 0x11135f0 _ZN2nn3atk9EffectAux6UpdateEv
void EffectAux::Update() {
    if (!active) return;
    const int total = audio::GetAuxSampleCount(&effect);
    Info info;
    info.sampleCount = total / (frameCount * channelCount);
    info.sampleRate = audio::GetAuxSampleRate(&effect);
    info.frameCount = frameCount; info.channelCount = channelCount;
    info.user = HardwareManager::GetInstance().modes[0];
    int read = audio::ReadAuxSendBuffer(&effect, samples, total);
    info.readCount = read;
    OnUpdate(samples, info);
    audio::WriteAuxReturnBuffer(&effect, samples, read);
}

// 0x11137c0 _ZN2nn3atk11EffectDelayC2Ev
EffectDelay::EffectDelay()
    : maxDelayTime(GetDefaultMaxDelay()), delayTime(GetDefaultDelay()), inGain(0.5f), feedbackGain(0.4f), dryGain(0.5f), lowPassAmount(0.8f), channelSpread(0.3f), enabled(false), count(0), channelMode(ChannelMode_4Ch) {
    SetDefaultChannel(channelIndex);
}

// 0x11138a0 _ZNK2nn3atk11EffectDelay18GetRequiredMemSizeEv
size_t EffectDelay::GetRequiredMemSize() const {
    int channels = GetChannelCount(channelMode);
    int rate = ConvertSampleRateToInt(sampleRate);
    return audio::GetRequiredBufferSizeForDelay(maxDelayTime, rate, channels);
}

// 0x1113900 _ZN2nn3atk11EffectDelay18GetDefaultMaxDelayEv
TimeSpan EffectDelay::GetDefaultMaxDelay() { return TimeSpan::FromMilliSeconds(2000); }

// 0x1113910 _ZN2nn3atk11EffectDelay15GetDefaultDelayEv
TimeSpan EffectDelay::GetDefaultDelay() { return TimeSpan::FromMilliSeconds(160); }

// 0x1113920 _ZN2nn3atk11EffectDelay9AddEffectEPNS_5audio19AudioRendererConfigEPNS0_11OutputMixerE
bool EffectDelay::AddEffect(audio::AudioRendererConfig* config, OutputMixer* mixer) {
    if (active) return false;
    const int channels = GetChannelCount(channelMode);
    ConvertSampleRateToInt(sampleRate);
    count = HardwareManager::GetInstance().GetUpdateCount();
    Result result;
    switch (mixer->GetType()) {
    case OutputMixer::Type_SubMix: result = audio::AddDelay(config, &effect, buffer, bufferSize, static_cast<SubMix*>(mixer)->GetAudioSubMix(), maxDelayTime, channels); break;
    case OutputMixer::Type_FinalMix: result = audio::AddDelay(config, &effect, buffer, bufferSize, static_cast<FinalMix*>(mixer)->GetAudioFinalMix(), maxDelayTime, channels); break;
    default: NN_UNEXPECTED_DEFAULT;
    }
    if (result.IsFailure()) return false;
    active = true;
    HardwareManager::GetInstance().Lock();
    audio::SetDelayTime(&effect, delayTime);
    audio::SetDelayInGain(&effect, inGain);
    audio::SetDelayFeedbackGain(&effect, feedbackGain);
    audio::SetDelayDryGain(&effect, dryGain);
    audio::SetDelayLowPassAmount(&effect, lowPassAmount);
    audio::SetDelayChannelSpread(&effect, channelSpread);
    audio::SetDelayEnabled(&effect, enabled);
    HardwareManager::GetInstance().Unlock();
    return true;
}

// 0x1113a90 _ZN2nn3atk11EffectDelay10SetChannelEPKaS3_ii
void EffectDelay::SetChannel(const s8* bus, const s8*, int, int) {
    s8 list[6];
    const int channels = GetChannelCount(channelMode);
    for (int i = 0; i < channels; ++i) list[i] = bus[channelIndex[i]];
    HardwareManager::GetInstance().Lock();
    audio::SetDelayInputOutput(&effect, list, list, channels);
    HardwareManager::GetInstance().Unlock();
}

// 0x1113b70 _ZN2nn3atk11EffectDelay12RemoveEffectEPNS_5audio19AudioRendererConfigEPNS0_11OutputMixerE
void EffectDelay::RemoveEffect(audio::AudioRendererConfig* config, OutputMixer* mixer) {
    if (!active) return;
    switch (mixer->GetType()) {
    case OutputMixer::Type_SubMix: audio::RemoveDelay(config, &effect, static_cast<SubMix*>(mixer)->GetAudioSubMix()); break;
    case OutputMixer::Type_FinalMix: audio::RemoveDelay(config, &effect, static_cast<FinalMix*>(mixer)->GetAudioFinalMix()); break;
    default: NN_UNEXPECTED_DEFAULT;
    }
    active = false;
}

// 0x1113c00 _ZNK2nn3atk11EffectDelay11IsRemovableEv
bool EffectDelay::IsRemovable() const {
    if (!active) return false;
    if (count >= HardwareManager::GetInstance().GetUpdateCount()) return false;
    HardwareManager::GetInstance().Lock();
    const bool removable = audio::IsDelayRemovable(&effect) && count < HardwareManager::GetInstance().GetUpdateCount();
    HardwareManager::GetInstance().Unlock();
    return removable;
}

// OPEN 0x1113cc0 _ZN2nn3atk11EffectDelay14SetChannelModeENS0_10EffectBase11ChannelModeE: we get three returns, the game has one
bool EffectDelay::SetChannelMode(ChannelMode mode) {
    ChannelIndex index[6];
    SetDefaultChannel(index);
    return SetChannelMode(mode, index);
}
inline bool EffectDelay::SetChannelMode(ChannelMode mode, const ChannelIndex* index) {
    const int channels = ConvertChannelModeToInt(mode);
    bool result = false;
    if (static_cast<u32>(mode) <= ChannelMode_6Ch && !active) {
        channelMode = mode;
        for (int i = 0; i < channels; ++i) channelIndex[i] = index[i];
        result = true;
    }
    return result;
}

// 0x1113d50 _ZNK2nn3atk11EffectDelay10GetChannelEPNS0_12ChannelIndexEi
void EffectDelay::GetChannel(ChannelIndex* out, int) const {
    const int channels = GetChannelCount(channelMode);
    for (int i = 0; i < channels; ++i) out[i] = channelIndex[i];
}

// 0x1113dd0 _ZN2nn3atk11EffectDelay15SetMaxDelayTimeENS_8TimeSpanE
bool EffectDelay::SetMaxDelayTime(TimeSpan value) { if (active) return false; maxDelayTime = value; return true; }

// OPEN 0x1113df0 _ZN2nn3atk11EffectDelay12SetDelayTimeENS_8TimeSpanE: the order of two stores to the stack
void EffectDelay::SetDelayTime(TimeSpan value) {
    delayTime = Clamp(value, TimeSpan::FromMilliSeconds(0), GetMaxDelayTime());
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetDelayTime(&effect, delayTime);
    HardwareManager::GetInstance().Unlock();
}

// 0x1113e80 _ZN2nn3atk11EffectDelay9SetInGainEf
void EffectDelay::SetInGain(float value) {
    inGain = Clamp(value, 0.0f, 1.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetDelayInGain(&effect, inGain);
    HardwareManager::GetInstance().Unlock();
}

// 0x1113ef0 _ZN2nn3atk11EffectDelay15SetFeedbackGainEf
void EffectDelay::SetFeedbackGain(float value) {
    feedbackGain = Clamp(value, 0.0f, 1.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetDelayFeedbackGain(&effect, feedbackGain);
    HardwareManager::GetInstance().Unlock();
}

// 0x1113f60 _ZN2nn3atk11EffectDelay10SetDryGainEf
void EffectDelay::SetDryGain(float value) {
    dryGain = Clamp(value, 0.0f, 1.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetDelayDryGain(&effect, dryGain);
    HardwareManager::GetInstance().Unlock();
}

// 0x1113fd0 _ZN2nn3atk11EffectDelay16SetLowPassAmountEf
void EffectDelay::SetLowPassAmount(float value) {
    lowPassAmount = Clamp(value, 0.0f, 1.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetDelayLowPassAmount(&effect, lowPassAmount);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114040 _ZN2nn3atk11EffectDelay16SetChannelSpreadEf
void EffectDelay::SetChannelSpread(float value) {
    channelSpread = Clamp(value, 0.0f, 1.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetDelayChannelSpread(&effect, channelSpread);
    HardwareManager::GetInstance().Unlock();
}

// 0x11140b0 _ZN2nn3atk11EffectDelay10SetEnabledEb
void EffectDelay::SetEnabled(bool value) {
    enabled = value;
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetDelayEnabled(&effect, enabled);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114120 _ZN2nn3atk17EffectI3dl2ReverbC2Ev
EffectI3dl2Reverb::EffectI3dl2Reverb()
    : roomGain(-1000.0f), roomHfGain(-1000.0f), lateReverbDecayTime(GetDefaultDecay()), lateReverbHfDecayRatio(0.8f), reflectionsGain(-700.0f), reflectionDelayTime(GetDefaultReflection()), reverbGain(-500.0f), lateReverbDelayTime(GetDefaultLateDelay()), lateReverbDiffusion(50.0f), lateReverbDensity(3.0f), hfReference(6000.0f), dryGain(0.25f), enabled(false), count(0), channelMode(ChannelMode_6Ch) {
    SetDefaultChannel(channelIndex);
}

// 0x1114220 _ZNK2nn3atk17EffectI3dl2Reverb18GetRequiredMemSizeEv
size_t EffectI3dl2Reverb::GetRequiredMemSize() const {
    int channels = GetChannelCount(channelMode);
    int rate = ConvertSampleRateToInt(sampleRate);
    return audio::GetRequiredBufferSizeForI3dl2Reverb(rate, channels);
}

// 0x1114280 _ZN2nn3atk17EffectI3dl2Reverb15GetDefaultDecayEv
TimeSpan EffectI3dl2Reverb::GetDefaultDecay() { return TimeSpan::FromMilliSeconds(2000); }

// 0x1114290 _ZN2nn3atk17EffectI3dl2Reverb20GetDefaultReflectionEv
TimeSpan EffectI3dl2Reverb::GetDefaultReflection() { return TimeSpan::FromMilliSeconds(5); }

// 0x11142a0 _ZN2nn3atk17EffectI3dl2Reverb19GetDefaultLateDelayEv
TimeSpan EffectI3dl2Reverb::GetDefaultLateDelay() { return TimeSpan::FromMilliSeconds(40); }

// 0x11142b0 _ZN2nn3atk17EffectI3dl2Reverb9AddEffectEPNS_5audio19AudioRendererConfigEPNS0_11OutputMixerE
bool EffectI3dl2Reverb::AddEffect(audio::AudioRendererConfig* config, OutputMixer* mixer) {
    if (active) return false;
    const int channels = GetChannelCount(channelMode);
    ConvertSampleRateToInt(sampleRate);
    count = HardwareManager::GetInstance().GetUpdateCount();
    Result result;
    switch (mixer->GetType()) {
    case OutputMixer::Type_SubMix: result = audio::AddI3dl2Reverb(config, &effect, buffer, bufferSize, static_cast<SubMix*>(mixer)->GetAudioSubMix(), channels); break;
    case OutputMixer::Type_FinalMix: result = audio::AddI3dl2Reverb(config, &effect, buffer, bufferSize, static_cast<FinalMix*>(mixer)->GetAudioFinalMix(), channels); break;
    default: NN_UNEXPECTED_DEFAULT;
    }
    if (result.IsFailure()) return false;
    active = true;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbRoomGain(&effect, roomGain);
    audio::SetI3dl2ReverbRoomHfGain(&effect, roomHfGain);
    audio::SetI3dl2ReverbLateReverbDecayTime(&effect, lateReverbDecayTime);
    audio::SetI3dl2ReverbLateReverbHfDecayRatio(&effect, lateReverbHfDecayRatio);
    audio::SetI3dl2ReverbReflectionsGain(&effect, reflectionsGain);
    audio::SetI3dl2ReverbReflectionDelayTime(&effect, reflectionDelayTime);
    audio::SetI3dl2ReverbReverbGain(&effect, reverbGain);
    audio::SetI3dl2ReverbLateReverbDelayTime(&effect, lateReverbDelayTime);
    audio::SetI3dl2ReverbLateReverbDiffusion(&effect, lateReverbDiffusion);
    audio::SetI3dl2ReverbLateReverbDensity(&effect, lateReverbDensity);
    audio::SetI3dl2ReverbHfReference(&effect, hfReference);
    audio::SetI3dl2ReverbDryGain(&effect, dryGain);
    audio::SetI3dl2ReverbEnabled(&effect, enabled);
    HardwareManager::GetInstance().Unlock();
    return true;
}

// 0x1114460 _ZN2nn3atk17EffectI3dl2Reverb10SetChannelEPKaS3_ii
void EffectI3dl2Reverb::SetChannel(const s8* bus, const s8*, int, int) {
    s8 list[6];
    const int channels = GetChannelCount(channelMode);
    for (int i = 0; i < channels; ++i) list[i] = bus[channelIndex[i]];
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbInputOutput(&effect, list, list, channels);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114540 _ZN2nn3atk17EffectI3dl2Reverb12RemoveEffectEPNS_5audio19AudioRendererConfigEPNS0_11OutputMixerE
void EffectI3dl2Reverb::RemoveEffect(audio::AudioRendererConfig* config, OutputMixer* mixer) {
    if (!active) return;
    switch (mixer->GetType()) {
    case OutputMixer::Type_SubMix: audio::RemoveI3dl2Reverb(config, &effect, static_cast<SubMix*>(mixer)->GetAudioSubMix()); break;
    case OutputMixer::Type_FinalMix: audio::RemoveI3dl2Reverb(config, &effect, static_cast<FinalMix*>(mixer)->GetAudioFinalMix()); break;
    default: NN_UNEXPECTED_DEFAULT;
    }
    active = false;
}

// 0x11145d0 _ZNK2nn3atk17EffectI3dl2Reverb11IsRemovableEv
bool EffectI3dl2Reverb::IsRemovable() const {
    if (!active) return false;
    if (count >= HardwareManager::GetInstance().GetUpdateCount()) return false;
    HardwareManager::GetInstance().Lock();
    const bool removable = audio::IsI3dl2ReverbRemovable(&effect) && count < HardwareManager::GetInstance().GetUpdateCount();
    HardwareManager::GetInstance().Unlock();
    return removable;
}

// OPEN 0x1114690 _ZN2nn3atk17EffectI3dl2Reverb14SetChannelModeENS0_10EffectBase11ChannelModeE: as 0x1113cc0
bool EffectI3dl2Reverb::SetChannelMode(ChannelMode mode) {
    ChannelIndex index[6];
    SetDefaultChannel(index);
    return SetChannelMode(mode, index);
}
inline bool EffectI3dl2Reverb::SetChannelMode(ChannelMode mode, const ChannelIndex* index) {
    const int channels = ConvertChannelModeToInt(mode);
    bool result = false;
    if (static_cast<u32>(mode) <= ChannelMode_6Ch && !active) {
        channelMode = mode;
        for (int i = 0; i < channels; ++i) channelIndex[i] = index[i];
        result = true;
    }
    return result;
}

// 0x1114720 _ZNK2nn3atk17EffectI3dl2Reverb10GetChannelEPNS0_12ChannelIndexEi
void EffectI3dl2Reverb::GetChannel(ChannelIndex* out, int) const {
    const int channels = GetChannelCount(channelMode);
    for (int i = 0; i < channels; ++i) out[i] = channelIndex[i];
}

// 0x11147a0 _ZN2nn3atk17EffectI3dl2Reverb11SetRoomGainEf
void EffectI3dl2Reverb::SetRoomGain(float value) {
    roomGain = Clamp(value, -10000.0f, 0.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbRoomGain(&effect, roomGain);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114810 _ZN2nn3atk17EffectI3dl2Reverb13SetRoomHfGainEf
void EffectI3dl2Reverb::SetRoomHfGain(float value) {
    roomHfGain = Clamp(value, -10000.0f, 0.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbRoomHfGain(&effect, roomHfGain);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114880 _ZN2nn3atk17EffectI3dl2Reverb22SetLateReverbDecayTimeENS_8TimeSpanE
void EffectI3dl2Reverb::SetLateReverbDecayTime(TimeSpan value) {
    lateReverbDecayTime = Clamp(value, TimeSpan::FromMilliSeconds(100), TimeSpan::FromMilliSeconds(20000));
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbLateReverbDecayTime(&effect, lateReverbDecayTime);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114920 _ZN2nn3atk17EffectI3dl2Reverb25SetLateReverbHfDecayRatioEf
void EffectI3dl2Reverb::SetLateReverbHfDecayRatio(float value) {
    lateReverbHfDecayRatio = Clamp(value, 0.1f, 2.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbLateReverbHfDecayRatio(&effect, lateReverbHfDecayRatio);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114990 _ZN2nn3atk17EffectI3dl2Reverb18SetReflectionsGainEf
void EffectI3dl2Reverb::SetReflectionsGain(float value) {
    reflectionsGain = Clamp(value, -10000.0f, 1000.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbReflectionsGain(&effect, reflectionsGain);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114a00 _ZN2nn3atk17EffectI3dl2Reverb22SetReflectionDelayTimeENS_8TimeSpanE
void EffectI3dl2Reverb::SetReflectionDelayTime(TimeSpan value) {
    reflectionDelayTime = Clamp(value, TimeSpan::FromMilliSeconds(0), TimeSpan::FromMilliSeconds(300));
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbReflectionDelayTime(&effect, reflectionDelayTime);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114a90 _ZN2nn3atk17EffectI3dl2Reverb13SetReverbGainEf
void EffectI3dl2Reverb::SetReverbGain(float value) {
    reverbGain = Clamp(value, -10000.0f, 2000.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbReverbGain(&effect, reverbGain);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114b00 _ZN2nn3atk17EffectI3dl2Reverb22SetLateReverbDelayTimeENS_8TimeSpanE
void EffectI3dl2Reverb::SetLateReverbDelayTime(TimeSpan value) {
    lateReverbDelayTime = Clamp(value, TimeSpan::FromMilliSeconds(0), TimeSpan::FromMilliSeconds(100));
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbLateReverbDelayTime(&effect, lateReverbDelayTime);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114b90 _ZN2nn3atk17EffectI3dl2Reverb22SetLateReverbDiffusionEf
void EffectI3dl2Reverb::SetLateReverbDiffusion(float value) {
    lateReverbDiffusion = Clamp(value, 0.0f, 100.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbLateReverbDiffusion(&effect, lateReverbDiffusion);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114c00 _ZN2nn3atk17EffectI3dl2Reverb20SetLateReverbDensityEf
void EffectI3dl2Reverb::SetLateReverbDensity(float value) {
    lateReverbDensity = Clamp(value, 0.0f, 100.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbLateReverbDensity(&effect, lateReverbDensity);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114c70 _ZN2nn3atk17EffectI3dl2Reverb14SetHfReferenceEf
void EffectI3dl2Reverb::SetHfReference(float value) {
    hfReference = Clamp(value, 20.0f, 20000.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbHfReference(&effect, hfReference);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114ce0 _ZN2nn3atk17EffectI3dl2Reverb10SetDryGainEf
void EffectI3dl2Reverb::SetDryGain(float value) {
    dryGain = Clamp(value, 0.0f, 1.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbDryGain(&effect, dryGain);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114d50 _ZN2nn3atk17EffectI3dl2Reverb10SetEnabledEb
void EffectI3dl2Reverb::SetEnabled(bool value) {
    enabled = value;
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetI3dl2ReverbEnabled(&effect, enabled);
    HardwareManager::GetInstance().Unlock();
}

// 0x1114dc0 _ZN2nn3atk12EffectReverbC2Ev
EffectReverb::EffectReverb()
    : earlyMode(Early0), earlyGain(0.7f), predelayTime(GetDefaultPredelay()), lateMode(Late0), lateGain(0.7f), decayTime(GetDefaultDecay()), highFrequencyDecayRatio(0.8f), coloration(0.7f), reverbGain(0.2f), outGain(1.0f), dryGain(0.7f), enabled(false), count(0), channelMode(ChannelMode_4Ch) {
    SetDefaultChannel(channelIndex);
}

// 0x1114eb0 _ZNK2nn3atk12EffectReverb18GetRequiredMemSizeEv
size_t EffectReverb::GetRequiredMemSize() const {
    int channels = GetChannelCount(channelMode);
    int rate = ConvertSampleRateToInt(sampleRate);
    return audio::GetRequiredBufferSizeForReverb(rate, channels);
}

// 0x1114f10 _ZN2nn3atk12EffectReverb18GetDefaultPredelayEv
TimeSpan EffectReverb::GetDefaultPredelay() { return TimeSpan::FromMilliSeconds(15); }

// 0x1114f20 _ZN2nn3atk12EffectReverb15GetDefaultDecayEv
TimeSpan EffectReverb::GetDefaultDecay() { return TimeSpan::FromMilliSeconds(1500); }

// 0x1114f30 _ZN2nn3atk12EffectReverb9AddEffectEPNS_5audio19AudioRendererConfigEPNS0_11OutputMixerE
bool EffectReverb::AddEffect(audio::AudioRendererConfig* config, OutputMixer* mixer) {
    if (active) return false;
    const int channels = GetChannelCount(channelMode);
    ConvertSampleRateToInt(sampleRate);
    count = HardwareManager::GetInstance().GetUpdateCount();
    Result result;
    switch (mixer->GetType()) {
    case OutputMixer::Type_SubMix: result = audio::AddReverb(config, &effect, buffer, bufferSize, static_cast<SubMix*>(mixer)->GetAudioSubMix(), channels); break;
    case OutputMixer::Type_FinalMix: result = audio::AddReverb(config, &effect, buffer, bufferSize, static_cast<FinalMix*>(mixer)->GetAudioFinalMix(), channels); break;
    default: NN_UNEXPECTED_DEFAULT;
    }
    if (result.IsFailure()) return false;
    active = true;
    HardwareManager::GetInstance().Lock();
    audio::SetReverbEarlyMode(&effect, ConvertEarlyMode(earlyMode));
    audio::SetReverbEarlyGain(&effect, earlyGain);
    audio::SetReverbPredelayTime(&effect, predelayTime);
    audio::SetReverbLateMode(&effect, ConvertLateMode(lateMode));
    audio::SetReverbLateGain(&effect, lateGain);
    audio::SetReverbDecayTime(&effect, decayTime);
    audio::SetReverbHighFrequencyDecayRatio(&effect, highFrequencyDecayRatio);
    audio::SetReverbColoration(&effect, coloration);
    audio::SetReverbReverbGain(&effect, reverbGain);
    audio::SetReverbOutGain(&effect, outGain);
    audio::SetReverbDryGain(&effect, dryGain);
    audio::SetReverbEnabled(&effect, enabled);
    HardwareManager::GetInstance().Unlock();
    return true;
}

// 0x1115100 _ZN2nn3atk12EffectReverb10SetChannelEPKaS3_ii
void EffectReverb::SetChannel(const s8* bus, const s8*, int, int) {
    s8 list[6];
    const int channels = GetChannelCount(channelMode);
    for (int i = 0; i < channels; ++i) list[i] = bus[channelIndex[i]];
    HardwareManager::GetInstance().Lock();
    audio::SetReverbInputOutput(&effect, list, list, channels);
    HardwareManager::GetInstance().Unlock();
}

// 0x11151e0 _ZN2nn3atk12EffectReverb12RemoveEffectEPNS_5audio19AudioRendererConfigEPNS0_11OutputMixerE
void EffectReverb::RemoveEffect(audio::AudioRendererConfig* config, OutputMixer* mixer) {
    if (!active) return;
    switch (mixer->GetType()) {
    case OutputMixer::Type_SubMix: audio::RemoveReverb(config, &effect, static_cast<SubMix*>(mixer)->GetAudioSubMix()); break;
    case OutputMixer::Type_FinalMix: audio::RemoveReverb(config, &effect, static_cast<FinalMix*>(mixer)->GetAudioFinalMix()); break;
    default: NN_UNEXPECTED_DEFAULT;
    }
    active = false;
}

// 0x1115270 _ZNK2nn3atk12EffectReverb11IsRemovableEv
bool EffectReverb::IsRemovable() const {
    if (!active) return false;
    if (count >= HardwareManager::GetInstance().GetUpdateCount()) return false;
    HardwareManager::GetInstance().Lock();
    const bool removable = audio::IsReverbRemovable(&effect) && count < HardwareManager::GetInstance().GetUpdateCount();
    HardwareManager::GetInstance().Unlock();
    return removable;
}

// OPEN 0x1115330 _ZN2nn3atk12EffectReverb14SetChannelModeENS0_10EffectBase11ChannelModeE: as 0x1113cc0
bool EffectReverb::SetChannelMode(ChannelMode mode) {
    ChannelIndex index[6];
    SetDefaultChannel(index);
    return SetChannelMode(mode, index);
}
inline bool EffectReverb::SetChannelMode(ChannelMode mode, const ChannelIndex* index) {
    const int channels = ConvertChannelModeToInt(mode);
    bool result = false;
    if (static_cast<u32>(mode) <= ChannelMode_6Ch && !active) {
        channelMode = mode;
        for (int i = 0; i < channels; ++i) channelIndex[i] = index[i];
        result = true;
    }
    return result;
}

// 0x11153c0 _ZNK2nn3atk12EffectReverb10GetChannelEPNS0_12ChannelIndexEi
void EffectReverb::GetChannel(ChannelIndex* out, int) const {
    const int channels = GetChannelCount(channelMode);
    for (int i = 0; i < channels; ++i) out[i] = channelIndex[i];
}

// 0x1115440 _ZN2nn3atk12EffectReverb12SetEarlyModeENS1_9EarlyModeE
void EffectReverb::SetEarlyMode(EarlyMode value) {
    earlyMode = value;
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetReverbEarlyMode(&effect, ConvertEarlyMode(earlyMode));
    HardwareManager::GetInstance().Unlock();
}

// 0x11154b0 _ZN2nn3atk12EffectReverb15SetPredelayTimeENS_8TimeSpanE
void EffectReverb::SetPredelayTime(TimeSpan value) {
    predelayTime = Clamp(value, TimeSpan::FromMilliSeconds(0), TimeSpan::FromMilliSeconds(300));
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetReverbPredelayTime(&effect, predelayTime);
    HardwareManager::GetInstance().Unlock();
}

// 0x1115540 _ZN2nn3atk12EffectReverb11SetLateModeENS1_8LateModeE
void EffectReverb::SetLateMode(LateMode value) {
    lateMode = value;
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetReverbLateMode(&effect, ConvertLateMode(lateMode));
    HardwareManager::GetInstance().Unlock();
}

// 0x11155b0 _ZN2nn3atk12EffectReverb11SetLateGainEf
void EffectReverb::SetLateGain(float value) {
    lateGain = Clamp(value, 0.0f, 1.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetReverbLateGain(&effect, lateGain);
    HardwareManager::GetInstance().Unlock();
}

// 0x1115620 _ZN2nn3atk12EffectReverb12SetDecayTimeENS_8TimeSpanE
void EffectReverb::SetDecayTime(TimeSpan value) {
    decayTime = Clamp(value, TimeSpan::FromMilliSeconds(100), TimeSpan::FromMilliSeconds(20000));
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetReverbDecayTime(&effect, decayTime);
    HardwareManager::GetInstance().Unlock();
}

// 0x11156c0 _ZN2nn3atk12EffectReverb26SetHighFrequencyDecayRatioEf
void EffectReverb::SetHighFrequencyDecayRatio(float value) {
    highFrequencyDecayRatio = Clamp(value, 0.1f, 1.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetReverbHighFrequencyDecayRatio(&effect, highFrequencyDecayRatio);
    HardwareManager::GetInstance().Unlock();
}

// 0x1115730 _ZN2nn3atk12EffectReverb13SetColorationEf
void EffectReverb::SetColoration(float value) {
    coloration = Clamp(value, 0.0f, 1.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetReverbColoration(&effect, coloration);
    HardwareManager::GetInstance().Unlock();
}

// 0x11157a0 _ZN2nn3atk12EffectReverb13SetReverbGainEf
void EffectReverb::SetReverbGain(float value) {
    reverbGain = Clamp(value, 0.0f, 1.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetReverbReverbGain(&effect, reverbGain);
    HardwareManager::GetInstance().Unlock();
}

// 0x1115810 _ZN2nn3atk12EffectReverb10SetOutGainEf
void EffectReverb::SetOutGain(float value) {
    outGain = Clamp(value, 0.0f, 1.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetReverbOutGain(&effect, outGain);
    HardwareManager::GetInstance().Unlock();
}

// 0x1115880 _ZN2nn3atk12EffectReverb10SetDryGainEf
void EffectReverb::SetDryGain(float value) {
    dryGain = Clamp(value, 0.0f, 1.0f);
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetReverbDryGain(&effect, dryGain);
    HardwareManager::GetInstance().Unlock();
}

// 0x11158f0 _ZN2nn3atk12EffectReverb10SetEnabledEb
void EffectReverb::SetEnabled(bool value) {
    enabled = value;
    if (!active) return;
    HardwareManager::GetInstance().Lock();
    audio::SetReverbEnabled(&effect, enabled);
    HardwareManager::GetInstance().Unlock();
}

} }
