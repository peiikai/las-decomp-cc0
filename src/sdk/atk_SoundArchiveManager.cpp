// nn::atk::detail::SoundArchiveManager: the main sound archive and the ones that are added to it. The names follow the public library.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundArchiveManager.h"
namespace nn { namespace atk { namespace detail {
// 0x10edd70 _ZN2nn3atk6detail19SoundArchiveManagerC2Ev
SoundArchiveManager::SoundArchiveManager() : mainArchive(nullptr), mainDataManager(nullptr), currentArchive(nullptr), currentDataManager(nullptr), hook(nullptr) {}
// 0x10edd90 _ZN2nn3atk6detail19SoundArchiveManagerD2Ev
SoundArchiveManager::~SoundArchiveManager() {}
// 0x10edda0 _ZN2nn3atk6detail19SoundArchiveManager10InitializeEPKNS0_12SoundArchiveEPKNS0_16SoundDataManagerE
void SoundArchiveManager::Initialize(const SoundArchive* archive, const SoundDataManager* dataManager) { mainArchive = archive; mainDataManager = dataManager; containers.clear(); currentArchive = mainArchive; currentDataManager = mainDataManager; }
// 0x10eddf0 _ZN2nn3atk6detail19SoundArchiveManager19ChangeTargetArchiveEPKc
void SoundArchiveManager::ChangeTargetArchive(const char* name) {
    currentArchive = mainArchive; currentDataManager = mainDataManager; if (name == nullptr) { return; }
    for (ContainerList::iterator it = containers.begin(); it != containers.end(); ++it) { if (it->IsSameName(name)) { currentArchive = it->archive; currentDataManager = it->dataManager; return; } }
}
// 0x10ede70 _ZN2nn3atk6detail19SoundArchiveManager8FinalizeEv
void SoundArchiveManager::Finalize() { currentArchive = nullptr; currentDataManager = nullptr; containers.clear(); hook = nullptr; mainArchive = nullptr; mainDataManager = nullptr; }
// 0x10edec0 _ZNK2nn3atk6detail19SoundArchiveManager11IsAvailableEv
bool SoundArchiveManager::IsAvailable() const {
    if (mainArchive == nullptr) { return false; }
    const bool result = mainArchive->IsAvailable(); bool addon = true; for (ContainerList::iterator it = containers.begin(); it != containers.end(); ++it) { addon &= it->archive->IsAvailable(); }
    return result && addon;
}
// 0x10edf30 _ZNK2nn3atk6detail19SoundArchiveManager20GetAddonSoundArchiveEPKc
const SoundArchive* SoundArchiveManager::GetAddonSoundArchive(const char* name) const {
    if (name == nullptr) { return nullptr; }
    for (ContainerList::iterator it = containers.begin(); it != containers.end(); ++it) { if (it->IsSameName(name)) { return it->archive; } }
    return nullptr;
}
} } }
