// nn::atk::OutputBusMix: what the program sets for each bus beyond the four sends of a sound. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Channel.h"
namespace nn { namespace atk {
namespace { const int DefaultBusCount = 4; inline int Min(int a, int b) { return a < b ? a : b; } }
size_t GetBusMixBufferSize(int busCount); size_t GetBusVolumesBufferSize(int busCount); bool InitializeBusMix(BusMix* mix, void* buffer, size_t size, int busCount); bool InitializeBusVolumes(BusVolumes* volumes, void* buffer, size_t size, int busCount);   // 0x10ebca0, 0x10f00c0, 0x10ebcb0, 0x10f00d0
void ResetBusMix(BusMix* mix); void ResetBusVolumes(BusVolumes* volumes); void CopyBusVolumes(BusVolumes* volumes, const BusVolumes* source);   // 0x10ebd60, 0x10f0120, 0x10f0160
namespace {
inline void ResetSends(BusSends* sends) { for (int i = 0; i < sends->count; i++) { const_cast<float*>(sends->values)[i] = 0.0f; } }
inline void InitializeSends(BusSends* sends, void* buffer, int count) { sends->values = static_cast<float*>(buffer); sends->count = count; ResetSends(sends); }
inline void CopySends(BusSends* sends, const BusSends* source) {
    const int count = Min(source->count, sends->count);
    for (int i = 0; i < count; i++) { const_cast<float*>(sends->values)[i] = source->values[i]; } for (int i = count; i < sends->count; i++) { const_cast<float*>(sends->values)[i] = 0.0f; }
}
struct NewSends : BusSends { NewSends() { values = nullptr; count = 0; } }; struct NewMix : BusMix { NewMix() { isUsed = 0; buses.flags = nullptr; } }; struct NewVolumes : BusVolumes { NewVolumes() { mute.flags = nullptr; mute.count = 0; isUsed = 0; volume = 1.0f; } };
}
// 0x10eb670 _ZN2nn3atk12OutputBusMix21GetRequiredMemorySizeERKNS0_20OutputBusMixSettingsE
size_t OutputBusMix::GetRequiredMemorySize(const OutputBusMixSettings& settings) {
    size_t size = 0;
    if (settings.busCount > DefaultBusCount) { size += sizeof(BusSends) + (settings.busCount - DefaultBusCount) * sizeof(float); }
    if (settings.isMixUsed) { size += sizeof(BusMix) + GetBusMixBufferSize(settings.busCount); }
    if (settings.isVolumeUsed) { size += sizeof(BusVolumes) + GetBusVolumesBufferSize(settings.busCount); }
    return size;
}
// 0x10eb6e0 _ZN2nn3atk12OutputBusMix10InitializeEPvmRKNS0_20OutputBusMixSettingsE
void OutputBusMix::Initialize(void* buffer, size_t, const OutputBusMixSettings& settings) {
    char* p = static_cast<char*>(buffer);
    if (settings.busCount > DefaultBusCount) {
        sends = reinterpret_cast<BusSends*>(p); new (sends) NewSends(); p += sizeof(BusSends);
        const int count = settings.busCount - DefaultBusCount; const size_t n = count * sizeof(float); InitializeSends(sends, p, count); p += n;
    }
    if (settings.isMixUsed) { mix = reinterpret_cast<BusMix*>(p); new (mix) NewMix(); p += sizeof(BusMix); const size_t n = GetBusMixBufferSize(settings.busCount); InitializeBusMix(mix, p, n, settings.busCount); p += n; }
    if (settings.isVolumeUsed) { volumes = reinterpret_cast<BusVolumes*>(p); new (volumes) NewVolumes(); p += sizeof(BusVolumes); const size_t n = GetBusVolumesBufferSize(settings.busCount); InitializeBusVolumes(volumes, p, n, settings.busCount); }
}
// 0x10eb800 _ZN2nn3atk12OutputBusMix5ResetEv
void OutputBusMix::Reset() {
    if (sends != nullptr) { ResetSends(sends); }
    if (mix != nullptr) { ResetBusMix(mix); }
    if (volumes != nullptr) { ResetBusVolumes(volumes); }
}
// 0x10eb870 _ZNK2nn3atk12OutputBusMix9GetBufferEv
void* OutputBusMix::GetBuffer() const { if (sends != nullptr) { return sends; } if (mix != nullptr) { return mix; } return volumes; }
// 0x10eb970 _ZN2nn3atk16SetBusMixVolumesEPNS0_12OutputBusMixEPKv
void SetBusMixVolumes(OutputBusMix* mix, const void* volumes) { memcpy(mix->mix->volumes, volumes, sizeof(mix->mix->volumes)); }
// 0x10ebaa0 _ZN2nn3atk12OutputBusMixaSERKS1_
OutputBusMix& OutputBusMix::operator=(const OutputBusMix& source) {
    if (sends != nullptr) { if (source.sends != nullptr) { CopySends(sends, source.sends); } else { ResetSends(sends); } }
    if (mix != nullptr && source.mix != nullptr) {
        mix->isUsed = source.mix->isUsed;
        if (mix->isUsed) {
            memcpy(mix->volumes, source.mix->volumes, sizeof(mix->volumes));
            int count = mix->buses.count; if (source.mix->buses.count < count) { count = source.mix->buses.count; }
            for (int i = 0; i < count; i++) { mix->buses.flags[i] = source.mix->buses.flags[i]; }
            if (count < mix->buses.count) { for (int i = count; mix->buses.count; i++) { mix->buses.flags[i] = 0; } }   // the game's loop never ends here
        }
    }
    if (volumes != nullptr) { if (source.volumes != nullptr) { CopyBusVolumes(volumes, source.volumes); } else { ResetBusVolumes(volumes); } }
    return *this;
}
} }
