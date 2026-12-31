// nn::atk::detail::WaveSoundRuntime: owns all the wave sounds and their loaders. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveSound.h"
#include "sdk/atk_Effect.h"
namespace nn { namespace atk { namespace detail {
inline void WaveSoundRuntime::CreateLoaders(char* next, size_t m, int soundCount) { driver::WaveSoundLoader* loader = reinterpret_cast<driver::WaveSoundLoader*>(next); for (int i = 0; i < soundCount; ++i) { loaders.freeList.push_back(*new (loader) driver::WaveSoundLoader()); ++loader; } loaders.buffer = reinterpret_cast<driver::WaveSoundLoader*>(next); loaders.size = m; }
// 0x1111b70 _ZN2nn3atk6detail16WaveSoundRuntime10InitializeEiPPvPKv
bool WaveSoundRuntime::Initialize(int soundCount, void** pointer, const void* end) {
        if ((reinterpret_cast<uintptr_t>(*pointer) & 63) == 0) {
    const OutputBusMixSettings settings = GetOutputBusMixSettings(); const size_t n = (WaveSoundInstanceManager::GetObjectSize(settings) * soundCount + 63) & ~static_cast<size_t>(63);
    char* next = static_cast<char*>(*pointer) + n; if (next - static_cast<const char*>(end) <= 0) {
    sounds.Create(*pointer, n, settings); *pointer = next;
    const size_t m = sizeof(driver::WaveSoundLoader) * soundCount; char* last = next + m; if (last - static_cast<const char*>(end) <= 0) {
    CreateLoaders(next, m, soundCount); *pointer = last;
for (WaveSoundInstanceManager::SoundList::iterator it = sounds.freeList.begin(); it != sounds.freeList.end(); ++it) (*it).player.SetLoaderManager(&loaders);driver::SoundThread::GetInstance().RegisterSoundFrameCallback(&loaders); return true;}}}
return false;
}
// 0x1111d30 _ZN2nn3atk6detail20SoundInstanceManagerINS1_9WaveSoundEE6CreateEPvmRKNS0_20OutputBusMixSettingsE
template class SoundInstanceManager<WaveSound>;
// 0x1111e90 _ZN2nn3atk6detail16WaveSoundRuntime8FinalizeEv
void WaveSoundRuntime::Finalize() { sounds.Destroy(); loaders.Destroy(); driver::SoundThread::GetInstance().UnregisterSoundFrameCallback(&loaders); }
// 0x1112010 _ZN2nn3atk6detail16WaveSoundRuntime21GetRequiredMemorySizeERKNS0_12SoundArchive22SoundArchivePlayerInfoEi
size_t WaveSoundRuntime::GetRequiredMemorySize(const SoundArchive::SoundArchivePlayerInfo& info, int alignment) {
    const int count = info.waveSoundCount; const OutputBusMixSettings settings = GetOutputBusMixSettings();
    return ((WaveSoundInstanceManager::GetObjectSize(settings) * count + alignment - 1) & -static_cast<s64>(alignment)) + ((sizeof(driver::WaveSoundLoader) * info.waveSoundCount + alignment - 1) & -static_cast<s64>(alignment));
}
// 0x1112bc0 _ZN2nn3atk6detail20SoundInstanceManagerINS1_9WaveSoundEE5AllocEiiPv
namespace driver {
// 0x1112b20 _ZN2nn3atk6detail6driver22WaveSoundLoaderManager17OnBeginSoundFrameEv
void WaveSoundLoaderManager::OnBeginSoundFrame() {
    for (LoaderList::iterator it = busyList.begin(); it != busyList.end();) {
        LoaderList::iterator current = it++; WaveSoundLoader& loader = *current;
        if (!loader.IsInUse()) { busyList.erase(current); freeList.push_back(loader); }
    }
}
}
} } }
