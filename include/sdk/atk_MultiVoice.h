// nn::atk::detail::driver: the voices of the audio renderer (LowLevelVoice), one for each channel of a note, and the group of them (MultiVoice).
// All names are guesses, after the functions' work.
#pragma once
#include "sdk/atk_Channel.h"
namespace nn { namespace audio {
struct VoiceType { enum PlayState { PlayState_Play, PlayState_Stop, PlayState_Pause }; void* p; };
struct BiquadFilterParameter { bool enable; s16 numerator[3], denominator[2]; };
struct WaveBuffer { const void* buffer; size_t size; s32 startSampleOffset, endSampleOffset; bool loop, isEndOfStream; const void* pContext; size_t contextSize; };
bool IsVoiceValid(const VoiceType*); void SetVoicePriority(VoiceType*, int); bool AcquireVoiceSlot(AudioRendererConfig*, VoiceType*, int, int, SampleFormat, int, const void*, size_t); void ReleaseVoiceSlot(AudioRendererConfig*, VoiceType*);
void SetVoiceDestination(AudioRendererConfig*, VoiceType*, SubMixType*); void SetVoiceDestination(AudioRendererConfig*, VoiceType*, FinalMixType*); int GetVoiceNodeId(const VoiceType*);
VoiceType::PlayState GetVoicePlayState(const VoiceType*); void SetVoicePlayState(VoiceType*, VoiceType::PlayState); void SetVoiceVolume(VoiceType*, float); void SetVoicePitch(VoiceType*, float);
void SetVoiceBiquadFilterParameter(VoiceType*, int, const BiquadFilterParameter&); bool AppendWaveBuffer(VoiceType*, const WaveBuffer*); const WaveBuffer* GetReleasedWaveBuffer(VoiceType*);
void SetVoiceMixVolume(VoiceType*, FinalMixType*, float, int, int); void SetVoiceMixVolume(VoiceType*, SubMixType*, float, int, int); bool IsVoiceDroppedFlagOn(const VoiceType*); s64 GetVoicePlayedSampleCount(const VoiceType*);
}
namespace atk {
class OutputReceiver {
public:
    enum Type { Type_SubMix, Type_FinalMix };
    virtual Type GetType() const; virtual int GetChannelCount() const; virtual int GetBusCount() const; virtual void AddReference(int count); virtual bool IsClampEnabled(int bus) const;
    audio::FinalMixType* GetFinalMix() { return &finalMix; } audio::SubMixType* GetSubMix() { return &subMix; }
    UNKNOWN(8, 0x40); audio::FinalMixType finalMix; UNKNOWN(48, 0x50); audio::SubMixType subMix;                                // 0x40, 0x50
};
namespace detail { namespace driver {
enum VoiceState { VoiceState_Play, VoiceState_Stop, VoiceState_Pause };
enum UpdateType { UpdateType_1 = 1, UpdateType_2 };
struct BiquadValue { BiquadFilterCoefficients coefficients; };
struct VoiceMix { enum { Count = 24 }; float volume[Count]; };
struct VoiceParameter {                                                    // 0x78 bytes
    float volume, pitch; VoiceMix mix; bool isLowPassFilterEnabled, isBiquadFilterEnabled; BiquadFilterCoefficients biquad; u16 lowPassFrequency; u8 interpolation;    // 0, 8, 0x68, 0x6a, 0x74, 0x76
};
class alignas(64) LowLevelVoice {                                                      // 0x100 bytes
public:
    AdpcmParameter adpcm; audio::VoiceType voice; bool isUsed, isAcquired; VoiceParameter parameter;         // 0, 0x20, 0x28, 0x2c
    int priority; VoiceState state; int sampleRate; SampleFormat format; u64 position; OutputReceiver* receiver;    // 0xa4, 0xc0
    WaveBuffer* first; WaveBuffer* last; WaveBuffer* appended; void* user; int nodeId;                       // 0xc8, 0xe8
    LowLevelVoice();
    void AppendWaveBuffer(WaveBuffer* buffer); void SetPriority(int value); bool Acquire(); void SetState(VoiceState value);    // 0x110f260, 0x110f290, 0x110f2f0, 0x110f410
    void FreeWaveBuffers();                                                // 0x110f220
    bool IsAudioVoiceValid() const { return audio::IsVoiceValid(&voice); }
    void Release() { if (!isAcquired) return; audio::ReleaseVoiceSlot(HardwareManager::GetInstance().GetConfig(), &voice); isAcquired = false; }
    bool Append(const WaveBuffer* buffer);
    void UpdateParameter(UpdateType type); void UpdatePlay(UpdateType type); void UpdateLowPassFilter(const VoiceParameter& p); void UpdateMix(const VoiceMix& mix, UpdateType type);   // 0x110f480, 0x110f590, 0x110f6d0, 0x110f790
    void UpdateWaveBuffers();                                              // 0x110f9c0
    void UpdatePosition(); void Update(UpdateType type); static int ToAudioPriority(int priority) { return priority == 255 ? 0 : 255 - priority; }
};
class LowLevelVoiceTable {                                                 // HardwareManager's member at 0x538; its short form is LowLevelVoices
public:
    void Initialize(int count, void* buffer); void UpdateState(); void Update(UpdateType type);   // 0x110faf0, 0x110fc00, 0x110fd20
    LowLevelVoice* Alloc(); void Free(LowLevelVoice* voice);               // 0x110fe10, 0x110fe80
    static size_t GetIndex(const LowLevelVoice* voices, const LowLevelVoice* voice) { return (reinterpret_cast<uintptr_t>(voice) - reinterpret_cast<uintptr_t>(voices)) / sizeof(LowLevelVoice); }
    LowLevelVoice* voices; LowLevelVoice** table; int used; int* indexes; int count; std::atomic<int> droppedCount;    // 0, 8, 0x10, 0x18, 0x20, 0x24
};
class ChannelVoice {                                                       // 0xe0 bytes: what the voice of one channel is to do
public:
    ChannelVoice(); ~ChannelVoice(); bool IsAlive() const; bool Alloc(int priority); void Free(); void SetPriority(int value);   // 0x110ff50, 0x110ff60, 0x110ff70, 0x110ff80, 0x1110040, 0x1110080
    void SetState(VoiceState value); void AppendWaveBuffer(WaveBuffer* buffer); void UpdateParameter();      // 0x11100a0, 0x1110130, 0x1110140
    void SetLowPassFilter(bool isEnabled, u16 frequency); void SetBiquadFilter(bool isEnabled, const BiquadFilterCoefficients* c);   // 0x11101d0, 0x11101f0
    int priority; VoiceState state; VoiceParameter parameter; SampleFormat format; int sampleRate; AdpcmParameter adpcm; OutputReceiver* receiver; UNKNOWN(b0, 0xd8); LowLevelVoice* voice;    // 0, 8, 0x80, 0x88, 0xa8, 0xd8
};
class BiquadFilterCallback { public: virtual ~BiquadFilterCallback() {} virtual void GetCoefficients(BiquadFilterCoefficients* out, int type, float value) const = 0; };
class MultiVoice {                                                         // 0x298 bytes
public:
    enum { ChannelCount = 2 }; enum { Flag_Start = 1, Flag_Pause = 2, Flag_Pitch = 4, Flag_Mix = 8, Flag_LowPassFilter = 0x10, Flag_BiquadFilter = 0x20, Flag_Volume = 0x40 };
    enum CallbackStatus { CallbackStatus_FinishWave, CallbackStatus_Cancel, CallbackStatus_DropVoice, CallbackStatus_DropRenderer }; typedef void (*Callback)(MultiVoice* voice, CallbackStatus status, void* argument);
    __attribute__((noinline)) explicit MultiVoice(OutputBusMix* mix); ~MultiVoice();                 // 0x110c8b0, 0x110c940
    bool Alloc(int channelCount, int priority, Callback callback, void* argument); void Free(); void Start(); void Stop(); void UpdateState();    // 0x110c9a0, 0x110cae0, 0x110cb50, 0x110cb70, 0x110cbe0
    void SetPause(bool isPaused); void Calculate(); void Update(); void SetSampleFormat(SampleFormat format); void SetBiquadFilter(int type, float value); void SetPriority(int priority);   // 0x110ccf0, 0x110cd20, 0x110d0b0, 0x110d3a0, 0x110d500, 0x110d560
    __attribute__((noinline)) void CalculateBiquadFilter(); void SetOutputParameterImpl(const ChannelOutputParameter& p, ChannelOutputParameter* out);     // 0x110d000, 0x110d5f0
    void SetOutputBusMixImpl(const BusSends* sends, const BusMix* isUsed, const BusMix* mix, const BusVolumes* volumes);      // 0x110d8c0
    void SetBusMix(const BusMix* isUsed, const BusMix* mix, BusMix* out); void SetOutputBusMix(const OutputBusMix* mix); void SetOutputReceiver(OutputReceiver* receiver);    // 0x110db00, 0x110dc90, 0x110dd40
    void CalculateMix(float* out, const ChannelOutputParameter& parameter, const OutputBusMix* busMix, int channel, u32 device) const;     // 0x110ddc0
    void CalculateVoiceMix(VoiceMix* out, int device, const ChannelOutputParameter& parameter, const OutputBusMix* busMix, const float* mix) const;   // 0x110e390
    enum Side { Side_Both, Side_Left, Side_Right }; void SetSampleRate(int rate); void SetVolume(float value); void SetPitch(float value); void SetPanMode(int mode); void SetPanCurve(int curve); void SetLpfFrequency(float value); void SetOutputLine(u32 value);   // 0x110d420, 0x110d450, 0x110d480, 0x110d4a0, 0x110d4c0, 0x110d4e0, 0x110d5d0
    void SetOutputParameter(const ChannelOutputParameter& p); void SetOutputBusMixVolumes(const BusSends* sends, const BusMix* isUsed, const BusMix* mix, const BusVolumes* volumes); s64 GetPlayPosition() const; void SetSide(Side value);   // 0x110dc80, 0x110dd30, 0x110e760, 0x110e810
    void AppendWaveBuffer(int channel, WaveBuffer* buffer, bool isLast); void SetAdpcmParameter(int channel, const AdpcmParameter& parameter);   // 0x110e820, 0x110e870
    void SetInterpolation(u8 type); static void DecodeAdpcm(s64 offset, AdpcmContext* context, const AdpcmParameter& parameter, const void* data, size_t count, s16* out);   // 0x110e790, 0x110e910
    void CalculatePitch(); void CalculateVolume(); void CalculateMixes(); void CalculateLowPassFilter();
    ChannelVoice voices[ChannelCount]; int side, channelCount; Callback callback; void* callbackArgument; bool isActive, isStarted, isRunning, isPaused, isPausing; WaveBuffer* lastBuffer;   // 0, 0x1c0, 0x1d8, 0x1e0
    u16 flags; u8 biquadType, p1eb; float volume, pitch; int panMode, panCurve; float lowPassFrequency, biquadValue; int priority; u32 outputLine; ChannelOutputParameter output;   // 0x1e8, 0x1ec, 0x1f4, 0x1fc, 0x20c
    UNKNOWN(25c, 0x260); OutputBusMix* outputBusMix; SampleFormat format; int sampleRate; UNKNOWN(270, 0x278); int state; OutputReceiver* receiver; util::IntrusiveListNode link;   // 0x260, 0x278, 0x288
};
class MultiVoiceTable {                                                    // the manager of all of them; a short form is MultiVoiceManager
public:
    static MultiVoiceTable& GetInstance(); size_t GetRequiredMemorySize(int count, const OutputBusMixSettings& settings);    // 0x110ea40, 0x110eab0
    void Initialize(void* buffer, size_t size, const OutputBusMixSettings& settings); void Finalize();   // 0x110eaf0, 0x110ec00
    MultiVoice* Alloc(int channelCount, int priority, MultiVoice::Callback callback, void* argument); void Free(MultiVoice* voice); void UpdateStates(); void SetFlags(u32 flags); void UpdatePlaying(); void Update(); void ChangePriority(MultiVoice* voice);    // 0x110ecc0, 0x110ef40, 0x110efa0, 0x110efe0, 0x110f0b0, 0x110f150
    int DropLowest(int channelCount, int priority);
    typedef util::IntrusiveList<MultiVoice, 0x288> VoiceList; bool isInitialized; VoiceList used, free;      // 0, 8, 0x18
};
} } } }
