// nn::atk::SoundStartable, SoundActor and Sound3DActor: what sounds are started from. The names follow older sound libraries of the same family, most members are guesses.
#pragma once
#include "sdk/atk_SoundArchiveFile.h"
#include "sdk/atk_BasicSound.h"
#include "sdk/atk_Util.h"
#include "sdk/vector.h"
namespace nn { namespace atk {
class SoundArchivePlayer;
class SoundStartable {                                                     // table 0x1c30ac8
public:
    struct StartResult { enum Code { Success = 0, ErrorInvalidLabelString = 2, ErrorInvalidSoundId = 3, ErrorNotSequenceLoaded = 6, ErrorNotBankLoaded = 7, ErrorNotDataLoaded = 8, ErrorNotWaveArchiveLoaded = 9, ErrorInvalidSequenceLabel = 0x10, ErrorNotInitialized = 0x11, ErrorInvalidFileId = 0x14, ErrorNoExternalFile = 0x15, ErrorUnknown = 0xff }; explicit StartResult(u32 c) : code(c) {} bool IsSuccess() const { return code == Success; } u32 code; };
    struct StartInfo;
    virtual ~SoundStartable() {}
    StartResult StartSound(SoundHandle* handle, const char* name, const StartInfo* info); StartResult HoldSound(SoundHandle* handle, const char* name, const StartInfo* info);   // 0x10e6470, 0x10e6510
    StartResult StartSound(SoundHandle* handle, u32 id, const StartInfo* info) { const StartResult result = SetupSound(handle, id, false, nullptr, info); if (!result.IsSuccess()) { return result; } handle->StartPrepared(); return result; }
protected:
    virtual StartResult SetupSound(SoundHandle* handle, u32 id, bool isHold, const char* archiveName, const StartInfo* info) = 0;   // 0x10
public:
    virtual u32 GetItemId(const char* name) = 0; virtual u32 GetItemId(const char* name, const char* archiveName) = 0;   // 0x18, 0x20
};
class SoundActor : public SoundStartable {                                 // table 0x1c52e18, 0xd0 bytes
public:
    enum { ActorPlayerCount = 4 }; struct SetupSoundArg { bool isHold; };
    SoundActor(); virtual ~SoundActor(); void Initialize(SoundArchivePlayer& player); void Finalize(); void StopAllSound(int fadeFrames); void PauseAllSound(bool isPaused, int fadeFrames); int GetPlayingSoundCount(int player) const;   // 0x10e1e50, 0x10e1f40, 0x10e1ec0, 0x10e2000, 0x10e20c0, 0x10e2110, 0x10e2180
    virtual StartResult SetupSound(SoundHandle* handle, u32 id, bool isHold, const char* archiveName, const StartInfo* info); virtual u32 GetItemId(const char* name); virtual u32 GetItemId(const char* name, const char* archiveName);   // 0x10e22a0, 0x10e2310, 0x10e2330
    virtual StartResult StartSoundImpl(SoundHandle* handle, u32 id, const StartInfo* info, const SetupSoundArg* arg);                                         // 0x28: 0x10e21c0
    virtual StartResult StartSoundImpl(SoundHandle* handle, u32 id, const char* archiveName, const StartInfo* info, const SetupSoundArg* arg);                // 0x30: 0x10e2210
    virtual StartResult StartSoundImpl(SoundHandle* handle, u32 id, const char* archiveName, const StartInfo* info, const detail::BasicSound::AmbientInfo* ambientInfo, const SetupSoundArg* arg);   // 0x38: 0x10e2250
    template <class F> __attribute__((noinline)) F ForEachSound(F f, bool isReverse);   // the game has it as a function of its own; without the attribute the compiler would put it into Finalize
    typedef detail::BasicSound::ActorParam ActorParam; detail::ExternalSoundPlayer* GetPlayer(int index) { return index < 0 || index >= ActorPlayerCount ? nullptr : currentPlayers[index]; }
    SoundArchivePlayer* archivePlayer; detail::ExternalSoundPlayer players[ActorPlayerCount]; detail::ExternalSoundPlayer* currentPlayers[ActorPlayerCount]; ActorParam param; bool isInitialized, isFinalized;   // 8, 0x10, 0x90, 0xb0, 0xcc
};
template <class F> F SoundActor::ForEachSound(F f, bool isReverse) { for (int i = 0; i < ActorPlayerCount; i++) { currentPlayers[i]->ForEachSound(f, isReverse); } return f; }
typedef float32x4_t Float32x4;
struct alignas(16) Vector3f { void Set(float a, float b, float c) { x = a; y = b; z = c; w = 0.0f; } union { struct { float x, y, z, w; }; Float32x4 v; }; };
struct Sound3DParam {                                                      // 0x40 bytes
    Sound3DParam(); void Reset();                                          // 0x10e1370
    Vector3f position, velocity; u32 flags, userParam, soundUserParam; float decayRatio; u8 decayCurve, dopplerFactor;   // 0, 0x10, 0x20, 0x24, 0x28, 0x2c, 0x30
};
struct Matrix4x3f { Matrix4x3f() {} Vector3f row[4]; };                   // three axes and a position
class Sound3DListener {                                                    // 0x90 bytes
public:
    Sound3DListener(); void SetMatrix(const Matrix4x3f& m); void SetVelocity(const Vector3f& v); void SetInteriorSize(float value); void SetMaxVolumeDistance(float value); void SetUnitDistance(float value);   // 0x10e0e60, 0x10e0ef0, 0x10e0fc0, 0x10e0fe0, 0x10e0ff0, 0x10e1000
    Matrix4x3f matrix; Vector3f position, velocity; float interiorSize, maxVolumeDistance, unitDistance, p6c, unitBiquadValue, maxBiquadValue; u32 flags; bool isPositionReset; util::IntrusiveListNode link;   // 0, 0x40, 0x50, 0x60, 0x64, 0x68, 0x6c, 0x70, 0x74, 0x78, 0x7c, 0x80
};
typedef util::IntrusiveList<Sound3DListener, 0x80> ListenerList;
class Sound3DManager;
class Sound3DEngine {                                                      // table 0x1c52da8, 0x18 bytes: turns places into volume, pan, pitch
public:
    Sound3DEngine();                                                       // 0x10e1410
    virtual ~Sound3DEngine() {}                                             // 0x10e1010, 0x10e18a0
    virtual void UpdateAmbientParam(const Sound3DManager* manager, const Sound3DParam* param, u32 id, detail::BasicSound::AmbientParam* out);   // 0x10: 0x10e17f0
    virtual int GetAmbientPriority(const Sound3DManager* manager, const Sound3DParam* param, u32 id);   // 0x18: 0x10e1830
    virtual void Calculate(detail::BasicSound::AmbientParam* out, const Sound3DManager* manager, const Sound3DParam* param, u32 id, u32 flags);   // 0x20: 0x10e1460
    struct PanParam { float stereoAngle, frontAngle, rearAngle, initialPan; } pan;   // 8
};
class Sound3DManager : public detail::BasicSound::AmbientParamUpdateCallback, public detail::BasicSound::AmbientArgAllocatorCallback {   // tables 0x1c52ce8, 0x1c52d28, 0x60 bytes
public:
    Sound3DManager(); size_t GetRequiredMemSize(const SoundArchive* archive) const; bool Initialize(const SoundArchive* archive, void* buffer, size_t size); bool Finalize(); void SetBiquadFilterType(int type);   // 0x10e1020, 0x10e1070, 0x10e10c0, 0x10e1160, 0x10e1360
    virtual void UpdateAmbientParam(const void* arg, u32 id, detail::BasicSound::AmbientParam* param); virtual int GetAmbientPriority(const void* arg, u32 id);   // 0x10e1200, 0x10e1230
    virtual void* AllocAmbientArg(size_t size); virtual void FreeAmbientArg(void* arg, const detail::BasicSound* sound);   // 0x10e1260, 0x10e1340
    detail::Pool<Sound3DParam> pool; ListenerList listeners; Sound3DEngine* engine; int maxPriorityReduction; float panRange, sonicVelocity; int biquadType; const void* bufferEnd; bool isInitialized;   // 0x10, 0x28, 0x38, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x58
};
class Sound3DActor : public SoundActor, public detail::BasicSound::AmbientArgUpdateCallback {   // tables 0x1c52c18, 0x1c52c70, 0x120 bytes
public:
    Sound3DActor(); virtual ~Sound3DActor(); void Initialize(SoundArchivePlayer& player, Sound3DManager& manager); void Finalize(); void SetPosition(const Vector3f& position);   // 0x10e0670, 0x10e0700, 0x10e0620, 0x10e0780, 0x10e0dd0
    virtual StartResult StartSoundImpl(SoundHandle* handle, u32 id, const StartInfo* info, const SetupSoundArg* arg);                                         // 0x10e0c30
    virtual StartResult StartSoundImpl(SoundHandle* handle, u32 id, const char* archiveName, const StartInfo* info, const SetupSoundArg* arg);                // 0x10e0c60
    using SoundActor::StartSoundImpl;
    virtual void UpdateAmbientArg(void* arg, const detail::BasicSound* sound);   // 0x10e0e00, 0x10e0e30
    struct ResetCallback { explicit ResetCallback(SoundActor* a) : actor(a) {} void operator()(SoundHandle& handle) { if (handle.IsAttachedSound() && handle.sound->soundActor == actor) { handle.sound->ambientInfo.argUpdateCallback = nullptr; } } SoundActor* actor; };
    Sound3DManager* manager; SoundArchivePlayer* archivePlayer; u32 userParam; Vector3f position, velocity; bool isPositionReset, isInitialized, isFinalized;   // 0xd8, 0xe0, 0xe8, 0xf0, 0x100, 0x110
};
} }
