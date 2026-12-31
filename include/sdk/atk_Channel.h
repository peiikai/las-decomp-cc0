// nn::atk::detail::driver::Channel: one sounding note, and the manager of all of them. The member names are guesses, after the functions' work.
#pragma once
#include "sdk/atk_Curve.h"
#include "sdk/atk_Util.h"
namespace nn { namespace atk {
struct MixParameter {
    MixParameter() { bass = 1.0f; center = 1.0f; rear[1] = 1.0f; rear[0] = 1.0f; front[1] = 1.0f; front[0] = 1.0f; }
    float front[2], rear[2], center, bass;
};
struct OutputBusMixSettings { bool isMixUsed, isVolumeUsed; int busCount; };
struct BusSends { float Get(int i) const { return i < count ? values[i] : 0.0f; } const float* values; int count; };
struct BusFlags { u8 Get(int i) const { return i < count ? flags[i] : 0; } void Set(int i, u8 b) { if (i < count) flags[i] = b; } u8* flags; int count; };
struct BusMix { bool IsUsed() const { return isUsed != 0; } float volumes[2][24]; u8 isUsed; BusFlags buses; };                            // 0xc0, 0xc8, 0xd0
struct BusVolumes { bool IsUsed() const { return isUsed != 0; } BusFlags mute; u8 isUsed; float volume; };    // 0x10, 0x14
class OutputBusMix {                                                       // 0x18 bytes: what the program sets for each bus
public:
    static size_t GetRequiredMemorySize(const OutputBusMixSettings& settings);   // 0x10eb670
    void Initialize(void* buffer, size_t size, const OutputBusMixSettings& settings); void Reset(); void* GetBuffer() const;   // 0x10eb6e0, 0x10eb800, 0x10eb870
    const BusSends* GetSends() const; float GetSend(int bus) const; bool HasSends() const; void SetSend(int bus, float value);   // 0x10eb8a0, 0x10eb8b0, 0x10eb8e0, 0x10eb8f0
    BusMix* GetMix(); const BusMix* GetMix() const; float GetVolume(int channel, int index) const; const BusMix* GetMixVolumes() const;   // 0x10eb920, 0x10eb930, 0x10eb940, 0x10eb960
    bool IsEnabled() const; bool IsUsed(int bus) const; bool IsMixUsed() const;    // 0x10eb980, 0x10eb9a0, 0x10eb9d0
    BusVolumes* GetVolumes(); const BusVolumes* GetVolumes() const; float GetMasterVolume() const; bool IsMuted(int bus) const; bool HasVolumes() const; bool IsVolumeUsed() const;   // 0x10eb9e0, 0x10eb9f0, 0x10eba00, 0x10eba20, 0x10eba50, 0x10eba60
    void SetEnabled(bool b); void SetUsed(int bus, bool b); void SetMasterVolume(float value); void SetVolumeUsed(bool b); void SetMute(int bus, u8 value) { BusVolumes* const p = GetVolumes(); if (bus >= 0) { p->mute.Set(bus, value); } }   // 0x10eb990, 0x10eb9b0, 0x10eba10, 0x10eba80
    OutputBusMix& operator=(const OutputBusMix& source);                   // 0x10ebaa0
    BusSends* sends; BusMix* mix; BusVolumes* volumes;
};
void SetBusMixVolumes(OutputBusMix* mix, const void* volumes);             // 0x10eb970
namespace detail {
struct AdpcmParameter { struct Pair { u16 first, second; }; Pair coefficients[8]; };
struct AdpcmContext { u16 scale; s16 history[2]; };
struct alignas(64) AlignedAdpcmContext { AdpcmContext context; };
struct WaveInfo {                                                          // 0x30 bytes and 0x38 for each channel
    struct ChannelData { const void* address; int size; AdpcmParameter parameter; AdpcmContext context, loopContext; };
    SampleFormat format; bool isLoop; int channelCount, sampleRate; size_t loopStart, loopEnd, originalLoopStart; s64 dataSize; ChannelData channel[2];
};
namespace driver {
struct WaveBuffer {                                                        // 0x40 bytes
    enum Status { Status_Free, Status_Append, Status_Play, Status_Done };
    WaveBuffer() : address(nullptr), size(0), sampleCount(0), offset(0), context(nullptr), user(nullptr), isLoop(false), status(Status_Free), next(nullptr) {}
    void Initialize() { address = nullptr; size = 0; sampleCount = 0; offset = 0; context = nullptr; user = nullptr; isLoop = false; status = Status_Free; next = nullptr; }
    const void* address; size_t size, sampleCount, offset; const AdpcmContext* context; void* user; bool isLoop; Status status; WaveBuffer* next;
};
struct ChannelOutputParameter {                                            // 0x50 bytes
    ChannelOutputParameter() {}
    float volume; int mixMode; MixParameter mix[2]; float pan, surroundPan, sends[4];
};
template <class T, class C> class MoveValue {
public:
    MoveValue() : origin(0), target(0), frame(0), counter(0) {}
    void Initialize(T value) { origin = value; target = value; frame = 0; counter = 0; }
    void Update() { if (counter < frame) ++counter; }
    void SetTarget(T value, C count) { origin = GetValue(); target = value; frame = count; counter = 0; }
    T GetValue() const { if (counter >= frame) return target; return static_cast<T>(origin + (target - origin) * counter / frame); }
    T origin, target; C frame, counter;
};
class MultiVoiceBase {
public:
    enum CallbackStatus { CallbackStatus_FinishWave, CallbackStatus_Cancel, CallbackStatus_DropVoice, CallbackStatus_DropRenderer }; enum Priority { Priority_Release = 1 };
    typedef void (*Callback)(MultiVoiceBase* voice, CallbackStatus status, void* argument);
    void Pause(bool isPaused); void Free(); void Stop(); void SetVolume(float); void SetPitch(float); void SetPanMode(int); void SetPanCurve(int); void SetLpfFrequency(float);   // 0x110cae0, 0x110cb70
    void SetBiquadFilter(int type, float value); void SetOutputLine(u32); void SetOutputParameter(const ChannelOutputParameter&); void SetOutputBusMix(const OutputBusMix*); void SetPriority(int);   // 0x110d560
    SampleFormat GetFormat() const;                                        // 0x110e780
    void AppendWaveBuffer(int channel, WaveBuffer* buffer, bool isLast);   // 0x110e820
    void SetAdpcmParameter(int channel, const AdpcmParameter& parameter);  // 0x110e870
    static void CalculateOffsetContext(AdpcmContext* context, const AdpcmParameter& parameter, s64 offset, const void* data);   // 0x110e890
    int GetChannelCount() const { return channelCount; } bool IsRun() const { return state != 0; }
    UNKNOWN(0, 0x1c4); int channelCount; UNKNOWN(1c8, 0x278); int state;
};
class MultiVoiceManager { public: static MultiVoiceManager& GetInstance(); MultiVoiceBase* Alloc(int channelCount, int priority, MultiVoiceBase::Callback callback, void* argument); };   // 0x110ea40, 0x110ecc0
class DisposeCallback { public: DisposeCallback() {} virtual ~DisposeCallback() {} virtual void InvalidateData(const void* begin, const void* end) = 0; util::IntrusiveListNode link; };
class DisposeCallbackManager { public: __attribute__((noinline)) static DisposeCallbackManager& GetInstance();   // the game calls it even from Dispose in the same source; the attribute stands for that
    void Register(DisposeCallback* callback); void Unregister(DisposeCallback* callback); void Dispose(const void* address, size_t size); util::IntrusiveList<DisposeCallback, 8> callbacks; };   // 0x10f7070, 0x10f70d0, 0x10f70f0, 0x10f7120
class Channel {
public:
    enum { ChannelCount = 2, LfoCount = 4 }; enum LfoTarget : u8 { LfoTarget_Pitch, LfoTarget_Volume, LfoTarget_Pan, LfoTarget_Invalid = 0xff };
    enum CallbackStatus { CallbackStatus_Stopped, CallbackStatus_Drop, CallbackStatus_Finish, CallbackStatus_Cancel }; typedef void (*Callback)(Channel* channel, CallbackStatus status, void* argument);
    Channel(); ~Channel();                                                 // 0x110b2b0, 0x110b410
    static Channel* Alloc(int channelCount, int priority, Callback callback, void* argument);   // 0x110c090
    void Initialize(Callback callback, void* argument); void Update(bool isPeriodic); void Stop();   // 0x110b440, 0x110b590, 0x110bad0
    void AppendWaveBuffer(const WaveInfo& info, s64 offset, bool isContextUsed); void NoteOff(); void CallCallback(CallbackStatus status);   // 0x110bc40, 0x110bed0, 0x110c060
    static void VoiceCallback(MultiVoiceBase* voice, MultiVoiceBase::CallbackStatus status, void* argument);   // 0x110bfc0
    void Start(const WaveInfo& info, int length, s64 offset, bool isContextUsed); void NoteRelease(); void SetPriority(u32 updateType);   // 0x110bb80, 0x110bb30, 0x110bf70
    void SetOutputReceiver(void* receiver); void SetBiquadFilter(int type, float value); void SetOutputBusMix(const OutputBusMix* mix); void ClearCallback();   // 0x110bf80, 0x110bf90, 0x110bfa0, 0x110c180
    void SetKey(u8 value, u8 original) { key = value; originalKey = original; } void SetInstrumentVolume(float value) { instrumentVolume = value; } void SetInitialVolume(float value) { initialVolume = value; } void SetTune(float value) { tune = value; }
    void SetPanMode(int value) { panMode = value; } void SetPanCurve(int value) { panCurve = value; } void SetUserVolume(float value) { userVolume = value; } void SetUserPitchRatio(float value) { userPitchRatio = value; }
    void SetUserLpfFrequency(float value) { userLpfFrequency = value; } void SetOutputLine(u32 value) { outputLine = value; } void SetLfoParameter(const CurveLfoParameter& value, int i = 0) { lfo[i].parameter = value; } void SetOutputParameter(const ChannelOutputParameter& value) { output = value; }
    float GetSweepValue() const { if (sweepPitch == 0.0f) return 0.0f; if (sweepCounter >= sweepLength) return 0.0f; return sweepPitch * (sweepLength - sweepCounter) / sweepLength; }
    void UpdateSweep(int count); void SetSweepParameter(float pitch, int length, bool isAuto); void Free();   // 0x110bb10, 0x110bf50, 0x110c150
    void Release() {
        if (envelope.GetStatus() != CurveAdshr::Status_Release) { if (voice != nullptr && !isPriorityFixed) voice->SetPriority(MultiVoiceBase::Priority_Release); envelope.SetStatus(CurveAdshr::Status_Release); }
        isPaused = false;
    }
    bool IsActive() const { return isActive; } bool IsPaused() const { return isPaused; } void Pause(bool b) { isPaused = b; voice->Pause(b); } bool IsRun() const { return voice != nullptr && voice->IsRun(); }
    class Disposer : public DisposeCallback { public: Disposer() : channel(nullptr) {} virtual ~Disposer() {} virtual void InvalidateData(const void* begin, const void* end); Channel* channel; };   // table 0x1c540c0
    Disposer disposer; CurveAdshr envelope; CurveLfo lfo[LfoCount]; LfoTarget lfoTarget[LfoCount];           // 0, 0x20, 0x3c, 0xbc
    bool isPaused, isActive, isAllocated, isAutoSweep, isPriorityFixed, isNoteOffIgnored; u8 biquadType;    // 0xc0
    float userVolume, userPitchRatio, userLpfFrequency, biquadValue; u32 outputLine;                         // 0xc8
    ChannelOutputParameter output; UNKNOWN(12c, 0x130); OutputBusMix* outputBusMix; float userPitch;         // 0xdc, 0x130
    float sweepPitch; int sweepCounter, sweepLength; float initialPan, initialSurroundPan, tune;             // 0x13c
    MoveValue<u8, u16> silence; float cent, centPitch; int length; int panMode, panCurve; u8 key, originalKey, keyGroup, interpolation;    // 0x154
    float initialVolume, instrumentVolume; UNKNOWN(17c, 0x180); Callback callback; void* callbackArgument; MultiVoiceBase* voice; Channel* next;     // 0x174, 0x180
    WaveBuffer waveBuffer[ChannelCount][2]; UNKNOWN(2a0, 0x2c0); AlignedAdpcmContext context[ChannelCount], loopContext[ChannelCount];   // 0x1a0, 0x2c0, 0x340
    size_t loopStart, originalLoopStart; bool isLoop, isReleaseRequested, isUpdated; util::IntrusiveListNode link;                   // 0x3c0, 0x3d8
};
class ChannelManager {                                                     // 0x50 bytes
public:
    static ChannelManager& GetInstance();                                  // 0x110c340
    size_t GetRequiredMemorySize(int count, const OutputBusMixSettings& settings); void Initialize(void* buffer, size_t size, int count, const OutputBusMixSettings& settings); void Finalize();   // 0x110c3c0, 0x110c410, 0x110c540
    Channel* Alloc(); void Free(Channel* channel); void UpdateAll(); void UpdateAudioFrame();   // 0x110c6a0, 0x110c5e0, 0x110c780, 0x110c810
private:
    typedef util::IntrusiveList<Channel, 0x3d8> ChannelList;
    ChannelManager() : isInitialized(false), count(0), mixPool(nullptr), mixBufferPool(nullptr), mixBufferSize(0) {}
    Pool<Channel> pool; ChannelList list; bool isInitialized; int count; Pool<OutputBusMix>* mixPool; PoolImpl* mixBufferPool; size_t mixBufferSize; OutputBusMixSettings settings;   // 0, 0x18, 0x28, 0x30
};
} } } }
