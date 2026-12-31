// nn::atk::detail::SoundArchiveManager: the main sound archive and the ones that are added to it. The names follow the public library, the members are guesses.
#pragma once
#include "sdk/atk_SoundArchiveFile.h"
namespace nn { namespace atk { class SoundDataManager; namespace detail {
class AddonSoundArchiveContainer {                                         // 0x70 bytes
public:
    enum { NameLength = 64 };
    bool IsSameName(const char* name) const;                               // 0x10e75c0
    AddonSoundArchiveContainer();                                          // 0x10e75a0
    util::IntrusiveListNode link; bool isActive; const SoundArchive* archive; const SoundDataManager* dataManager; char name[NameLength]; s64 addTick;   // 0, 0x10, 0x18, 0x20, 0x28, 0x68
};
struct SoundArchiveSnapshot { const SoundArchive* mainArchive; const SoundDataManager* mainDataManager; const SoundArchive* archive; const SoundDataManager* dataManager; };   // the archives at the start of a sound
class SoundArchiveManager {                                                // 0x38 bytes
public:
    typedef util::IntrusiveList<AddonSoundArchiveContainer, 0> ContainerList;
    SoundArchiveManager(); ~SoundArchiveManager(); void Initialize(const SoundArchive* archive, const SoundDataManager* dataManager); void ChangeTargetArchive(const char* name); void Finalize();   // 0x10edd70, 0x10edd90, 0x10edda0, 0x10eddf0, 0x10ede70
    SoundArchiveSnapshot GetSnapshot() const { const SoundArchive* a = mainArchive; const SoundDataManager* b = mainDataManager; const SoundArchive* c = currentArchive; const SoundDataManager* d = currentDataManager; SoundArchiveSnapshot s = { a, b, c, d }; return s; } bool IsAvailable() const; const SoundArchive* GetAddonSoundArchive(const char* name) const;   // 0x10edec0, 0x10edf30
    const SoundArchive* mainArchive; const SoundDataManager* mainDataManager; ContainerList containers; const SoundArchive* currentArchive; const SoundDataManager* currentDataManager; SoundArchiveParametersHook* hook;   // 0, 8, 0x10, 0x20, 0x28, 0x30
};
} } }
