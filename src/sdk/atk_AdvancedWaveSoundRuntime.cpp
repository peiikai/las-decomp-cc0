// nn::atk::detail::AdvancedWaveSoundRuntime: owns all the advanced wave sounds.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_AdvancedWaveSound.h"
namespace nn { namespace atk { namespace detail {
// 0x10e7660 _ZN2nn3atk6detail24AdvancedWaveSoundRuntimeC2Ev
AdvancedWaveSoundRuntime::AdvancedWaveSoundRuntime() {}
// 0x10e7680 _ZN2nn3atk6detail24AdvancedWaveSoundRuntimeD2Ev
AdvancedWaveSoundRuntime::~AdvancedWaveSoundRuntime() {}
// 0x10e7690 _ZN2nn3atk6detail24AdvancedWaveSoundRuntime10InitializeEiPPvPKv
bool AdvancedWaveSoundRuntime::Initialize(int soundCount, void** pointer, const void* end) {
    if ((reinterpret_cast<uintptr_t>(*pointer) & 63) == 0) {
        const OutputBusMixSettings settings = GetOutputBusMixSettings(); const size_t size = (SoundInstanceManager<AdvancedWaveSound>::GetObjectSize(settings) * soundCount + 63) & ~static_cast<size_t>(63);
        char* next = static_cast<char*>(*pointer) + size; if (next - static_cast<const char*>(end) <= 0) { const int count = sounds.Create(*pointer, size, settings); *pointer = next; return count == soundCount; }
    }
    return false;
}
// 0x10e7740 _ZN2nn3atk6detail20SoundInstanceManagerINS1_17AdvancedWaveSoundEE6CreateEPvmRKNS0_20OutputBusMixSettingsE
// 0x10e81e0 _ZN2nn3atk6detail20SoundInstanceManagerINS1_17AdvancedWaveSoundEE5AllocEiiPv
template class SoundInstanceManager<AdvancedWaveSound>;
// 0x10e78a0 _ZN2nn3atk6detail24AdvancedWaveSoundRuntime8FinalizeEv
void AdvancedWaveSoundRuntime::Finalize() { sounds.Destroy(); }
// 0x10e7990 _ZN2nn3atk6detail24AdvancedWaveSoundRuntime21GetRequiredMemorySizeERKNS0_12SoundArchive22SoundArchivePlayerInfoEm
size_t AdvancedWaveSoundRuntime::GetRequiredMemorySize(const SoundArchive::SoundArchivePlayerInfo& info, size_t alignment) {
    const int count = info.waveSoundCount; const OutputBusMixSettings settings = GetOutputBusMixSettings();
    return (SoundInstanceManager<AdvancedWaveSound>::GetObjectSize(settings) * count + alignment - 1) & -static_cast<s64>(alignment);
}
// 0x10e79f0 _ZN2nn3atk6detail24AdvancedWaveSoundRuntime14SetupUserParamEPPvm
void AdvancedWaveSoundRuntime::SetupUserParam(void** buffer, size_t size) {
    char* p = static_cast<char*>(*buffer); for (SoundInstanceManager<AdvancedWaveSound>::SoundList::iterator it = sounds.freeList.begin(); it != sounds.freeList.end(); ++it) { (*it).userParam = p; (*it).userParamSize = size; p += size; } *buffer = p;
}
// 0x10e80d0 _ZN2nn3atk6detail24AdvancedWaveSoundRuntime10AllocSoundEjiiPKNS1_10BasicSound11AmbientInfoEPNS0_14OutputReceiverE
AdvancedWaveSound* AdvancedWaveSoundRuntime::AllocSound(u32 id, int priority, int ambientPriority, const BasicSound::AmbientInfo* ambientInfo, OutputReceiver* receiver) {
    AdvancedWaveSound* sound = sounds.Alloc(priority, ambientPriority, receiver); if (sound != nullptr) { sound->SetId(id); if (ambientInfo != nullptr) { sound->SetAmbientInfo(*ambientInfo); } } return sound;
}
// 0x10e8130 _ZN2nn3atk6detail24AdvancedWaveSoundRuntime10SetupSoundEPKNS0_12SoundArchiveEPKNS0_16SoundDataManagerEjPNS1_17AdvancedWaveSoundEPKNS3_9SoundInfoERKNS1_15StartInfoReaderE
SoundStartable::StartResult AdvancedWaveSoundRuntime::SetupSound(const SoundArchive* archive, const SoundDataManager* manager, u32 id, AdvancedWaveSound* sound, const SoundArchive::SoundInfo* info, const StartInfoReader& reader) {
    SoundArchive::AdvancedWaveSoundInfo waveInfo; if (!archive->ReadAdvancedWaveSoundInfo(id, &waveInfo)) { return SoundStartable::StartResult(SoundStartable::StartResult::ErrorInvalidSoundId); }
    const void* file = manager->GetFileAddress(info->fileId); if (file == nullptr) { return SoundStartable::StartResult(SoundStartable::StartResult::ErrorNotDataLoaded); }
    const void* waveArchive = static_cast<const FileManager&>(*manager).GetFile(waveInfo.waveSoundInfoIndex); if (waveArchive == nullptr) { return SoundStartable::StartResult(SoundStartable::StartResult::ErrorNotWaveArchiveLoaded); }
    driver::AdvancedWaveSoundPlayer::PrepareParameter parameter; parameter.waveArchiveId = waveInfo.waveSoundInfoIndex; parameter.updateType = reader.updateType; parameter.file = file; parameter.waveArchive = waveArchive;
    sound->Prepare(parameter); return SoundStartable::StartResult(SoundStartable::StartResult::Success);
}
} } }
