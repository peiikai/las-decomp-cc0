// nn::atk::detail::WaveSound (a sound of one wave as the program sees it), its instance manager and the driver commands for it. The names are guesses after older sound libraries.
#pragma once
#include "sdk/atk_WaveSoundPlayer.h"
#include "sdk/atk_Command.h"
#include "sdk/atk_BasicSound.h"
#include "sdk/atk_SoundArchiveFile.h"
namespace nn { namespace atk {
namespace detail {
bool IsWarningEnabled(int id); int GetWarningId(int kind);                 // 0x10f0ab0, 0x10f0ae0
namespace driver {
enum CommandId { CommandId_WaveSoundPrepare = 0x2d, CommandId_WaveSoundLoad = 0x2e, CommandId_WaveSoundChannelParameter = 0x30 };
struct WaveSoundPrepareCommand : Command { WaveSoundPlayer* player; WaveSoundPlayer::StartInfo info; WaveSoundPlayer::PrepareArg arg; };   // 0x70 bytes
struct WaveSoundLoadCommand : Command { WaveSoundPlayer* player; WaveSoundPlayer::StartInfo info; WaveSoundLoadArg arg; };   // 0x88 bytes
struct WaveSoundChannelParameterCommand : Command { WaveSoundPlayer* player; u8 priority; bool isPriorityFixed; };   // 0x28 bytes
}
class WaveSoundHandle;
template <class T> class SoundInstanceManager {
public:
    typedef util::IntrusiveList<T, 0x210> SoundList; SoundInstanceManager() : buffer(nullptr), size(0) {}
    static size_t GetObjectSize(const OutputBusMixSettings& settings) { const size_t n = OutputBusMix::GetRequiredMemorySize(settings); return n == 0 ? sizeof(T) : sizeof(T) + (sizeof(OutputBusMix) + n) * 2; }
    int Create(void* buffer, size_t size, const OutputBusMixSettings& settings);   // 0x1111d30
    void Destroy() {
        T* p = static_cast<T*>(buffer); const size_t n = GetObjectSize(settings); const int count = static_cast<int>(size / n); for (int i = 0; i < count; ++i) { p->~T(); ++p; }
        while (!freeList.empty()) freeList.pop_front(); while (!priorityList.empty()) priorityList.pop_front();
    }
    T* AllocFree(int priority, int ambientPriority); T* Alloc(int priority, int ambientPriority, void* receiver);           // 0x1112bc0
    void Free(T* sound) { Remove(sound); sound->Finalize(); freeList.push_back(*sound); }
    void SortPriorityList() {                                              // 0x11059f0
        if (priorityList.size() < 2) { return; } SoundList lists[128];
        while (!priorityList.empty()) { T& sound = *priorityList.begin(); priorityList.pop_front(); lists[sound.GetPlayerPriority()].push_back(sound); }
        for (int i = 0; i < 128; i++) { while (!lists[i].empty()) { T& sound = *lists[i].begin(); lists[i].pop_front(); priorityList.push_back(sound); } }
    }
    void Remove(T* sound) { typename SoundList::iterator it = SoundList::at(SoundList::ToNode(*sound)); if (priorityList.end() != it) priorityList.erase(it); }
    void Insert(T* sound, int priority) { typename SoundList::iterator it = priorityList.begin(); for (; it != priorityList.end(); ++it) if (priority < (*it).GetPlayerPriority()) break; priorityList.insert(it, *sound); }
    void UpdatePriority(T* sound, int priority) { Remove(sound); Insert(sound, priority); }
    void* buffer; size_t size; OutputBusMixSettings settings; SoundList priorityList, freeList;   // 0, 8, 0x10, 0x18, 0x28
};
template <class T> int SoundInstanceManager<T>::Create(void* p, size_t n, const OutputBusMixSettings& s) {
    const int count = static_cast<int>(n / GetObjectSize(s)); char* q = static_cast<char*>(p); char* mix = q + sizeof(T) * count;
    for (int i = 0; i < count; ++i) {
        T* sound = new (q) T(*this); q += sizeof(T); freeList.push_back(*sound);
        const size_t mixSize = OutputBusMix::GetRequiredMemorySize(s);
        if (mixSize != 0) {
            OutputBusMix* first = new (mix) OutputBusMix(); mix += sizeof(OutputBusMix); first->Initialize(mix, mixSize, s); mix += mixSize;
            OutputBusMix* second = new (mix) OutputBusMix(); mix += sizeof(OutputBusMix); second->Initialize(mix, mixSize, s); mix += mixSize;
            sound->SetOutputBusMixBuffer(0, first, second);
        }
    }
    buffer = p; size = n; settings = s; return count;
}
template <class T> inline T* SoundInstanceManager<T>::AllocFree(int priority, int ambientPriority) { const int p = ClampPriority(ambientPriority + priority);
    typename SoundList::iterator freeEnd = freeList.end(); typename SoundList::iterator end = priorityList.end(); while (freeList.begin().node == freeEnd.node) { typename SoundList::iterator it = priorityList.begin(); if (it == end) return nullptr; T* drop = &*it; if (p < drop->GetPlayerPriority()) return nullptr; IsWarningEnabled(GetWarningId(T::WarningKind)); drop->Stop(0); } T* sound = &*freeList.begin(); freeList.pop_front(); return sound;
}
template <class T> T* SoundInstanceManager<T>::Alloc(int priority, int ambientPriority, void* receiver) {
    const int p = ClampPriority(ambientPriority + priority);
    T* sound = AllocFree(priority, ambientPriority); if (sound == nullptr) { return nullptr; } if (!sound->Initialize(receiver)) { freeList.push_back(*sound); return nullptr; } sound->SetPriority(priority, ambientPriority); Insert(sound, p); return sound;
}
class WaveSound;
typedef SoundInstanceManager<WaveSound> WaveSoundInstanceManager;
class WaveSound : public BasicSound {                                      // table 0x1c542f8, 0x3f0 bytes
public:
    enum { WarningKind = 2 };
    struct LoadInfo { const SoundArchive* archive; const SoundDataManager* manager; const driver::WaveSoundLoadArg::Item* item; driver::SlotManager* slots; };
    static const RuntimeTypeInfo* GetRuntimeTypeInfoStatic();
    explicit WaveSound(WaveSoundInstanceManager& manager);                 // 0x1112d90
    virtual const RuntimeTypeInfo* GetRuntimeTypeInfo() const; virtual ~WaveSound() {} virtual bool Initialize(void* receiver); virtual void Finalize(); virtual bool IsPrepared() const;
    virtual bool IsAttachedTemporaryHandle(); virtual void DetachTemporaryHandle(); virtual driver::BasicSoundPlayer& GetPlayer(); virtual void OnUpdatePlayerPriority();
    void Prepare(const void* waveSoundFile, const void* waveFile, const driver::WaveSoundPlayer::StartInfo& info, u8 waveType);   // 0x1112ee0
    void Prepare(const LoadInfo& loadInfo, const driver::WaveSoundPlayer::StartInfo& info); void SetChannelParameter(int priority, bool isPriorityFixed);   // 0x1112fe0, 0x1113090
    util::IntrusiveListNode link; WaveSoundHandle* temporaryHandle; WaveSoundInstanceManager& manager;       // 0x210, 0x220, 0x228
    const void* waveFile; u8 waveType; bool isInitialized, isPrepareCalled; int channelCount; driver::WaveSoundPlayer player;   // 0x230, 0x23c, 0x240
};
struct StartInfoReader; struct SoundArchiveSnapshot;
struct SetupResult { u32 code; };                                          // SoundStartable::StartResult, which this header cannot see
class WaveSoundRuntime {                                                   // 0x88 bytes
public:
    WaveSoundRuntime(); ~WaveSoundRuntime();                               // 0x1111b10, 0x1111b60
    void Finalize(); bool Initialize(int soundCount, void** buffer, const void* end); void CreateLoaders(char* next, size_t m, int soundCount); void SetLoaderManager(); static size_t GetRequiredMemorySize(const SoundArchive::SoundArchivePlayerInfo& info, int alignment);   // 0x1111e90, 0x1111b70, 0x1112010
    void SetupUserParam(void** buffer, size_t size); void Update();        // 0x1112090, 0x11120c0
    WaveSound* AllocSound(u32 id, int priority, int ambientPriority, const BasicSound::AmbientInfo* ambientInfo, OutputReceiver* receiver);   // 0x1112770
    SetupResult SetupSound(const SoundArchive* archive, const SoundDataManager* manager, u32 id, WaveSound* sound, const SoundArchive::SoundInfo* info, const StartInfoReader& reader);   // 0x11127d0
    WaveSoundInstanceManager sounds; driver::WaveSoundLoaderManager loaders; void* p80;   // 0, 0x38, 0x80
};
OutputBusMixSettings GetOutputBusMixSettings();                            // 0x10e73c0
} } }
