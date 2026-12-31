// nn::atk::BusMix and BusVolumes: the parts of an OutputBusMix with a value or a switch for each bus. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Channel.h"
namespace nn { namespace atk {
namespace { inline int Min(int a, int b) { return a < b ? a : b; } }
size_t GetBusMixBufferSize(int busCount); size_t GetBusVolumesBufferSize(int busCount); bool InitializeBusMix(BusMix* mix, void* buffer, size_t size, int busCount); bool InitializeBusVolumes(BusVolumes* volumes, void* buffer, size_t size, int busCount);   // 0x10ebca0, 0x10f00c0, 0x10ebcb0, 0x10f00d0
void ResetBusMix(BusMix* mix); void ResetBusVolumes(BusVolumes* volumes); void CopyBusVolumes(BusVolumes* volumes, const BusVolumes* source);   // 0x10ebd60, 0x10f0120, 0x10f0160, 0x10ebaa0
// 0x10ebcb0 _ZN2nn3atk16InitializeBusMixEPNS0_6BusMixEPvmi
bool InitializeBusMix(BusMix* mix, void* buffer, size_t, int busCount) { mix->buses.flags = static_cast<u8*>(buffer); for (int i = 0; i < busCount; i++) { mix->buses.flags[i] = 0; } mix->buses.count = busCount; return true; }
// 0x10ebd60 _ZN2nn3atk11ResetBusMixEPNS0_6BusMixE
void ResetBusMix(BusMix* mix) { for (int c = 0; c < 2; c++) { for (int i = 0; i < 24; i++) { mix->volumes[c][i] = 1.0f; } } mix->isUsed = 0; for (int i = 0; i < mix->buses.count; i++) { mix->buses.flags[i] = 0; } }
// 0x10f0160 _ZN2nn3atk14CopyBusVolumesEPNS0_10BusVolumesEPKS1_
void CopyBusVolumes(BusVolumes* volumes, const BusVolumes* source) {
    const int count = Min(source->mute.count, volumes->mute.count);
    for (int i = 0; i < count; i++) { volumes->mute.flags[i] = source->mute.flags[i]; } for (int i = count; i < volumes->mute.count; i++) { volumes->mute.flags[i] = 0; }
    volumes->isUsed = source->isUsed; volumes->volume = source->volume;
}
} }
