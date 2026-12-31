// nn::atk::detail::driver::LowLevelVoice: one voice of the audio renderer, and the table of all of them. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_MultiVoice.h"
namespace nn { namespace atk { namespace detail {
namespace driver {
namespace {
inline float ClampVolume(float value) { const float low = -128.0f, high = 128.0f; return value >= low ? (value < high ? value : high) : low; }
inline float ClampPitch(float value) { const float low = 0.0625f, high = 16.0f; return value > high ? high : (value < low ? low : value); }
}
inline bool LowLevelVoice::Append(const WaveBuffer* buffer) {
    audio::WaveBuffer w; const void* context; size_t contextSize;
    if (format == SampleFormat_DspAdpcm) { context = buffer->context; contextSize = sizeof(AdpcmContext); } else { context = nullptr; contextSize = 0; }
    w.buffer = buffer->address; w.size = buffer->size; w.startSampleOffset = static_cast<s32>(buffer->offset); w.endSampleOffset = static_cast<s32>(buffer->sampleCount); w.loop = buffer->isLoop; w.pContext = context; w.contextSize = contextSize; w.isEndOfStream = true; return audio::AppendWaveBuffer(&voice, &w);
}
    inline LowLevelVoice::LowLevelVoice() : adpcm(), voice(), isUsed(false), isAcquired(false), parameter(),  priority(0), state(VoiceState_Stop), sampleRate(32000), format(SampleFormat_PcmS16), position(0), receiver(nullptr), first(nullptr), last(nullptr), appended(nullptr), user(nullptr), nodeId(0){}
// 0x110f260 _ZN2nn3atk6detail6driver13LowLevelVoice16AppendWaveBufferEPNS2_10WaveBufferE
void LowLevelVoice::AppendWaveBuffer(WaveBuffer* buffer) {
    buffer->next = nullptr; buffer->status = WaveBuffer::Status_Append;
    if (last == nullptr) first = buffer; else last->next = buffer;
    last = buffer;
}
// 0x110f290 _ZN2nn3atk6detail6driver13LowLevelVoice11SetPriorityEi
void LowLevelVoice::SetPriority(int value) { priority = value; if (audio::IsVoiceValid(&voice)) audio::SetVoicePriority(&voice, ToAudioPriority(priority)); }
// 0x110f2f0 _ZN2nn3atk6detail6driver13LowLevelVoice7AcquireEv
bool LowLevelVoice::Acquire() {
    const void* parameters; size_t size; audio::SampleFormat type;switch (format) { case SampleFormat_PcmS16: default: parameters = nullptr; size = 0; type = audio::SampleFormat_PcmInt16; break; case SampleFormat_PcmS8: parameters = nullptr; size = 0; type = audio::SampleFormat_PcmInt8; break; case SampleFormat_DspAdpcm: parameters = &adpcm; size = sizeof(adpcm); type = audio::SampleFormat_Adpcm; break; }const int value = ToAudioPriority(priority);const bool isSuccess = audio::AcquireVoiceSlot(HardwareManager::GetInstance().GetConfig(), &voice, sampleRate, 1, type, value, parameters, size);
    switch (receiver->GetType()) {
    case OutputReceiver::Type_SubMix: audio::SetVoiceDestination(HardwareManager::GetInstance().GetConfig(), &voice, receiver->GetSubMix()); break;
    case OutputReceiver::Type_FinalMix: audio::SetVoiceDestination(HardwareManager::GetInstance().GetConfig(), &voice, receiver->GetFinalMix()); break;
    default: NN_UNEXPECTED_DEFAULT;
    }
    nodeId = audio::GetVoiceNodeId(&voice); return isSuccess;
}
// 0x110f410 _ZN2nn3atk6detail6driver13LowLevelVoice8SetStateENS2_10VoiceStateE
void LowLevelVoice::SetState(VoiceState value) {
    state = value;
    switch (value) {
    case VoiceState_Play: if (!isAcquired) { Acquire(); isAcquired = true; } break;
    case VoiceState_Stop: Release(); break;
    case VoiceState_Pause: break;
    }
}
// 0x110f480 _ZN2nn3atk6detail6driver13LowLevelVoice15UpdateParameterENS2_10UpdateTypeE
void LowLevelVoice::UpdateParameter(UpdateType type) {
    if (!audio::IsVoiceValid(&voice)) return;
    if (state == VoiceState_Stop) return;
    if (state == VoiceState_Pause && audio::GetVoicePlayState(&voice) == audio::VoiceType::PlayState_Play) return;
    audio::SetVoiceVolume(&voice, ClampVolume(parameter.volume)); audio::SetVoicePitch(&voice, ClampPitch(parameter.pitch));
    audio::BiquadFilterParameter filter;
    filter.denominator[0] = parameter.biquad.a1; filter.denominator[1] = parameter.biquad.a2; filter.numerator[0] = parameter.biquad.b0; filter.numerator[1] = parameter.biquad.b1; filter.numerator[2] = parameter.biquad.b2; filter.enable = parameter.isBiquadFilterEnabled;
    audio::SetVoiceBiquadFilterParameter(&voice, 0, filter);
    UpdateLowPassFilter(parameter); UpdateMix(parameter.mix, type);
}
// 0x110f590 _ZN2nn3atk6detail6driver13LowLevelVoice10UpdatePlayENS2_10UpdateTypeE
void LowLevelVoice::UpdatePlay(UpdateType type) {
    WaveBuffer* buffer = first; if (buffer == nullptr) return;
    if (audio::GetVoicePlayState(&voice) == audio::VoiceType::PlayState_Pause) { audio::SetVoicePlayState(&voice, audio::VoiceType::PlayState_Play); return; }
    if (buffer->status == WaveBuffer::Status_Append) {
        Append(buffer); appended = buffer; audio::SetVoicePlayState(&voice, audio::VoiceType::PlayState_Play);
        UpdateMix(parameter.mix, type); buffer->status = WaveBuffer::Status_Play;
    } else if (buffer->status == WaveBuffer::Status_Play) {
        for (WaveBuffer* p = first; p != nullptr; p = p->next) p->status = WaveBuffer::Status_Done;
        first = nullptr; last = nullptr; appended = nullptr;
    }
}
// OPEN 0x110f6d0 _ZN2nn3atk6detail6driver13LowLevelVoice19UpdateLowPassFilterERKNS2_14VoiceParameterE: two stores change places (2 words)
void LowLevelVoice::UpdateLowPassFilter(const VoiceParameter& p) {
    audio::BiquadFilterParameter filter;
    if (p.lowPassFrequency > 0 && p.lowPassFrequency < 16000) {
        const bool isTableUsed = !HardwareManager::GetInstance().isLowPassTableUnused; const int frequency = p.lowPassFrequency;
        const BiquadFilterCoefficients c = isTableUsed ? CalculateLpfCoefficients(frequency, HardwareManager::GetInstance().rendererSampleRate, true) : CalculateLpfCoefficients(frequency, sampleRate, false);
    filter.denominator[1] = c.a2;
    filter.denominator[0] = c.a1;
    filter.numerator[0] = c.b0;
    filter.numerator[1] = c.b1;
    filter.numerator[2] = c.b2;
    } else { filter.numerator[0] = 0; filter.numerator[1] = 0; filter.numerator[2] = 0; filter.denominator[0] = 0; filter.denominator[1] = 0; }
    filter.enable = p.isLowPassFilterEnabled; audio::SetVoiceBiquadFilterParameter(&voice, 1, filter);
}
// 0x110f790 _ZN2nn3atk6detail6driver13LowLevelVoice9UpdateMixERKNS2_8VoiceMixENS2_10UpdateTypeE
void LowLevelVoice::UpdateMix(const VoiceMix& mix, UpdateType type) {
    const int busCount = HardwareManager::GetInstance().isBusUsed ? receiver->GetBusCount() : 1; const int channelCount = receiver->GetChannelCount();
    for (int bus = 0; bus < busCount; ++bus) for (int i = 0; i < channelCount; ++i) {
        const int index = i + bus * receiver->GetChannelCount(); float volume;
        if (type != UpdateType_2 && i > 1) volume = 0.0f; else volume = ClampVolume(mix.volume[index]);
        switch (receiver->GetType()) {
        case OutputReceiver::Type_SubMix: audio::SetVoiceMixVolume(&voice, receiver->GetSubMix(), volume, 0, index); break;
        case OutputReceiver::Type_FinalMix: audio::SetVoiceMixVolume(&voice, receiver->GetFinalMix(), volume, 0, index); break;
        default: NN_UNEXPECTED_DEFAULT;
        }
    }
}
// 0x110f9c0 _ZN2nn3atk6detail6driver13LowLevelVoice17UpdateWaveBuffersEv
void LowLevelVoice::UpdateWaveBuffers() {
    WaveBuffer* buffer = first; if (buffer == nullptr) return;
    if (audio::GetReleasedWaveBuffer(&voice) != nullptr) {
        first = buffer->next; buffer->status = WaveBuffer::Status_Done;
        if (first != nullptr) first->status = WaveBuffer::Status_Play;
        else { last = nullptr; audio::SetVoicePlayState(&voice, audio::VoiceType::PlayState_Stop); }
    }
    if (appended->next != nullptr) { if (Append(appended->next)) appended = appended->next; }
}
inline void LowLevelVoice::UpdatePosition() {
    if (!audio::IsVoiceValid(&voice)) return;
    const audio::VoiceType::PlayState play = audio::GetVoicePlayState(&voice);
    if (state != VoiceState_Play || play != audio::VoiceType::PlayState_Play) return;
    UpdateWaveBuffers();
    if (!isAcquired) return;
    s64 offset = 0; s64 n = audio::GetVoicePlayedSampleCount(&voice);if (first != nullptr) { offset = first->offset; if (first->isLoop) { const s64 length = first->sampleCount - offset; if (n > length) n %= length; } } position = n + offset;
}
inline void LowLevelVoice::Update(UpdateType type) {
    if (!audio::IsVoiceValid(&voice)) return;
    const audio::VoiceType::PlayState play = audio::GetVoicePlayState(&voice);
    switch (state) {
    case VoiceState_Play: if (play != audio::VoiceType::PlayState_Play) UpdatePlay(type); break;
    case VoiceState_Stop: if (play == audio::VoiceType::PlayState_Play) audio::SetVoicePlayState(&voice, audio::VoiceType::PlayState_Stop); break;
    case VoiceState_Pause: if (play == audio::VoiceType::PlayState_Play) audio::SetVoicePlayState(&voice, audio::VoiceType::PlayState_Pause); break;
    }
}
// 0x110faf0 _ZN2nn3atk6detail6driver18LowLevelVoiceTable10InitializeEiPv
void LowLevelVoiceTable::Initialize(int n, void* buffer) {
    count = n; table = static_cast<LowLevelVoice**>(buffer); indexes = reinterpret_cast<int*>(table + n); voices = reinterpret_cast<LowLevelVoice*>((reinterpret_cast<uintptr_t>(indexes + n) + 63) & ~63ull);
    LowLevelVoice* p = voices; for (int i = 0; i < count; ++i, ++p) table[i] = new (p) LowLevelVoice();
    for (int i = 0; i < count; ++i) indexes[i] = -1;
    used = 0;
}
// 0x110fc00 _ZN2nn3atk6detail6driver18LowLevelVoiceTable11UpdateStateEv
void LowLevelVoiceTable::UpdateState() {
    int dropped = 0;
    for (int i = 0; i < used; ++i) {
        const audio::VoiceType* voice = &table[i]->voice;
        if (audio::IsVoiceValid(voice) && audio::IsVoiceDroppedFlagOn(voice) && table[i]->isUsed) { table[i]->isUsed = false; ++dropped; continue; }
        table[i]->UpdatePosition();
    }
    droppedCount.store(dropped, std::memory_order_release);
}
// 0x110fd20 _ZN2nn3atk6detail6driver18LowLevelVoiceTable6UpdateENS2_10UpdateTypeE
void LowLevelVoiceTable::Update(UpdateType type) { for (int i = 0; i < used; ++i) { table[i]->UpdateParameter(type); table[i]->Update(type); } }
// 0x110fe10 _ZN2nn3atk6detail6driver18LowLevelVoiceTable5AllocEv
LowLevelVoice* LowLevelVoiceTable::Alloc() {
    if (used >= count) return nullptr;
    const int index = used; ++used; LowLevelVoice* voice = table[index]; const size_t id = GetIndex(voices, voice); indexes[id] = index;
    voice->priority = 0; voice->isUsed = true; voice->position = 0; voice->receiver = nullptr; voice->sampleRate = 32000; voice->format = SampleFormat_PcmS16; voice->nodeId = 0;
    return voice;
}
// 0x110fe80 _ZN2nn3atk6detail6driver18LowLevelVoiceTable4FreeEPNS2_13LowLevelVoiceE
void LowLevelVoiceTable::Free(LowLevelVoice* voice) {
    for (WaveBuffer* p = voice->first; p != nullptr; p = p->next) p->status = WaveBuffer::Status_Done;
    voice->first = nullptr; voice->last = nullptr; voice->appended = nullptr;
    voice->Release(); voice->user = nullptr; voice->isUsed = false; voice->state = VoiceState_Stop;
    LowLevelVoice* const top = voices; const size_t id = GetIndex(top, voice); const int index = indexes[id], tail = --used; LowLevelVoice* moved = table[tail];
    table[index] = moved; table[tail] = voice; indexes[GetIndex(top, moved)] = index; indexes[id] = -1;
}
} } } }
