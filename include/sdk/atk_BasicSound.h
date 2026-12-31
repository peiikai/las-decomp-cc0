// nn::atk::detail::BasicSound (what all sounds have in common), the handles to it and the players that count and order sounds by priority:
// SoundPlayer, ExternalSoundPlayer, PlayerHeap. The names follow older sound libraries of the same family, most members are guesses.
#pragma once
#include "sdk/atk_WaveSoundPlayer.h"
#include "sdk/atk_Command.h"
namespace nn { namespace atk {
class SoundPlayer; class SoundHandle; class SoundActor; class OutputReceiver;
namespace detail {
inline int ClampPriority(int value) { const int v = value < 0 ? 0 : value; return v < 127 ? v : 127; }
struct RuntimeTypeInfo {
    explicit RuntimeTypeInfo(const RuntimeTypeInfo* p) : parent(p) {}
    bool IsDerivedFrom(const RuntimeTypeInfo* type) const { for (const RuntimeTypeInfo* self = this; self; self = self->parent) if (self == type) return true; return false; }
    const RuntimeTypeInfo* parent;
};
template <class V, class T> struct MoveValue {                             // 0x10 bytes: a value on its way to another
    V GetValue() const { if (counter >= frame) { return target; } return origin + (target - origin) * static_cast<V>(counter) / static_cast<V>(frame); }
    void SetTarget(V value, T f) { origin = GetValue(); target = value; frame = f; counter = 0; }
    void InitValue(V value) { origin = value; target = value; frame = 0; counter = 0; }
    void Update() { if (counter < frame) { counter++; } }
    bool IsFinished() const { return counter >= frame; }
    T GetRemainingTime() const { return counter < frame ? frame - counter : 0; }
    MoveValue() : origin(), target(), frame(0), counter(0) {} V origin, target; T frame, counter;
};
class BasicSound; class ExternalSoundPlayer;
class PlayerHeap {                                                         // table 0x1c53360, 0x50 bytes
public:
    enum State : u8 { State_None, State_1, State_TaskFinished };
    struct Section { Section() {} util::IntrusiveListNode link; void (*callback)(void*); void* argument; };   // 0x20 bytes
    PlayerHeap(); virtual ~PlayerHeap(); virtual void* Allocate(size_t size); virtual void* Allocate(size_t size, void (*callback)(void*), void* argument); virtual const void* GetAllocatedAddress(const void* p);   // 0x10ebde0, 0x10ebe10, 0x10ebfe0, 0x10ec010, 0x10ec060
    bool Create(void* buffer, size_t size); void Clear();                  // 0x10ebe90, 0x10ebf00
    SoundPlayer* player; char* begin; char* end; char* used; State state; util::IntrusiveListNode link; util::IntrusiveList<Section, 0> sections;   // 8, 0x10, 0x18, 0x20, 0x28, 0x30, 0x40
};
class BasicSound {                                                         // table 0x1c53248, 0x210 bytes
public:
    enum State { State_None, State_Initialized, State_Finalized, State_Invalid }; enum PlayerState : u8 { PlayerState_Init, PlayerState_Playing, PlayerState_Stopped }; enum PauseState : u8 { PauseState_Normal, PauseState_Pausing, PauseState_Paused, PauseState_Unpausing };
    class AmbientArgUpdateCallback { public: virtual ~AmbientArgUpdateCallback() {} virtual void UpdateAmbientArg(void* arg, const BasicSound* sound) = 0; };
    class AmbientArgAllocatorCallback { public: virtual ~AmbientArgAllocatorCallback() {} virtual void* AllocAmbientArg(size_t size) = 0; virtual void FreeAmbientArg(void* arg, const BasicSound* sound) = 0; };
    class AmbientParamUpdateCallback; struct AmbientInfo { AmbientParamUpdateCallback* paramUpdateCallback; AmbientArgUpdateCallback* argUpdateCallback; AmbientArgAllocatorCallback* argAllocatorCallback; void* arg; size_t argSize; };   // 0x28 bytes
    struct AmbientOutput { void Reset() { volume = 1.0f; pan = 0.0f; surroundPan = 0.0f; for (int i = 0; i < 3; i++) { fxSend[i] = 0.0f; } } float volume, pan, surroundPan, fxSend[3]; };   // 0x18 bytes
    struct AmbientParam {                                                  // 0x38 bytes: what the callback fills
        AmbientParam() { Reset(); } void Reset() { volume = 1.0f; pitch = 1.0f; lpfFrequency = 0.0f; biquadValue = 0.0f; biquadType = -1; priority = 0; userData = 0; outputLine = 0xffffffff; output.Reset(); }
        float volume, pitch, lpfFrequency, biquadValue; int biquadType, priority; u32 userData, outputLine; AmbientOutput output;
    };
    struct CommonParam {                                                   // 0x38 bytes: what the sound keeps
        CommonParam() { Reset(); } void Reset() { volume = 1.0f; pitch = 1.0f; lpfFrequency = 0.0f; biquadValue = 0.0f; biquadType = -1; priority = 0; outputLine = 0xffffffff; userData = 0; output.Reset(); }
        float volume, pitch, lpfFrequency, biquadValue; int biquadType, priority; u32 outputLine, userData; AmbientOutput output;
    };
    class AmbientParamUpdateCallback { public: virtual ~AmbientParamUpdateCallback() {} virtual void UpdateAmbientParam(const void* arg, u32 id, AmbientParam* param) = 0; virtual int GetAmbientPriority(const void* arg, u32 id) = 0; };
    struct ActorParam { ActorParam() { Reset(); } void Reset() { outputVolume = 1.0f; volume = 1.0f; pitch = 1.0f; outputPan = 0.0f; lpfFrequency = 0.0f; biquadType = -1; biquadValue = 0.0f; } float volume, pitch, outputVolume, outputPan, lpfFrequency; int biquadType; float biquadValue; };   // 0x1c bytes
    static const RuntimeTypeInfo* GetRuntimeTypeInfoStatic();              // 0x10e05c0
    BasicSound(); virtual const RuntimeTypeInfo* GetRuntimeTypeInfo() const { return GetRuntimeTypeInfoStatic(); } virtual ~BasicSound() { state = 3; } virtual bool Initialize(void* receiver); virtual void Finalize(); virtual bool IsPrepared() const;   // 0x10e9480, 0x10e9540, 0x10e96f0
    virtual bool IsAttachedTemporaryHandle() = 0; virtual void DetachTemporaryHandle() = 0; virtual driver::BasicSoundPlayer& GetPlayer() = 0; virtual void OnUpdatePlayerPriority() = 0; virtual void UpdateMoveValue(); virtual void OnUpdateParam();   // 0x30 .. 0x58
    void Stop(int fadeFrames); void SetPriority(int priority, int ambientPriority); void SetOutputBusMixBuffer(int index, OutputBusMix* first, OutputBusMix* second); void SetPanMode(int mode); void SetPanCurve(int curve);   // 0x10e98c0, 0x10e96e0, 0x10eaa50, 0x10eaa90, 0x10eab00
    void StartPrepared(); void SetPlayerPriority(int priority); void Pause(bool isPaused, int fadeFrames); void Pause(bool isPaused, int fadeFrames, int mode); void Update(); void UpdateParam(); float CalculateVolume();   // 0x10e98b0, 0x10e99a0, 0x10e99e0, 0x10e99f0, 0x10e9b10, 0x10ea060, 0x10ea750
    bool IsAttachedHandle() const; void DetachHandle(); bool IsAttachedTemporaryGeneralHandle() const; void DetachTemporaryGeneralHandle();   // 0x10e9870 .. 0x10e98a0
    void AttachSoundPlayer(SoundPlayer* p); void DetachSoundPlayer(SoundPlayer* p); void AttachSoundActor(SoundActor* p); void DetachSoundActor(SoundActor* p); void AttachExternalSoundPlayer(ExternalSoundPlayer* p); void DetachExternalSoundPlayer(ExternalSoundPlayer* p);   // 0x10ea910 .. 0x10ea960
    void SetId(u32 value); void SetSoundArchive(const SoundArchive* p); void SetAmbientInfo(const AmbientInfo& info); static int GetAmbientPriority(const AmbientInfo& info, u32 id);   // 0x10e9860, 0x10eac20, 0x10eab70, 0x10eabe0
    bool IsPaused() const; int GetRemainingFadeFrames() const; void SetInitialVolume(float value); void SetVolume(float value, int frames); void SetPitch(float value); void SetLpfFrequency(float value); void SetOutputLineFromPlayer();   // 0x10e9af0, 0x10ea970, 0x10ea980, 0x10ea990, 0x10ea9f0, 0x10eaa00, 0x10eaa10
    void SetSurroundPan(float value); void SetMainSend(float value); void SetFxSend(int bus, float value); void SetStartTick(const u64& tick);   // 0x10eaa20, 0x10eaa30, 0x10eaa40, 0x10eac10
    bool IsAnyBusVolumeUsed() const;
    int GetPlayerPriority() const { return ClampPriority(priority + ambientParam.priority); }
    PlayerHeap* playerHeap; SoundHandle* handle; SoundHandle* temporaryGeneralHandle; SoundPlayer* soundPlayer; SoundActor* soundActor; ExternalSoundPlayer* externalSoundPlayer; const SoundArchive* archive;   // 8 .. 0x38
    AmbientInfo ambientInfo; CommonParam ambientParam; ActorParam actorParam; MoveValue<float, int> fadeVolume, pauseFadeVolume, muteFadeVolume;   // 0x40, 0x68, 0xa0, 0xbc, 0xcc, 0xdc
    bool isStarted, isPlaying, isAutoStop, isFadeOut, isPlayerAvailable, isPauseRequested; int pauseMode; u8 priority; s8 biquadType; int state; PlayerState playerState; u8 pauseState, muteState; int autoStopCounter, playingCounter, pausingCounter;   // 0xec .. 0xf1, 0xf4, 0xf8, 0xfc, 0x100, 0x104, 0x108, 0x10c
    u32 id, instanceId; u64 startTick; float initialVolume, pitch, lpfFrequency, biquadValue; u32 outputLine; OutputReceiver* outputReceiver; MoveValue<float, int> volume;   // 0x110, 0x114, 0x118, 0x120, 0x130, 0x138, 0x140
    int mixMode; float pan, surroundPan, mainSend, fxSend[3]; driver::ChannelOutputParameter output; OutputBusMix* outputBusMix; void* userParam; size_t userParamSize; void (*soundStopCallback)();   // 0x150, 0x154, 0x158, 0x15c, 0x160, 0x16c, 0x1c0, 0x1c8, 0x1d0
    util::IntrusiveListNode playerLink, priorityLink, externalLink;   // 0x150, 0x1d8, 0x1e0, 0x1f0, 0x200
};
class ExternalSoundPlayer {                                                // table 0x1c53328, 0x20 bytes
public:
    typedef util::IntrusiveList<BasicSound, 0x200> SoundList;
    ExternalSoundPlayer(); virtual ~ExternalSoundPlayer(); virtual bool CanPlaySound(int priority);   // 0x10eadc0, 0x10eadf0, 0x10eb2a0
    void StopAllSound(int fadeFrames); void PauseAllSound(bool isPaused, int fadeFrames); void Finalize(SoundActor* actor); void RemoveSound(BasicSound* sound); bool AppendSound(BasicSound* sound); void SetPlayableSoundCount(int count);   // 0x10eaec0, 0x10eaf10, 0x10eaf70, 0x10eb020, 0x10eb060, 0x10eb1c0
    int GetPlayingSoundCount() const { return sounds.size(); } BasicSound* GetLowestPrioritySound();
    template <class F> void ForEachSound(F& f, bool isReverse);
    SoundList sounds; int playableCount;                                   // 8, 0x18
};
template <class To> To* DynamicCast(BasicSound* p) { const RuntimeTypeInfo* type = To::GetRuntimeTypeInfoStatic(); if (p && p->GetRuntimeTypeInfo()->IsDerivedFrom(type)) return static_cast<To*>(p); return nullptr; }
}
class SoundHandle {                                                        // 8 bytes
public:
    SoundHandle() : sound(nullptr) {} ~SoundHandle() { DetachSound(); } void DetachSound(); bool IsAttachedSound() const { return sound != nullptr; } u32 GetId() const { return sound != nullptr ? sound->id : 0xffffffff; } void Stop(int fadeFrames) { if (IsAttachedSound()) sound->Stop(fadeFrames); }   // 0x10e5060
    void AttachSoundAsTemporaryHandle(detail::BasicSound* p); void AttachSound(detail::BasicSound* p); void StartPrepared() { if (IsAttachedSound()) sound->StartPrepared(); }   // 0x10e50b0, 0x10e50f0
    detail::BasicSound* sound;
};
template <class F> inline void detail::ExternalSoundPlayer::ForEachSound(F& f, bool isReverse) {
    if (isReverse) { for (util::IntrusiveListNode* it = &sounds.root; sounds.root.next != it;) { SoundHandle handle; handle.AttachSoundAsTemporaryHandle(SoundList::ToItem(it->prev)); f(handle); if (handle.IsAttachedSound()) { it = it->prev; } } }
    else { for (SoundList::iterator it = sounds.begin(); it != sounds.end();) { SoundList::iterator current = it++; SoundHandle handle; handle.AttachSoundAsTemporaryHandle(&*current); f(handle); } }
}
class SoundPlayer {                                                        // 0x88 bytes
public:
    typedef util::IntrusiveList<detail::BasicSound, 0x1e0> SoundList; typedef util::IntrusiveList<detail::BasicSound, 0x1f0> PriorityList; typedef util::IntrusiveList<detail::PlayerHeap, 0x30> HeapList;
    void Initialize(OutputBusMix* param); void StopAllSound(int fadeFrames); void Update(); void SortPriorityList(bool isReverse); float GetFxSend(int bus) const;   // 0x10e5580, 0x10e55e0, 0x10e5630, 0x10e56f0, 0x10e5e70
    void UpdatePriority(detail::BasicSound* sound); bool AppendSound(detail::BasicSound* sound); void RemoveSound(detail::BasicSound* sound); void SetPlayableSoundCount(int count); void SetPlayableSoundLimit(int limit);   // 0x10e5ea0, 0x10e5fc0, 0x10e6200, 0x10e6270, 0x10e6310
    bool CanPlaySound(int priority); void AppendPlayerHeap(detail::PlayerHeap* heap); detail::PlayerHeap* AllocPlayerHeap(); void FreePlayerHeap(detail::PlayerHeap* heap);   // 0x10e6320, 0x10e63c0, 0x10e63f0, 0x10e6430
    int GetPlayingSoundCount() const { return sounds.size(); } detail::BasicSound* GetLowestPrioritySound() { return &*PriorityList::at(priorityList.root.next); }
    void InsertPriorityList(detail::BasicSound* sound); void RemovePriorityList(detail::BasicSound* sound) { priorityList.erase(priorityList.iterator_to(*sound)); }
    SoundList sounds; PriorityList priorityList; HeapList freeHeaps, waitingHeaps; int playableCount, playableLimit, heapCount; float volume, lpfFrequency; int biquadType; float biquadValue; u32 outputLine; float outputVolume, mainSend, fxSend[3];   // 0, 0x10, 0x20, 0x30, 0x40, 0x4c, 0x5c, 0x60, 0x64
    OutputBusMix* additional; bool isFirstComeBased;      // 0x78, 0x80
};
} }
