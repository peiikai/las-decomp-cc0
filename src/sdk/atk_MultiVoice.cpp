// nn::atk::detail::driver::MultiVoice: the voices of one note, how loud they are on every output channel, and the manager of all of them.
// All names are guesses, after the functions' work.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_MultiVoice.h"
namespace nn { namespace atk { namespace detail { namespace driver {
namespace {
inline float Clamp(float value, float low, float high) { return value > high ? high : (value < low ? low : value); }
template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }
template <class T> inline const T& Min(const T& a, const T& b) { return b < a ? b : a; }
}
// 0x110c8b0 _ZN2nn3atk6detail6driver10MultiVoiceC2EPNS0_12OutputBusMixE
MultiVoice::MultiVoice(OutputBusMix* mix) : channelCount(0), callback(nullptr), isActive(false), isStarted(false), isRunning(false), isPaused(false), flags(0), outputBusMix(mix), state(0), receiver(nullptr) {}
// OPEN 0x110c9a0 _ZN2nn3atk6detail6driver10MultiVoice5AllocEiiPFvPS3_NS3_14CallbackStatusEPvES6_: one store comes later in the game (3 words)
bool MultiVoice::Alloc(int count, int value, Callback function, void* argument) {
    channelCount = 0;
    const int low = count > 1 ? count : 1; const int n = low < ChannelCount ? low : ChannelCount;
    int i = 0; for (; i < n; ++i) if (!voices[i].Alloc(value)) break;
    if (i != n) { for (int j = 0; j < i; ++j) voices[j].Free(); return false; }
    channelCount = n; biquadType = 0; isPaused = false; lastBuffer = nullptr; p1eb = 0; flags = 0; isPausing = false; callback = function; callbackArgument = argument; isStarted = false; isRunning = false; volume = 1.0f; pitch = 1.0f; panMode = 0; panCurve = 0; lowPassFrequency = 1.0f; biquadValue = 0.0f; side = 0; output.volume = 1.0f; output.mixMode = 0; output.pan = 0.0f; output.surroundPan = 0.0f;
    for (int j = 0; j < 4; ++j) output.sends[j] = 0.0f;
    if (outputBusMix != nullptr) outputBusMix->Reset();
    isActive = true; return true;
}
// 0x110cbe0 _ZN2nn3atk6detail6driver10MultiVoice11UpdateStateEv
void MultiVoice::UpdateState() {
    if (!isActive) return;
    if (!isRunning) return;
    if (channelCount <= 0) return;
    if (lastBuffer != nullptr && (lastBuffer->status < WaveBuffer::Status_Append || lastBuffer->status > WaveBuffer::Status_Play)) {
        if (callback != nullptr) callback(this, CallbackStatus_FinishWave, callbackArgument);
        isStarted = false; isRunning = false; return;
    }
    bool isDropped = false; for (int i = 0; i < channelCount; ++i) if (!voices[i].IsAlive()) { isDropped = true; break; }
    if (!isDropped) return;
    for (int i = 0; i < channelCount; ++i) voices[i].Free();
    channelCount = 0; isActive = false; MultiVoiceTable::GetInstance().Free(this);
    if (callback != nullptr) callback(this, CallbackStatus_DropRenderer, callbackArgument);
    isStarted = false; isRunning = false;
}
// 0x110ccf0 _ZN2nn3atk6detail6driver10MultiVoice8SetPauseEb
void MultiVoice::SetPause(bool b) { if (isPaused != b) { isPaused = b; flags |= Flag_Pause; } }
inline void MultiVoice::CalculatePitch() { for (int i = 0; i < channelCount; ++i) voices[i].parameter.pitch = pitch; }
inline void MultiVoice::CalculateVolume() { const float value = volume * HardwareManager::GetInstance().GetOutputVolume(); for (int i = 0; i < channelCount; ++i) voices[i].parameter.volume = value; }
inline void MultiVoice::CalculateMixes() {
    for (int i = 0; i < channelCount; ++i) { float mix[VoiceMix::Count]; CalculateMix(mix, output, outputBusMix, i, 0); VoiceMix voiceMix = {}; CalculateVoiceMix(&voiceMix, 0, output, outputBusMix, mix); voices[i].parameter.mix = voiceMix; }
}
inline void MultiVoice::CalculateLowPassFilter() {
    const u16 frequency = CalculateLpfFrequency(lowPassFrequency);
    for (int i = 0; i < channelCount; ++i) { if (frequency >= 16000) voices[i].SetLowPassFilter(false, 0); else voices[i].SetLowPassFilter(true, frequency); }
}
// 0x110cd20 _ZN2nn3atk6detail6driver10MultiVoice9CalculateEv
void MultiVoice::Calculate() {
    if (!isStarted) return;
    if (flags & Flag_Pitch) { CalculatePitch(); flags &= ~Flag_Pitch; }
    if (flags & Flag_Volume) { CalculateVolume(); flags &= ~Flag_Volume; }
    if (flags & Flag_Mix) { CalculateMixes(); flags &= ~Flag_Mix; }
    if (flags & Flag_LowPassFilter) { CalculateLowPassFilter(); flags &= ~Flag_LowPassFilter; }
    if (flags & Flag_BiquadFilter) { CalculateBiquadFilter(); flags &= ~Flag_BiquadFilter; }
}
// 0x110d000 _ZN2nn3atk6detail6driver10MultiVoice21CalculateBiquadFilterEv
void MultiVoice::CalculateBiquadFilter() {
    for (int i = 0; i < channelCount; ++i) {
        const BiquadFilterCallback* filter = HardwareManager::GetInstance().biquadFilters[biquadType];
        if (filter != nullptr && !(biquadValue <= 0.0f)) { BiquadFilterCoefficients c; filter->GetCoefficients(&c, biquadType, biquadValue); voices[i].SetBiquadFilter(true, &c); }
        else voices[i].SetBiquadFilter(false, nullptr);
    }
}
// 0x110d0b0 _ZN2nn3atk6detail6driver10MultiVoice6UpdateEv
void MultiVoice::Update() {
    if (!isActive) return;
    enum Command { Command_None, Command_Play, Command_Pause }; Command command = Command_None;
    if (flags & Flag_Start) if (isStarted && !isRunning) {
        CalculatePitch(); CalculateMixes(); CalculateVolume();
        isRunning = true; command = Command_Play; flags &= ~(Flag_Start | Flag_Pitch | Flag_Mix);
    }
    if (isRunning && (flags & Flag_Pause) && isStarted) { if (isPaused) { isPausing = true; command = Command_Pause; } else { isPausing = false; command = Command_Play; } flags &= ~Flag_Pause; }
    for (int i = 0; i < channelCount; ++i) voices[i].UpdateParameter();
    switch (command) {
    case Command_Play: for (int i = 0; i < channelCount; ++i) voices[i].SetState(VoiceState_Play); break;
    case Command_Pause: for (int i = 0; i < channelCount; ++i) voices[i].SetState(VoiceState_Pause); break;
    default: break;
    }
}
// 0x110d3a0 _ZN2nn3atk6detail6driver10MultiVoice15SetSampleFormatENS1_12SampleFormatE
void MultiVoice::SetSampleFormat(SampleFormat value) { format = value; for (int i = 0; i < channelCount; ++i) voices[i].format = value; }
// 0x110d500 _ZN2nn3atk6detail6driver10MultiVoice15SetBiquadFilterEif
void MultiVoice::SetBiquadFilter(int type, float value) {
    bool isChanged = false; value = value > 1.0f ? 1.0f : (value < 0.0f ? 0.0f : value);
    if (biquadType != type) { biquadType = type; isChanged = true; }
    if (value != biquadValue) { biquadValue = value; isChanged = true; }
    if (isChanged) flags |= Flag_BiquadFilter;
}
#define SET_CHANGED(member) if (p.member != out->member) { out->member = p.member; flags |= Flag_Mix; }
// 0x110d5f0 _ZN2nn3atk6detail6driver10MultiVoice22SetOutputParameterImplERKNS2_22ChannelOutputParameterEPS4_
void MultiVoice::SetOutputParameterImpl(const ChannelOutputParameter& p, ChannelOutputParameter* out) {
    const float value = p.volume < 0.0f ? 0.0f : p.volume;
    if (value != out->volume) { out->volume = value; flags |= Flag_Mix; }
    SET_CHANGED(mixMode)
    if (out->mixMode == 1) for (int i = 0; i < 2; ++i) { SET_CHANGED(mix[i].front[0]) SET_CHANGED(mix[i].front[1]) SET_CHANGED(mix[i].rear[0]) SET_CHANGED(mix[i].rear[1]) SET_CHANGED(mix[i].center) SET_CHANGED(mix[i].bass) }
    if (out->mixMode == 0) { SET_CHANGED(pan) SET_CHANGED(surroundPan) }
    SET_CHANGED(sends[0]) SET_CHANGED(sends[1]) SET_CHANGED(sends[2]) SET_CHANGED(sends[3])
}
// 0x110d8c0 _ZN2nn3atk6detail6driver10MultiVoice19SetOutputBusMixImplEPKNS0_8BusSendsEPKNS0_6BusMixES9_PKNS0_10BusVolumesE
void MultiVoice::SetOutputBusMixImpl(const BusSends* sends, const BusMix* isUsed, const BusMix* mix, const BusVolumes* volumes) {
    if (outputBusMix == nullptr) return;
    const bool hasSends = outputBusMix->HasSends();
    if (sends != nullptr && hasSends) {
        const int count = receiver->GetBusCount();
        for (int i = 4; i < count; ++i) { const float value = sends->Get(i - 4); if (value != outputBusMix->GetSend(i)) { outputBusMix->SetSend(i, value); flags |= Flag_Mix; } }
    }
        const bool isMixUsed = outputBusMix->IsMixUsed(); if ((mix != nullptr && isMixUsed) && isUsed != nullptr) SetBusMix(isUsed, mix, outputBusMix->GetMix());
    const bool hasVolumes = outputBusMix->HasVolumes();
    if (volumes != nullptr && hasVolumes) {
        BusVolumes* out = outputBusMix->GetVolumes();
        if (volumes->IsUsed() != out->IsUsed()) { out->isUsed = volumes->isUsed; if (!out->isUsed) { flags |= Flag_Mix | Flag_Volume; return; } }
        const float value = volumes->volume < 0.0f ? 0.0f : volumes->volume; if (value != out->volume) { out->volume = value; flags |= Flag_Mix | Flag_Volume; }
        const int count = receiver->GetBusCount();
        for (int i = 0; i < count; ++i) { const u8 b = volumes->mute.Get(i); if (b != out->mute.Get(i)) { out->mute.Set(i, b); flags |= Flag_Mix; } }
    }
}
// 0x110db00 _ZN2nn3atk6detail6driver10MultiVoice9SetBusMixEPKNS0_6BusMixES6_PS4_
void MultiVoice::SetBusMix(const BusMix* p, const BusMix* mix, BusMix* out) {
    if (p->IsUsed() != out->IsUsed()) { out->isUsed = p->isUsed; flags |= Flag_Mix; }
    if (!out->isUsed) return;
    const int a = p->buses.count, b = out->buses.count, count = b < a ? b : a;
    for (int i = 0; i < count; ++i) if ((p->buses.flags[i] != 0) != (out->buses.flags[i] != 0)) { out->buses.flags[i] = p->buses.flags[i]; flags |= Flag_Mix; }
    const int busCount = receiver->GetBusCount(); const int total = receiver->GetChannelCount() * busCount;
    for (int i = 0; i < 2; ++i) for (int j = 0; j < total; ++j) if (mix->volumes[i][j] != out->volumes[i][j]) { out->volumes[i][j] = mix->volumes[i][j]; flags |= Flag_Mix; }
}
// 0x110dc90 _ZN2nn3atk6detail6driver10MultiVoice15SetOutputBusMixEPKNS0_12OutputBusMixE
void MultiVoice::SetOutputBusMix(const OutputBusMix* mix) {
    const bool isMixUsed = mix->IsMixUsed(); const BusSends* sends = mix->GetSends(); const BusMix* isUsed = mix->GetMix();
    if (isMixUsed) { const BusMix* volumes = mix->GetMixVolumes(); SetOutputBusMixImpl(sends, isUsed, volumes, mix->GetVolumes()); }
    else SetOutputBusMixImpl(sends, isUsed, nullptr, mix->GetVolumes());
}
// 0x110dd40 _ZN2nn3atk6detail6driver10MultiVoice17SetOutputReceiverEPNS0_14OutputReceiverE
void MultiVoice::SetOutputReceiver(OutputReceiver* value) { for (int i = 0; i < channelCount; ++i) { voices[i].receiver = value; receiver = value; } }
namespace {
inline void ShiftPan(float* pan, const int& side, const int& channelCount, int channel) {
    if (channel == 0 && channelCount == 2) goto left;
    if (channel == 1 && channelCount == 2) { if (side == 1) goto left; goto right; }
    if (side == 1) goto left;
    if (side == 2) goto right;
    return;
right: *pan += 1.0f; return;
left: *pan -= 1.0f;
}
}
namespace {
inline void CalculatePans(float* left, float* right, const PanInfo& info, OutputMode mode, float pan) { *left = CalculatePan(info, mode, pan); *right = CalculatePan(info, mode, 0.0f - pan); }
inline void CalculateSurroundPans(float* front, float* rear, const PanInfo& info, const float& pan) { *front = CalculateSurroundPan(info, pan); *rear = CalculateSurroundPan(info, 2.0f - pan); }
}
// OPEN 0x110ddc0 _ZNK2nn3atk6detail6driver10MultiVoice12CalculateMixEPfRKNS0_15OutputParameterEPKNS0_12OutputBusMixEij: one move and one product change places (2 words)
void MultiVoice::CalculateMix(float* out, const ChannelOutputParameter& parameter, const OutputBusMix* busMix, int channel, u32 device) const {
    const OutputMode mode = static_cast<OutputMode>(HardwareManager::GetInstance().modes[device]);
    const bool isFrontBypass = HardwareManager::GetInstance().isFrontBypass;
    float left0; float right0; float center; float right1; float left1; float bass; 
    if (parameter.mixMode != 0) {
        const MixParameter& mix = parameter.mix[channel];
        left0 = mix.front[0]; right0 = mix.front[1]; left1 = mix.rear[0]; right1 = mix.rear[1]; center = mix.center; bass = mix.bass; 
    } else {
        PanInfo info; if (isFrontBypass) info.isFrontBypass = true;
        switch (panCurve) {
        case 1: info.curve = PanCurve_Sqrt; info.isCenterZero = true; break;
        case 2: info.curve = PanCurve_Sqrt; info.isCenterZero = true; info.isZeroClamp = true; break;
        case 3: info.curve = PanCurve_SinCos; break;
        case 4: info.curve = PanCurve_SinCos; info.isCenterZero = true; break;
        case 5: info.curve = PanCurve_SinCos; info.isCenterZero = true; info.isZeroClamp = true; break;
        case 6: info.curve = PanCurve_Linear; break;
        case 7: info.curve = PanCurve_Linear; info.isCenterZero = true; break;
        case 8: info.curve = PanCurve_Linear; info.isCenterZero = true; info.isZeroClamp = true; break;
        case 0: info.curve = PanCurve_Sqrt; break;
        default: info.curve = PanCurve_Sqrt; break;
        }
        float rear = 0.0f; float left = 0.0f; float right = 0.0f; float front = 0.0f; 
        switch (mode) {
        case OutputMode_Stereo: case OutputMode_Surround:
            if (channelCount > 1 && panMode == 1) {
                if (channel == 0) { left = CalculatePan(info, mode, parameter.pan); right = 0.0f; }
                else if (channel == 1) { left = 0.0f; right = CalculatePan(info, mode, 0.0f - parameter.pan); }
            } else if (side != 0 && panMode != 0 && !HardwareManager::GetInstance().isFrontBypass) {
                if (side == 1) { left = CalculatePan(info, mode, parameter.pan); right = 0.0f; }
                else { left = 0.0f; right = CalculatePan(info, mode, 0.0f - parameter.pan); }
            } else {
                float pan = parameter.pan;
                ShiftPan(&pan, side, channelCount, channel);
                CalculatePans(&left, &right, info, mode, pan);
            }
            break;
        case OutputMode_Monaural: right = left = CalculatePan(info, mode, 0.0f);
            break;
        }
        switch (mode) {
        case OutputMode_Monaural: case OutputMode_Stereo: CalculateSurroundPans(&front, &rear, info, 0.0f); break;
        case OutputMode_Surround: CalculateSurroundPans(&front, &rear, info, parameter.surroundPan); break;
        }
        left0 = left * front; right0 = right * front; left1 = left * rear; right1 = right * rear; center = 0.0f; bass = 0.0f; 
    }
    switch (HardwareManager::GetInstance().finalModes[device]) {
    case 0: if (mode == OutputMode_Stereo) right0 = left0 = (right0 + left0) * 0.5f;
        else if (mode == OutputMode_Surround) { left0 = left1 + left0; right0 = right1 + right0; left0 = right0 = (right0 + left0) * 0.5f; left1 = 0.0f; right1 = 0.0f; } break;
    case 1: if (mode == OutputMode_Surround) { left0 = left1 + left0; right0 = right1 + right0; left1 = 0.0f; right1 = 0.0f; } break;
    }
    if (busMix != nullptr) {
    for (int i = 0; i < 24; ++i) {
        float volume = 0.0f; const int bus = i / receiver->GetChannelCount();
        if (bus < receiver->GetBusCount()) {
            if (busMix->IsMixUsed() && busMix->IsEnabled() && busMix->IsUsed(bus)) volume = busMix->GetVolume(channel, i);
            else switch (i % receiver->GetChannelCount()) { case 0: volume = left0; break; case 1: volume = right0; break; case 2: volume = left1; break; case 3: volume = right1; break; case 4: volume = center; break; case 5: volume = bass; break; default: volume = 0.0f; break; }
        }
        out[i] = volume;
    }
    } else {
    for (int i = 0; i < 24; ++i) {
        float volume = 0.0f; const int bus = i / receiver->GetChannelCount();
        if (bus < receiver->GetBusCount()) {
            switch (i % receiver->GetChannelCount()) { case 5: volume = bass; break; case 0: volume = left0; break; case 1: volume = right0; break; case 2: volume = left1; break; case 3: volume = right1; break; case 4: volume = center; break; default: volume = 0.0f; break; }
        }
        out[i] = volume;
    }
    }
}
// 0x110e390 _ZNK2nn3atk6detail6driver10MultiVoice17CalculateVoiceMixEPNS2_8VoiceMixEiRKNS2_22ChannelOutputParameterEPKNS0_12OutputBusMixEPKf
void MultiVoice::CalculateVoiceMix(VoiceMix* out, int device, const ChannelOutputParameter& parameter, const OutputBusMix* busMix, const float* mix) const {
    const int busCount = receiver->GetBusCount(); float sends[VoiceMix::Count];
    for (int i = 0; i < busCount; ++i) sends[i] = 0.0f;
    u32 devices = 0; for (int i = 0; i < 32; ++i) if (outputLine & (1 << i)) devices |= HardwareManager::GetInstance().lineDevices[i];
    if (devices & (1 << device)) for (int i = 0; i < busCount; ++i) {
        if (i < 4) { float value = parameter.sends[i]; if (i == 0) value += 1.0f; if (receiver->IsClampEnabled(i)) sends[i] = Clamp(value, 0.0f, 1.0f); else sends[i] = Max(value, 0.0f); }
        else {
            if (busMix == nullptr || !busMix->HasSends()) break;
            if (receiver->IsClampEnabled(i)) sends[i] = Clamp(busMix->GetSend(i), 0.0f, 1.0f); else sends[i] = Max(busMix->GetSend(i), 0.0f);
        }
    }
    for (int i = 0; i < busCount; ++i) for (int j = 0; j < Min(6, receiver->GetChannelCount()); ++j) {
        const int index = i * receiver->GetChannelCount() + j; float volume = parameter.volume * sends[i] * mix[index];
        if (busMix != nullptr && busMix->IsVolumeUsed() && !busMix->IsMuted(i)) volume *= busMix->GetMasterVolume();
        out->volume[index] = volume;
    }
}
// 0x110e790 _ZN2nn3atk6detail6driver10MultiVoice16SetInterpolationEh
void MultiVoice::SetInterpolation(u8 type) { for (int i = 0; i < channelCount; ++i) voices[i].parameter.interpolation = type; }
// OPEN 0x110e910 _ZN2nn3atk6detail6driver10MultiVoice11DecodeAdpcmElPNS1_12AdpcmContextERKNS1_14AdpcmParameterEPKvmPs: the index of the coefficients is written in another way
void MultiVoice::DecodeAdpcm(s64 offset, AdpcmContext* context, const AdpcmParameter& parameter, const void* data, size_t count, s16* out) {
    const u8* p = static_cast<const u8*>(data) + offset / 14 * 8; s64 position = offset % 14; int predictor = context->scale >> 4, scale = context->scale & 15;
    const s16* coefficients = reinterpret_cast<const s16*>(&parameter);
    for (u32 i = 0; i < count; ++i) {
        if (position == 0) { context->scale = p[0]; predictor = context->scale >> 4; scale = context->scale & 15; }
        const u8 byte = p[1 + position / 2]; const int nibble = position % 2 == 0 ? byte >> 4 : byte & 15;
        const int c0 = coefficients[predictor * 2], c1 = coefficients[predictor * 2 + 1];
        const int step = (0x10000 << scale) >> 16; int sample = step * (static_cast<s16>(nibble << 12) >> 1) + context->history[0] * c0 + context->history[1] * c1;
        if (sample > 0x3fffbff) sample = 0x7fff; else if (sample < -0x4000400) sample = -0x8000; else sample = ((sample >> 10) + 1) >> 1;
        context->history[1] = context->history[0]; context->history[0] = sample; out[i] = sample;
        if (++position == 14) { position = 0; p += 8; }
    }
}
// 0x110eab0 _ZN2nn3atk6detail6driver15MultiVoiceTable21GetRequiredMemorySizeEiRKNS0_20OutputBusMixSettingsE
size_t MultiVoiceTable::GetRequiredMemorySize(int count, const OutputBusMixSettings& settings) { const size_t size = OutputBusMix::GetRequiredMemorySize(settings); return (size == 0 ? sizeof(MultiVoice) : sizeof(MultiVoice) + sizeof(OutputBusMix) + size) * count; }
// 0x110eaf0 _ZN2nn3atk6detail6driver15MultiVoiceTable10InitializeEPvmRKNS0_20OutputBusMixSettingsE
void MultiVoiceTable::Initialize(void* buffer, size_t size, const OutputBusMixSettings& settings) {
    if (isInitialized) return;
    const int count = static_cast<int>(size / GetRequiredMemorySize(1, settings)); char* p = static_cast<char*>(buffer);
    for (int i = 0; i < count; ++i) {
        MultiVoice* voice = reinterpret_cast<MultiVoice*>(p); p += sizeof(MultiVoice); OutputBusMix* mix = nullptr;
        if (const size_t mixSize = OutputBusMix::GetRequiredMemorySize(settings)) { mix = new (p) OutputBusMix(); p += sizeof(OutputBusMix); mix->Initialize(p, mixSize, settings); p += mixSize; }
        new (voice) MultiVoice(mix); free.push_back(*voice);
    }
    isInitialized = true;
}
// 0x110ec00 _ZN2nn3atk6detail6driver15MultiVoiceTable8FinalizeEv
void MultiVoiceTable::Finalize() {
    if (!isInitialized) return;
    while (!used.empty()) { MultiVoice& voice = *used.begin(); voice.Stop(); if (voice.callback != nullptr) voice.callback(&voice, MultiVoice::CallbackStatus_Cancel, voice.callbackArgument); voice.Free(); }
    while (!free.empty()) { MultiVoice& voice = *free.begin(); free.begin().node->Unlink(); voice.~MultiVoice(); }
    isInitialized = false;
}
inline int MultiVoiceTable::DropLowest(int channelCount, int priority) {
    int count = 0;
    for (VoiceList::iterator it = used.begin(); it != used.end() && count < channelCount; ++it) { if (it->priority == 255 || it->priority > priority) return 0; count += it->channelCount; }
    if (count < channelCount) return 0;
    int dropped = 0;
    while (dropped < channelCount) {
        MultiVoice* voice = &*used.begin(); const MultiVoice::Callback callback = voice->callback; void* argument = voice->callbackArgument;
        dropped += voice->channelCount; voice->Stop(); voice->Free(); if (callback != nullptr) callback(voice, MultiVoice::CallbackStatus_DropVoice, argument);
    }
    return dropped;
}
// OPEN 0x110ecc0 _ZN2nn3atk6detail6driver15MultiVoiceTable5AllocEiiPFvPNS2_10MultiVoiceENS4_14CallbackStatusEPvES7_: as ChangePriority, which is inlined here
MultiVoice* MultiVoiceTable::Alloc(int channelCount, int priority, MultiVoice::Callback callback, void* argument) {
    if (free.empty() && DropLowest(channelCount, priority) == 0) return nullptr;
    MultiVoice* voice = &*free.begin();
    if (!voice->Alloc(channelCount, priority, callback, argument)) { if (DropLowest(channelCount, priority) == 0) return nullptr; if (!voice->Alloc(channelCount, priority, callback, argument)) return nullptr; }
    voice->priority = priority & 0xff; free.erase(free.iterator_to(*voice));
    VoiceList::iterator it = used.end(); for (; it != used.begin(); it = VoiceList::at(it.node->prev)) { if (VoiceList::at(it.node->prev)->priority <= voice->priority) break; }
    used.insert(it, *voice); return voice;
}
// 0x110efe0 _ZN2nn3atk6detail6driver15MultiVoiceTable13UpdatePlayingEv
void MultiVoiceTable::UpdatePlaying() { for (VoiceList::iterator it = used.begin(); it != used.end();) { MultiVoice& voice = *it++; if (voice.state == 0) voice.UpdateState(); } }
// 0x110f0b0 _ZN2nn3atk6detail6driver15MultiVoiceTable6UpdateEv
void MultiVoiceTable::Update() {
    for (VoiceList::iterator it = used.begin(); it != used.end();) { MultiVoice& voice = *it++; if (voice.state == 0) voice.Calculate(); }
    for (VoiceList::iterator it = used.begin(); it != used.end();) { MultiVoice& voice = *it++; if (voice.state == 0) voice.Update(); }
}
// OPEN 0x110f150 _ZN2nn3atk6detail6driver15MultiVoiceTable14ChangePriorityEPNS2_10MultiVoiceE: the game loads the node before twice in the loop
void MultiVoiceTable::ChangePriority(MultiVoice* voice) {
    used.erase(used.iterator_to(*voice));
    VoiceList::iterator it = used.end(); for (; it != used.begin(); it = VoiceList::at(it.node->prev)) { if (VoiceList::at(it.node->prev)->priority <= voice->priority) break; }
    used.insert(it, *voice);
}
} } } }
