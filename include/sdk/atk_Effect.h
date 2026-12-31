// nn::atk: the effects of the sound library (delay, two reverbs, user effects). They wrap the effects of nn::audio, whose names are known
// because they are imported; the atk names follow the public API.
#pragma once
#include "sdk/atk_Result.h"
#include "sdk/base.h"
#include <atomic>
namespace nn {
class TimeSpan {
public:
    static TimeSpan FromMicroSeconds(s64 n) { TimeSpan t; t.ns = n * 1000; return t; }
    static TimeSpan FromMilliSeconds(s64 n) { TimeSpan t; t.ns = n * 1000000; return t; }
    friend bool operator<(const TimeSpan& a, const TimeSpan& b) { return a.ns < b.ns; }
    friend bool operator>(const TimeSpan& a, const TimeSpan& b) { return a.ns > b.ns; }
    s64 ns;
};
namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); }
namespace diag { namespace detail { [[noreturn]] void AbortImpl(const char* condition, const char* function, const char* file, int line); [[noreturn]] void AbortImpl(const char* condition, const char* function, const char* file, int line, const Result* result, const char* format, ...); } }
#define NN_ABORT_UNLESS_RESULT_SUCCESS(x) do { const ::nn::Result r_ = (x); if (r_.IsFailure()) ::nn::diag::detail::AbortImpl("", "", "", 0, &r_, ""); } while (0)
#define NN_ABORT() ::nn::diag::detail::AbortImpl("", "", "", 0)
#define NN_UNEXPECTED_DEFAULT ::nn::detail::UnexpectedDefaultImpl("", "", 0)
namespace os { struct SystemEventType { u64 data[5]; u8 state; }; void DestroySystemEvent(SystemEventType*); void WaitSystemEvent(SystemEventType*); bool TimedWaitSystemEvent(SystemEventType*, TimeSpan); void SleepThread(TimeSpan); struct SystemEvent { SystemEvent() { event.state = 0; } ~SystemEvent() { if (event.state != 0) { DestroySystemEvent(&event); } } SystemEventType event; };
struct MutexType { u64 data[4]; }; void FinalizeMutex(MutexType*) noexcept; void InitializeMutex(MutexType*, bool, int); void LockMutex(MutexType*); void UnlockMutex(MutexType*); }
namespace audio {
struct AudioRendererConfig { u64 data[0x10]; };
struct AudioRendererParameter { int sampleRate, sampleCount, mixBufferCount, subMixCount, voiceCount, sinkCount, effectCount, performanceFrameCount; bool isVoiceDropEnabled; int splitterCount, splitterSendChannelCount, executionMode, renderingDevice; int reserved[3]; };   // 0x40 bytes
struct SubMixType { void* p; }; struct FinalMixType { void* p; };
struct DeviceSinkType { struct DownMixParameter { float coefficient[4]; u64 reserved[6]; }; void* p; }; struct CircularBufferSinkType { void* p; };
int GetSubMixNodeId(const SubMixType*); int GetSinkNodeId(const DeviceSinkType*); int GetSinkNodeId(const CircularBufferSinkType*);
struct AuxType { void* p; }; struct DelayType { void* p; }; struct I3dl2ReverbType { void* p; };
struct ReverbType { enum EarlyMode { Early0, Early1, Early2, Early3, Early4 }; enum LateMode { Late0, Late1, Late2, Late3, Late4 }; void* p; };
size_t GetRequiredBufferSizeForAuxSendReturnBuffer(const AudioRendererParameter*, int, int);
Result AddAux(AudioRendererConfig*, AuxType*, SubMixType*, void*, void*, size_t); Result AddAux(AudioRendererConfig*, AuxType*, FinalMixType*, void*, void*, size_t);
void RemoveAux(AudioRendererConfig*, AuxType*, SubMixType*); void RemoveAux(AudioRendererConfig*, AuxType*, FinalMixType*);
void SetAuxEnabled(AuxType*, bool); void SetAuxInputOutput(AuxType*, const s8*, const s8*, int);
int GetAuxSampleCount(const AuxType*); int GetAuxSampleRate(const AuxType*); int ReadAuxSendBuffer(AuxType*, s32*, int); int WriteAuxReturnBuffer(AuxType*, const s32*, int);
size_t GetRequiredBufferSizeForDelay(TimeSpan, int, int);
Result AddDelay(AudioRendererConfig*, DelayType*, void*, size_t, SubMixType*, TimeSpan, int); Result AddDelay(AudioRendererConfig*, DelayType*, void*, size_t, FinalMixType*, TimeSpan, int);
void RemoveDelay(AudioRendererConfig*, DelayType*, SubMixType*); void RemoveDelay(AudioRendererConfig*, DelayType*, FinalMixType*); bool IsDelayRemovable(const DelayType*);
void SetDelayTime(DelayType*, TimeSpan); void SetDelayInGain(DelayType*, float); void SetDelayFeedbackGain(DelayType*, float); void SetDelayDryGain(DelayType*, float);
void SetDelayLowPassAmount(DelayType*, float); void SetDelayChannelSpread(DelayType*, float); void SetDelayEnabled(DelayType*, bool); void SetDelayInputOutput(DelayType*, const s8*, const s8*, int);
size_t GetRequiredBufferSizeForI3dl2Reverb(int, int);
Result AddI3dl2Reverb(AudioRendererConfig*, I3dl2ReverbType*, void*, size_t, SubMixType*, int); Result AddI3dl2Reverb(AudioRendererConfig*, I3dl2ReverbType*, void*, size_t, FinalMixType*, int);
void RemoveI3dl2Reverb(AudioRendererConfig*, I3dl2ReverbType*, SubMixType*); void RemoveI3dl2Reverb(AudioRendererConfig*, I3dl2ReverbType*, FinalMixType*); bool IsI3dl2ReverbRemovable(const I3dl2ReverbType*);
void SetI3dl2ReverbRoomGain(I3dl2ReverbType*, float); void SetI3dl2ReverbRoomHfGain(I3dl2ReverbType*, float); void SetI3dl2ReverbLateReverbDecayTime(I3dl2ReverbType*, TimeSpan);
void SetI3dl2ReverbLateReverbHfDecayRatio(I3dl2ReverbType*, float); void SetI3dl2ReverbReflectionsGain(I3dl2ReverbType*, float); void SetI3dl2ReverbReflectionDelayTime(I3dl2ReverbType*, TimeSpan);
void SetI3dl2ReverbReverbGain(I3dl2ReverbType*, float); void SetI3dl2ReverbLateReverbDelayTime(I3dl2ReverbType*, TimeSpan); void SetI3dl2ReverbLateReverbDiffusion(I3dl2ReverbType*, float);
void SetI3dl2ReverbLateReverbDensity(I3dl2ReverbType*, float); void SetI3dl2ReverbHfReference(I3dl2ReverbType*, float); void SetI3dl2ReverbDryGain(I3dl2ReverbType*, float);
void SetI3dl2ReverbEnabled(I3dl2ReverbType*, bool); void SetI3dl2ReverbInputOutput(I3dl2ReverbType*, const s8*, const s8*, int);
size_t GetRequiredBufferSizeForReverb(int, int);
Result AddReverb(AudioRendererConfig*, ReverbType*, void*, size_t, SubMixType*, int); Result AddReverb(AudioRendererConfig*, ReverbType*, void*, size_t, FinalMixType*, int);
void RemoveReverb(AudioRendererConfig*, ReverbType*, SubMixType*); void RemoveReverb(AudioRendererConfig*, ReverbType*, FinalMixType*); bool IsReverbRemovable(const ReverbType*);
void SetReverbEarlyMode(ReverbType*, ReverbType::EarlyMode); void SetReverbEarlyGain(ReverbType*, float); void SetReverbPredelayTime(ReverbType*, TimeSpan); void SetReverbLateMode(ReverbType*, ReverbType::LateMode);
void SetReverbLateGain(ReverbType*, float); void SetReverbDecayTime(ReverbType*, TimeSpan); void SetReverbHighFrequencyDecayRatio(ReverbType*, float); void SetReverbColoration(ReverbType*, float);
void SetReverbReverbGain(ReverbType*, float); void SetReverbOutGain(ReverbType*, float); void SetReverbDryGain(ReverbType*, float); void SetReverbEnabled(ReverbType*, bool);
void SetReverbInputOutput(ReverbType*, const s8*, const s8*, int);
bool AcquireSubMix(AudioRendererConfig*, SubMixType*, int, int); void ReleaseSubMix(AudioRendererConfig*, SubMixType*); void SetSubMixVolume(SubMixType*, float);
void SetSubMixMixVolume(SubMixType*, SubMixType*, float, int, int); void SetSubMixMixVolume(SubMixType*, FinalMixType*, float, int, int);
void SetSubMixDestination(AudioRendererConfig*, SubMixType*, SubMixType*); void SetSubMixDestination(AudioRendererConfig*, SubMixType*, FinalMixType*);
struct AudioRendererHandle { u64 handle; void* context; }; struct MemoryPoolType { void* p; }; enum MemoryPoolState { MemoryPoolState_Invalid, MemoryPoolState_Attached, MemoryPoolState_RequestDetach, MemoryPoolState_Detached };
enum SampleFormat { SampleFormat_Invalid, SampleFormat_PcmInt8, SampleFormat_PcmInt16, SampleFormat_PcmInt24, SampleFormat_PcmInt32, SampleFormat_PcmFloat, SampleFormat_Adpcm };
void InitializeAudioRendererParameter(AudioRendererParameter*); bool IsValidAudioRendererParameter(const AudioRendererParameter&); size_t GetAudioRendererWorkBufferSize(const AudioRendererParameter&); size_t GetAudioRendererConfigWorkBufferSize(const AudioRendererParameter&);
size_t GetRequiredBufferSizeForCircularBufferSink(const AudioRendererParameter*, int, int, SampleFormat); size_t ReadCircularBufferSink(CircularBufferSinkType*, void*, size_t); Result AddCircularBufferSink(AudioRendererConfig*, CircularBufferSinkType*, FinalMixType*, const s8*, int, void*, size_t, SampleFormat);
bool AcquireMemoryPool(AudioRendererConfig*, MemoryPoolType*, void*, size_t); bool RequestAttachMemoryPool(MemoryPoolType*); MemoryPoolState GetMemoryPoolState(const MemoryPoolType*); bool RequestDetachMemoryPool(MemoryPoolType*); void ReleaseMemoryPool(AudioRendererConfig*, MemoryPoolType*);
Result RequestUpdateAudioRenderer(AudioRendererHandle, const AudioRendererConfig*); Result ExecuteAudioRendererRendering(AudioRendererHandle); u64 GetAudioRendererElapsedFrameCount(const AudioRendererConfig*); size_t GetRequiredBufferSizeForPerformanceFrames(const AudioRendererParameter&);
Result OpenAudioRenderer(AudioRendererHandle*, os::SystemEvent*, const AudioRendererParameter&, void*, size_t); void InitializeAudioRendererConfig(AudioRendererConfig*, const AudioRendererParameter&, void*, size_t);
Result AddDeviceSink(AudioRendererConfig*, DeviceSinkType*, FinalMixType*, const s8*, int, const char*); void SetDownMixParameter(DeviceSinkType*, const DeviceSinkType::DownMixParameter*); void SetDownMixParameterEnabled(DeviceSinkType*, bool); Result StartAudioRenderer(AudioRendererHandle); void StopAudioRenderer(AudioRendererHandle); void CloseAudioRenderer(AudioRendererHandle);
bool AcquireFinalMix(AudioRendererConfig*, FinalMixType*, int);
}
namespace atk {
enum ChannelIndex : u32 { ChannelIndex_FrontLeft, ChannelIndex_FrontRight, ChannelIndex_RearLeft, ChannelIndex_RearRight, ChannelIndex_FrontCenter, ChannelIndex_Lfe };
class EffectBase; class EffectAux;
typedef util::IntrusiveList<EffectBase, 8> EffectList; typedef util::IntrusiveList<EffectAux, 8> EffectAuxList;
// The members of the mixers are guesses.
class OutputMixer {                                                        // table 0x1c54858, 0x39 bytes
public:
    enum Type { Type_SubMix, Type_FinalMix };
    OutputMixer();
    virtual Type GetType() const = 0; virtual int GetChannelCount() const = 0; virtual int GetBusCount() const = 0; virtual void AddReferenceCount(int count) = 0;
    virtual void V20(); virtual void AddEffectImpl(EffectBase* effect, int bus, void* buffer, size_t size); virtual void AddEffectImpl(EffectAux* effect, int bus, void* buffer, size_t size);    // 0x28, 0x30
    static size_t GetRequiredMemorySize(int busCount, bool isEffectEnabled); void Initialize(int busCount, bool isEffectEnabled, void* buffer, size_t size); void Finalize();
    bool HasEffect(int bus); bool AppendEffect(EffectBase* effect, int bus, void* buffer, size_t size); bool ClearEffect(int bus);
    void UpdateEffectAux(); void OnChangeOutputMode();
    void RemoveEffectImpl(EffectBase* effect, int bus); void RemoveEffectImpl(EffectAux* effect, int bus); void ClearEffectImpl(int bus);
    os::MutexType effectMutex; EffectList* effectList; EffectAuxList* effectAuxList; bool isEffectEnabled;   // 8, 0x28, 0x30, 0x38
};
struct OutputVolume {                                                      // 0x14 bytes
    OutputVolume() { isChanged = false; wasMuted = false; isMuted = false; counter = 0; origin = 1.0f; frame = 0; target = 1.0f; }
    void SetValue(float value, int time) { isChanged = true; origin = GetValue(); target = value; frame = time; counter = 0; }
    void SetMute(bool value) { isChanged = true; isMuted = value; }
    float GetValue() const { if (counter >= frame) return target; return origin + (target - origin) * counter / frame; }
    float GetVolume() const { return isMuted ? 0.0f : GetValue(); }
    bool Update() {
        const bool changed = isChanged; isChanged = false;
        if (counter < frame) { ++counter; return true; }
        if (isMuted != wasMuted) { wasMuted = isMuted; return true; }
        return changed;
    }
    float origin, target; int frame, counter; bool isMuted, wasMuted, isChanged;
};
struct SubMixParameter {                                                   // 0x38 bytes
    SubMixParameter() : busCount(0), channelCount(0), destinationBusCount(0), destinationChannelCount(0), destination(nullptr), isEffectEnabled(true) { for (int i = 0; i < 24; ++i) isUserEffectEnabled[i] = true; }
    int busCount, channelCount, destinationBusCount, destinationChannelCount; OutputMixer* destination; bool isEffectEnabled; bool isUserEffectEnabled[24];
};
class OutputReceiver;
class SubMix : public OutputMixer {                                        // table 0x1c54928, 0xf8 bytes
public:
    SubMix();
    virtual Type GetType() const; virtual int GetChannelCount() const; virtual int GetBusCount() const; virtual void AddReferenceCount(int count);
    virtual void AddEffectImpl(EffectBase* effect, int bus, void* buffer, size_t size); virtual void AddEffectImpl(EffectAux* effect, int bus, void* buffer, size_t size);
    static size_t GetRequiredMemorySize(int busCount, int channelCount, int destinationBusCount, int destinationChannelCount, bool isEffectEnabled, bool unused);
    bool Initialize(int busCount, int channelCount, int destinationBusCount, int destinationChannelCount, bool isEffectEnabled, bool unused, void* buffer, size_t size);
    bool Initialize(const SubMixParameter& parameter, void* buffer, size_t size, bool unused); void Finalize();
    void Update(); void UpdateMixVolume(int bus); void UpdateMixVolume(int bus, int channel, int destinationBus, int destinationChannel);
    void UpdateMixVolumeForChannel(int channel); void SetMixVolume(int bus, int channel, int destinationBus, int destinationChannel, float value);
    void SetDestination(OutputMixer* mixer); void SetDestinationImpl(); void SetSend(int bus, int destinationBus, float send);
    void SetBusVolume(int bus, float volume, int time); void SetBusMute(int bus, bool isMuted); bool IsUserEffectEnabled(int bus) const; void SetUserMuteEnabled(bool value);
    void SetMuteForChannels(const ChannelIndex* index, int count, int bus);
    audio::SubMixType* GetAudioSubMix() { return &mix; }
    util::IntrusiveListNode link; audio::SubMixType mix; std::atomic<int> referenceCount; OutputMixer* destination;      // 0x40, 0x50, 0x58, 0x60
    OutputVolume* busVolume; OutputVolume* channelVolume; OutputVolume volume; bool* isUserEffectEnabled; float** mixVolume;    // 0x68, 0x70, 0x78, 0x90, 0x98
    int channelCount, busCount, destinationChannelCount;                                                                // 0xa0
    os::MutexType volumeMutex, destinationMutex; bool isAvailable, isUserMuteEnabled, hasDestination;                   // 0xb0, 0xd0, 0xf0
};
class FinalMix : public OutputMixer {                                      // table 0x1c54858 
public:
    FinalMix() {} static size_t GetRequiredMemorySize(bool isEffectEnabled); void Finalize(audio::AudioRendererConfig* config);   // 0x11177c0, 0x11178b0
    virtual Type GetType() const; virtual int GetChannelCount() const; virtual int GetBusCount() const; virtual void AddReferenceCount(int count);
    bool Initialize(audio::AudioRendererConfig* config, int channels, bool isEffectEnabled, void* buffer, size_t size);   // 0x11177d0
    audio::FinalMixType* GetAudioFinalMix() { return &mix; }
    UNKNOWN(3c, 0x40); audio::FinalMixType mix; std::atomic<int> referenceCount; int channelCount;       // 0x40, 0x48, 0x4c
};
namespace detail { namespace driver {
class BiquadFilterCallback;
class LowLevelVoices { public: LowLevelVoices(); static size_t GetRequiredMemorySize(int count); void Initialize(int count, void* buffer, size_t size); void Finalize(); void Prepare(u32 value); void Update(u32 value); u64 p0, voices; int count; u64 p18; int p20, p24; };   // 0x28 bytes; 0x110fac0, 0x110fad0, 0x110faf0, 0x110fbe0, 0x110fc00, 0x110fd20, guesses
class LowLevelVoiceTable;
class HardwareManager {
public:
    static HardwareManager& GetInstance();                                     // 0x10e4960
    HardwareManager(); ~HardwareManager(); OutputReceiver* GetSubMixReceiver(int index);   // 0x10f0c50, 0x10e49e0, 0x10f2660
    OutputReceiver* GetFinalMix() { return reinterpret_cast<OutputReceiver*>(&finalMix); }
    void StopRecording();                                                  // 0x10f17c0, a guess
    // The names from here to GetUpdateCount are guesses.
    u64 GetElapsedFrameCount();                                            // 0x10f1810
    Result RequestUpdate();                                                // 0x10f1490
    void UpdateRecorder();                                                 // 0x10f1180
    void UpdateEffects();                                                  // 0x10f2370
    void FinishSubMixes();                                                 // 0x10f24f0
    bool WaitForEvent(TimeSpan time);                                      // 0x10f2560
    SubMix* GetSubMix(int index);                                          // 0x10f2710
    int GetSubMixCount();                                                  // 0x10f27c0
    audio::AudioRendererConfig* GetConfig() { return reinterpret_cast<audio::AudioRendererConfig*>(config); }
    float GetOutputVolume() const;                                         // 0x10f27f0, a guess
    int GetOutputChannelCount() const;                                     // 0x10f1160
    int GetInterpolation() const { return interpolation; }
    void AddSubMix(SubMix* mix); void RemoveSubMix(SubMix* mix);           // 0x10f2570, 0x10f25d0
    void Lock() { mutex.Lock(); }
    void Unlock() { mutex.Unlock(); }
    u64 GetUpdateCount() const { return updateCount; }
    enum OutputDevice { OutputDevice_Main, OutputDevice_Drc }; enum { SubMixCount = 3, BiquadFilterCount = 128, DeviceCount = 2 };
    struct Parameter {                                                     // 0x2c bytes, the names are guesses
        Parameter() : sampleRate(48000), effectCount(10), voiceCount(0x60), recordingSampleCount(8), subMixCount(1), mixBufferCount(30), isProfilerEnabled(false), isStereoSubMixUsed(false), isAdditionalSubMixUsed(false), isEffectEnabled(true), isRecordingEnabled(false), isBufferSinkEnabled(false), isSubMixUsed(true), isStereo(false),
            isMemoryPoolAttachChecked(true), isVoiceDropEnabled(false), isDownMixEnabled(false), isLowPassTableUnused(false), isUserMuteEnabled(false), isEffectMuteUpdated(false), isFrontBypass(false), isManualExecution(false), isAdditionalEffect(false), isRendererErrorChecked(false) {}
        void SetMixCounts(bool isStereo, bool isEffectUsed, bool isEffectUsedForAdditional, bool isSubMixUsed, bool isStereoSubMixUsed, bool isAdditionalSubMixUsed, int subMixCount, int mixBufferCount);   // 0x10f0b90
        u32 sampleRate; int effectCount, voiceCount; u32 recordingSampleCount; int subMixCount, mixBufferCount; bool isProfilerEnabled, isStereoSubMixUsed, isAdditionalSubMixUsed, isEffectEnabled, isRecordingEnabled, isBufferSinkEnabled, isSubMixUsed, isStereo;   // 0x18..0x1f
        bool isMemoryPoolAttachChecked, isVoiceDropEnabled, isDownMixEnabled, isLowPassTableUnused, isUserMuteEnabled, isEffectMuteUpdated, isFrontBypass, isManualExecution, isAdditionalEffect, isRendererErrorChecked;   // 0x20..0x29
    };
    SubMix* FindSubMix(int index); static void SetupRendererParameter(audio::AudioRendererParameter* p, const Parameter& parameter);
    size_t GetRequiredMemorySize(const Parameter& parameter); size_t GetRequiredVoiceMemorySize(int voiceCount); size_t GetRequiredRecordingMemorySize(const Parameter& parameter); size_t GetRequiredBufferSinkMemorySize(const Parameter& parameter);   // 0x10f0e00, 0x10f0fd0, 0x10f0fe0, 0x10f1030
    size_t GetCircularBufferSize(const Parameter& parameter); size_t GetRequiredPerformanceMemorySize(const Parameter& parameter);   // 0x10f1050, 0x10f1820
    Result Initialize(void* buffer, size_t size, void* voiceBuffer, size_t voiceBufferSize, void* sinkBuffer, size_t sinkBufferSize, const Parameter& parameter); void Finalize();   // 0x10f1910, 0x10f2100
    void StartRecording(); void StartBufferSink(bool isForced); void AttachMemoryPool(audio::MemoryPoolType* pool, void* p, size_t size, bool isWait); void DetachMemoryPool(audio::MemoryPoolType* pool, bool isWait);   // 0x10f1220, 0x10f12c0, 0x10f1370, 0x10f1540
    void SetOutputMode(int mode, OutputDevice device); void SetBusVolume(float volume, int bus, int time, int subMix);   // 0x10f2040, 0x10f2870
    int GetChannelCount() const { return isStereo ? 2 : 6; } audio::MemoryPoolState GetMemoryPoolState(const audio::MemoryPoolType* pool) const { GetInstance().Lock(); const audio::MemoryPoolState state = audio::GetMemoryPoolState(pool); GetInstance().Unlock(); return state; }
    void ExecuteRendering() { NN_ABORT_UNLESS_RESULT_SUCCESS(audio::ExecuteAudioRendererRendering(handle)); }
    struct Volume {                                                        // moves to its target over some frames, 0x10 bytes
        Volume() : origin(0.0f), target(0.0f), frame(0), counter(0) {} void InitValue(float value) { origin = value; target = value; frame = 0; counter = 0; }
        float GetValue() const { if (counter >= frame) { return target; } return origin + (target - origin) * counter / frame; } float origin, target; int frame, counter;
    };
    struct Mutex { Mutex() { os::InitializeMutex(&mutex, true, 0); } ~Mutex() { os::FinalizeMutex(&mutex); } void Lock() { os::LockMutex(&mutex); } void Unlock() { os::UnlockMutex(&mutex); } os::MutexType mutex; };
    bool isInitialized; audio::AudioRendererHandle handle;                 // 0, 8
    u64 config[0x10]; os::SystemEvent updateEvent; int p_c8;               // 0x18, 0x98, 0xc8
    std::atomic<u64> updateCount;   // 0xd0
    void* rendererBuffer; void* configBuffer;                              // 0xd8, 0xe0
    u32 modes[1], finalModes[1];    // 0xe8, one for each output device, guesses
    int interpolation; Volume masterVolume, outputVolume; class BiquadFilterCallback* biquadFilters[BiquadFilterCount]; bool lineDevices[32];   // 0xf0, 0xf4, 0x104, 0x118, 0x518, guesses
    LowLevelVoices voices;          // 0x538
    FinalMix finalMix; SubMix subMixes[SubMixCount]; util::IntrusiveList<SubMix, 0x40> subMixList; Mutex subMixListMutex;   // 0x560, 0x5b0, 0x898, 0x8a8
    union { audio::AudioRendererParameter rendererParameter; struct { int rendererSampleRate; u32 rendererSampleCount; }; };   // 0x8c8
    audio::DeviceSinkType deviceSink; void* p910[10];   // 0x908
    bool isBusUsed, extraSubMixes, hasExtraSubMix, hasAdditionalSubMix, isStereo, isMemoryPoolAttachChecked, isLowPassTableUnused, isRendererErrorChecked;   // 0x960, 0x966
    Mutex mutex, effectMutex, m9a8, m9c8, m9e8;            // 0x968, 0x988
    audio::CircularBufferSinkType recordingSink; int recordingState; audio::MemoryPoolType recordingPool; void* recordingBuffer; bool isRecordingPaused; void* recordingReadBuffer; size_t recordingBufferSize; class Recorder* recorder;   // 0xa08, 0xa10, 0xa18, 0xa20, 0xa28, 0xa30, 0xa38, 0xa40
    audio::CircularBufferSinkType bufferSink; audio::MemoryPoolType bufferSinkPool; void* bufferSinkBuffer; size_t bufferSinkSize; int bufferSinkState; bool isEffectMuteUpdated, isFrontBypass, isManualExecution;   // 0xa48, 0xa50, 0xa58, 0xa60, 0xa68, 0xa6c..0xa6e
};
} }

class EffectBase {                                                         // table 0x1c54388
public:
    enum ChannelMode { ChannelMode_1Ch, ChannelMode_2Ch, ChannelMode_4Ch, ChannelMode_6Ch };
    enum SampleRate { SampleRate_32000, SampleRate_48000 };
    EffectBase();
    virtual ~EffectBase() {}
    virtual size_t GetRequiredMemSize() const = 0;
    virtual bool AddEffect(audio::AudioRendererConfig* config, OutputMixer* mixer) = 0;
    virtual void SetChannel(const s8* send, const s8* back, int sendCount, int backCount) = 0;
    virtual void RemoveEffect(audio::AudioRendererConfig* config, OutputMixer* mixer) = 0;
    virtual bool IsRemovable() const = 0;
    virtual void V38();
    virtual void GetChannel(ChannelIndex* out, int count) const = 0;
    virtual int V48() const;
    virtual void V50();
    virtual void SetEffectBuffer(void* memory, size_t size);
    static int ConvertChannelModeToInt(ChannelMode mode);
    static int ConvertSampleRateToInt(SampleRate rate) { switch (rate) { case SampleRate_32000: return 32000; case SampleRate_48000: return 48000; default: NN_UNEXPECTED_DEFAULT; } }
    bool SetSampleRate(SampleRate rate); SampleRate GetSampleRate() const;
    util::IntrusiveListNode link;   // 8
    bool active;                    // 0x18
    SampleRate sampleRate;          // 0x1c
    void* buffer; size_t bufferSize;   // 0x20
};
class EffectDelay : public EffectBase {                                    // table 0x1c54408
public:
    EffectDelay();
    virtual ~EffectDelay();
    virtual size_t GetRequiredMemSize() const; virtual bool AddEffect(audio::AudioRendererConfig*, OutputMixer*); virtual void SetChannel(const s8*, const s8*, int, int);
    virtual void RemoveEffect(audio::AudioRendererConfig*, OutputMixer*); virtual bool IsRemovable() const; virtual void GetChannel(ChannelIndex*, int) const; virtual int V48() const;
    TimeSpan GetMaxDelayTime() const { return maxDelayTime; }
    static TimeSpan GetDefaultMaxDelay(); static TimeSpan GetDefaultDelay();
    bool SetMaxDelayTime(TimeSpan value); void SetDelayTime(TimeSpan value); void SetInGain(float value); void SetFeedbackGain(float value); void SetDryGain(float value);
    void SetLowPassAmount(float value); void SetChannelSpread(float value); void SetEnabled(bool value);
    bool SetChannelMode(ChannelMode mode); bool SetChannelMode(ChannelMode mode, const ChannelIndex* index);
    TimeSpan maxDelayTime, delayTime;                                      // 0x30
    float inGain, feedbackGain, dryGain, lowPassAmount, channelSpread;     // 0x40
    bool enabled;                                                          // 0x54
    std::atomic<u64> count;                                                // 0x58
    audio::DelayType effect;                                               // 0x60
    ChannelMode channelMode; ChannelIndex channelIndex[6];                 // 0x68
};
class EffectI3dl2Reverb : public EffectBase {                              // table 0x1c54498
public:
    EffectI3dl2Reverb();
    virtual ~EffectI3dl2Reverb();
    virtual size_t GetRequiredMemSize() const; virtual bool AddEffect(audio::AudioRendererConfig*, OutputMixer*); virtual void SetChannel(const s8*, const s8*, int, int);
    virtual void RemoveEffect(audio::AudioRendererConfig*, OutputMixer*); virtual bool IsRemovable() const; virtual void GetChannel(ChannelIndex*, int) const; virtual int V48() const;
    static TimeSpan GetDefaultDecay(); static TimeSpan GetDefaultReflection(); static TimeSpan GetDefaultLateDelay();
    void SetRoomGain(float value); void SetRoomHfGain(float value); void SetLateReverbDecayTime(TimeSpan value); void SetLateReverbHfDecayRatio(float value); void SetReflectionsGain(float value);
    void SetReflectionDelayTime(TimeSpan value); void SetReverbGain(float value); void SetLateReverbDelayTime(TimeSpan value); void SetLateReverbDiffusion(float value);
    void SetLateReverbDensity(float value); void SetHfReference(float value); void SetDryGain(float value); void SetEnabled(bool value);
    bool SetChannelMode(ChannelMode mode); bool SetChannelMode(ChannelMode mode, const ChannelIndex* index);
    float roomGain, roomHfGain; TimeSpan lateReverbDecayTime;              // 0x30
    float lateReverbHfDecayRatio, reflectionsGain; TimeSpan reflectionDelayTime;   // 0x40
    float reverbGain; TimeSpan lateReverbDelayTime;                        // 0x50
    float lateReverbDiffusion, lateReverbDensity, hfReference, dryGain;    // 0x60
    bool enabled;                                                          // 0x70
    std::atomic<u64> count;                                                // 0x78
    audio::I3dl2ReverbType effect;                                         // 0x80
    ChannelMode channelMode; ChannelIndex channelIndex[6];                 // 0x88
};
class EffectReverb : public EffectBase {                                   // table 0x1c54528
public:
    enum EarlyMode { Early0, Early1, Early2, Early3, Early4 }; enum LateMode { Late0, Late1, Late2, Late3, Late4 };
    EffectReverb();
    virtual ~EffectReverb();
    virtual size_t GetRequiredMemSize() const; virtual bool AddEffect(audio::AudioRendererConfig*, OutputMixer*); virtual void SetChannel(const s8*, const s8*, int, int);
    virtual void RemoveEffect(audio::AudioRendererConfig*, OutputMixer*); virtual bool IsRemovable() const; virtual void GetChannel(ChannelIndex*, int) const; virtual int V48() const;
    static TimeSpan GetDefaultPredelay(); static TimeSpan GetDefaultDecay();
    void SetEarlyMode(EarlyMode value); void SetEarlyGain(float value); void SetPredelayTime(TimeSpan value); void SetLateMode(LateMode value); void SetLateGain(float value); void SetDecayTime(TimeSpan value);
    void SetHighFrequencyDecayRatio(float value); void SetColoration(float value); void SetReverbGain(float value); void SetOutGain(float value); void SetDryGain(float value); void SetEnabled(bool value);
    bool SetChannelMode(ChannelMode mode); bool SetChannelMode(ChannelMode mode, const ChannelIndex* index);
    EarlyMode earlyMode; float earlyGain; TimeSpan predelayTime;           // 0x30
    LateMode lateMode; float lateGain; TimeSpan decayTime;                 // 0x40
    float highFrequencyDecayRatio, coloration, reverbGain, outGain, dryGain;   // 0x50
    bool enabled;                                                          // 0x64
    std::atomic<u64> count;                                                // 0x68
    audio::ReverbType effect;                                              // 0x70
    ChannelMode channelMode; ChannelIndex channelIndex[6];                 // 0x78
};
// An effect the game computes itself.
class EffectAux {
public:
    struct Info { int sampleCount, sampleRate, frameCount, channelCount, readCount; u32 user; };
    virtual ~EffectAux();
    virtual bool Initialize(); virtual void Finalize(); virtual void OnChangeOutputMode();
    virtual void OnUpdate(s32* samples, const Info& info);                 // 0x28
    bool AddEffect(audio::AudioRendererConfig* config, const audio::AudioRendererParameter* parameter, OutputMixer* mixer);
    void SetChannel(const s8* send, const s8* back, int sendCount, int backCount); void RemoveEffect(audio::AudioRendererConfig* config, OutputMixer* mixer); void GetChannel(ChannelIndex* out, int count) const;
    void SetEffectBuffer(void* memory, size_t size); void Update();
    util::IntrusiveListNode link;   // 8
    audio::AuxType effect;          // 0x18
    std::atomic<u64> count;         // 0x20
    int frameCount, channelCount;   // 0x28
    bool active, enabled;           // 0x30
    void* buffer; size_t bufferSize; s32* samples;   // 0x38
    ChannelIndex channelIndex[6];   // 0x50
};
} }
