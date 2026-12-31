// nn::atk: a mixer between the voices and the final mix. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Command.h"
namespace nn { namespace atk {
using detail::driver::HardwareManager; using detail::DriverCommand;
namespace {
class ScopedLock { public: explicit ScopedLock(os::MutexType& m) : mutex(m) { os::LockMutex(&mutex); } ~ScopedLock() { os::UnlockMutex(&mutex); } os::MutexType& mutex; };
inline audio::AudioRendererConfig* GetConfig() { return HardwareManager::GetInstance().GetConfig(); }
inline size_t AlignUp(size_t value, size_t alignment) { return (value + alignment - 1) & ~(alignment - 1); }
inline float Clamp(float value, float low, float high) { return value > high ? high : value < low ? low : value; }
}
// 0x11185e0 _ZN2nn3atk6SubMixC2Ev
SubMix::SubMix() : referenceCount(0), destination(nullptr) {
    os::InitializeMutex(&volumeMutex, true, 0); os::InitializeMutex(&destinationMutex, true, 0);
    isAvailable = false; isUserMuteEnabled = false; hasDestination = false;
}
// 0x1118660 _ZN2nn3atk6SubMix21GetRequiredMemorySizeEiiiibb
size_t SubMix::GetRequiredMemorySize(int busCount, int channelCount, int destinationBusCount, int destinationChannelCount, bool isEffectEnabled, bool) {
    size_t size = AlignUp(OutputMixer::GetRequiredMemorySize(busCount, isEffectEnabled), 8);
    size += sizeof(float*) * (busCount * channelCount);
    size += sizeof(float) * (busCount * channelCount * destinationBusCount * destinationChannelCount);
    size += sizeof(bool) * busCount;
    size = AlignUp(size, 4); size += sizeof(OutputVolume) * busCount + sizeof(OutputVolume) * channelCount;
    return size;
}
// 0x11186d0 _ZN2nn3atk6SubMix10InitializeEiiiibbPvm
bool SubMix::Initialize(int busCount, int channelCount, int destinationBusCount, int destinationChannelCount, bool isEffectEnabled, bool, void* buffer, size_t size) {
    SubMixParameter parameter; parameter.busCount = busCount; parameter.channelCount = channelCount; parameter.destinationBusCount = destinationBusCount; parameter.destinationChannelCount = destinationChannelCount; parameter.isEffectEnabled = isEffectEnabled;
    return Initialize(parameter, buffer, size, false);
}
// 0x1118730 _ZN2nn3atk6SubMix10InitializeERKNS0_15SubMixParameterEPvmb
bool SubMix::Initialize(const SubMixParameter& parameter, void* buffer, size_t size, bool) {
    const int busCount_ = parameter.busCount, channelCount_ = parameter.channelCount; int destinationBusCount, destinationChannelCount_;
    if (parameter.destination != nullptr) { destinationBusCount = parameter.destination->GetBusCount(); destinationChannelCount_ = parameter.destination->GetChannelCount(); }
    else { destinationBusCount = parameter.destinationBusCount; destinationChannelCount_ = parameter.destinationChannelCount; }
    const bool isEffect = parameter.isEffectEnabled;
    audio::AudioRendererConfig* config = GetConfig(); const int sampleRate = HardwareManager::GetInstance().rendererSampleRate;
    BufferAllocator allocator(buffer, size);
    channelCount = channelCount_; busCount = busCount_; destinationChannelCount = destinationChannelCount_; hasDestination = false;
    const size_t effectSize = OutputMixer::GetRequiredMemorySize(busCount_, isEffect);
    OutputMixer::Initialize(busCount, isEffect, allocator.Allocate(effectSize, 8), effectSize);
    const int mixCount = busCount * channelCount;
    mixVolume = static_cast<float**>(allocator.Allocate(sizeof(float*), 8, mixCount));
    for (int i = 0; i < mixCount; ++i) {
        const int count = destinationChannelCount * destinationBusCount;
        mixVolume[i] = static_cast<float*>(allocator.Allocate(sizeof(float), 4, count));
        for (int j = 0; j < count; ++j) mixVolume[i][j] = 0.0f;
    }
    const int buses = destinationBusCount < busCount ? destinationBusCount : busCount, channels = destinationChannelCount < channelCount ? destinationChannelCount : channelCount;
    for (int i = 0; i < buses; ++i) for (int j = 0; j < channels; ++j) mixVolume[i * channelCount + j][i * destinationChannelCount + j] = 1.0f;
    volume.SetMute(false); volume.SetValue(1.0f, 0);
    isUserEffectEnabled = static_cast<bool*>(allocator.Allocate(sizeof(bool), 1, busCount));
    for (int i = 0; i < busCount; ++i) isUserEffectEnabled[i] = parameter.isUserEffectEnabled[i];
    busVolume = static_cast<OutputVolume*>(allocator.Allocate(sizeof(OutputVolume), 4, busCount));
    for (int i = 0; i < busCount; ++i) new (&busVolume[i]) OutputVolume();
    channelVolume = static_cast<OutputVolume*>(allocator.Allocate(sizeof(OutputVolume), 4, channelCount));
    for (int i = 0; i < channelCount; ++i) new (&channelVolume[i]) OutputVolume();
    HardwareManager::GetInstance().Lock(); const bool result = audio::AcquireSubMix(config, &mix, sampleRate, mixCount); HardwareManager::GetInstance().Unlock();
    isAvailable = result;
    if (result) HardwareManager::GetInstance().AddSubMix(this);
    return result;
}
// 0x1118be0 _ZN2nn3atk6SubMix8FinalizeEv
void SubMix::Finalize() {
    if (isAvailable) {
        HardwareManager::GetInstance().RemoveSubMix(this); isAvailable = false;
        HardwareManager::GetInstance().Lock(); audio::ReleaseSubMix(GetConfig(), &mix); HardwareManager::GetInstance().Unlock();
    }
    if (destination != nullptr) destination->AddReferenceCount(-1);
    destination = nullptr; mixVolume = nullptr; busVolume = nullptr; channelVolume = nullptr;
    OutputMixer::Finalize();
}
inline void SubMix::UpdateMixVolumeForChannel(int channel) {
    const int destinationBuses = destination->GetBusCount(), destinationChannels = destination->GetChannelCount();
    for (int i = 0; i < busCount; ++i) for (int j = 0; j < destinationBuses; ++j) for (int k = 0; k < destinationChannels; ++k) UpdateMixVolume(i, channel, j, k);
}
// 0x1118c70 _ZN2nn3atk6SubMix6UpdateEv
void SubMix::Update() {
    for (int i = 0; i < busCount; ++i) if (busVolume[i].Update()) UpdateMixVolume(i);
    for (int i = 0; i < channelCount; ++i) if (channelVolume[i].Update()) UpdateMixVolumeForChannel(i);
    if (volume.Update()) {
        float value; { ScopedLock lock(volumeMutex); value = volume.GetVolume(); }
        value = Clamp(value, -128.0f, 128.0f);
        audio::SetSubMixVolume(&mix, value);
    }
}
// 0x1118f90 _ZN2nn3atk6SubMix15UpdateMixVolumeEi
void SubMix::UpdateMixVolume(int bus) {
    const int destinationBuses = destination->GetBusCount(), destinationChannels = destination->GetChannelCount();
    for (int i = 0; i < channelCount; ++i) for (int j = 0; j < destinationBuses; ++j) for (int k = 0; k < destinationChannels; ++k) UpdateMixVolume(bus, i, j, k);
}
// 0x1119060 _ZN2nn3atk6SubMix15UpdateMixVolumeEiiii
void SubMix::UpdateMixVolume(int bus, int channel, int destinationBus, int destinationChannel) {
    const int source = channelCount * bus + channel, target = destinationChannelCount * destinationBus + destinationChannel; float value;
    { ScopedLock lock(volumeMutex); value = busVolume[bus].GetVolume() * channelVolume[channel].GetVolume() * mixVolume[source][target]; }
    value = Clamp(value, -128.0f, 128.0f);
    ScopedLock lock(destinationMutex);
    if (hasDestination) switch (destination->GetType()) {
    case Type_SubMix: audio::SetSubMixMixVolume(&mix, static_cast<SubMix*>(destination)->GetAudioSubMix(), value, source, target); break;
    case Type_FinalMix: audio::SetSubMixMixVolume(&mix, static_cast<FinalMix*>(destination)->GetAudioFinalMix(), value, source, target); break;
    default: NN_UNEXPECTED_DEFAULT;
    }
}
// 0x1119250 _ZN2nn3atk6SubMix14SetDestinationEPNS0_11OutputMixerE
void SubMix::SetDestination(OutputMixer* mixer) {
    {
        ScopedLock lock(destinationMutex); hasDestination = false;
        if (destination != nullptr) destination->AddReferenceCount(-1);
        destination = mixer; destination->AddReferenceCount(1);
    }
    DriverCommand& manager = DriverCommand::GetInstance();
    detail::DriverCommandSubMixUpdateDestination* command = manager.AllocateCommand<detail::DriverCommandSubMixUpdateDestination>();
    command->id = detail::DriverCommandId_SubMixUpdateDestination; command->mix = this;
    manager.PushCommand(command);
    AddReferenceCount(1);
}
// 0x1119300 _ZN2nn3atk6SubMix18SetDestinationImplEv
void SubMix::SetDestinationImpl() {
    audio::AudioRendererConfig* config = GetConfig();
    {
        ScopedLock lock(destinationMutex);
        switch (destination->GetType()) {
        case Type_SubMix: audio::SetSubMixDestination(config, &mix, static_cast<SubMix*>(destination)->GetAudioSubMix()); break;
        case Type_FinalMix: audio::SetSubMixDestination(config, &mix, static_cast<FinalMix*>(destination)->GetAudioFinalMix()); break;
        default: NN_UNEXPECTED_DEFAULT;
        }
        hasDestination = true;
    }
    for (int i = 0; i < busCount; ++i) UpdateMixVolume(i);
}
inline void SubMix::SetMixVolume(int bus, int channel, int destinationBus, int destinationChannel, float value) {
    { ScopedLock lock(volumeMutex); mixVolume[channelCount * bus + channel][destinationChannelCount * destinationBus + destinationChannel] = value; }
    DriverCommand& manager = DriverCommand::GetInstance();
    detail::DriverCommandSubMixUpdateMixVolume* command = manager.AllocateCommand<detail::DriverCommandSubMixUpdateMixVolume>();
    command->id = detail::DriverCommandId_SubMixUpdateMixVolume; command->mix = this; command->bus = bus; command->channel = channel; command->destinationBus = destinationBus; command->destinationChannel = destinationChannel;
    manager.PushCommand(command);
    AddReferenceCount(1);
}
// 0x1119460 _ZN2nn3atk6SubMix7SetSendEiif
void SubMix::SetSend(int bus, int destinationBus, float send) {
    const int destinationChannels = destination->GetChannelCount();
    for (int i = 0; i < channelCount; ++i) for (int j = 0; j < destinationChannels; ++j) {
        if (i == j) SetMixVolume(bus, i, destinationBus, j, send); else SetMixVolume(bus, i, destinationBus, j, 0.0f);
    }
}
// 0x11195c0 _ZN2nn3atk6SubMix12SetBusVolumeEifi
void SubMix::SetBusVolume(int bus, float value, int time) { ScopedLock lock(volumeMutex); busVolume[bus].SetValue(value, time); }
// 0x1119680 _ZN2nn3atk6SubMix10SetBusMuteEib
void SubMix::SetBusMute(int bus, bool isMuted) { ScopedLock lock(volumeMutex); busVolume[bus].SetMute(isMuted); }
// 0x11196e0 _ZNK2nn3atk6SubMix19IsUserEffectEnabledEi
bool SubMix::IsUserEffectEnabled(int bus) const { return isUserEffectEnabled[bus]; }
// 0x11196f0 _ZN2nn3atk6SubMix18SetUserMuteEnabledEb
void SubMix::SetUserMuteEnabled(bool value) { isUserMuteEnabled = value; }
// 0x1119700 _ZN2nn3atk6SubMix18SetMuteForChannelsEPKNS0_12ChannelIndexEii
void SubMix::SetMuteForChannels(const ChannelIndex* index, int count, int bus) {
    const int destinationBuses = destination->GetBusCount(), destinationChannels = destination->GetChannelCount(); bool isChanged = false;
    for (int i = 0; i < channelCount; ++i) {
        bool isUsed = false; for (int j = 0; j < count; ++j) isUsed |= i == static_cast<int>(index[j]);
        if (isUsed) continue;
        ScopedLock lock(volumeMutex); float* line = mixVolume[channelCount * bus + i];
        for (int j = 0; j < destinationBuses; ++j) for (int k = 0; k < destinationChannels; ++k) line[j * destinationChannelCount + k] = 0.0f;
        isChanged = true;
    }
    if (isChanged) UpdateMixVolume(bus);
}
// 0x1119af0 _ZN2nn3atk6SubMix13AddEffectImplEPNS0_10EffectBaseEiPvm
void SubMix::AddEffectImpl(EffectBase* effect, int bus, void* buffer, size_t size) {
    OutputMixer::AddEffectImpl(effect, bus, buffer, size);
    if (isUserMuteEnabled) {
        ChannelIndex index[6]; for (int i = 0; i < 6; ++i) index[i] = static_cast<ChannelIndex>(6);
        effect->GetChannel(index, effect->V48()); SetMuteForChannels(index, effect->V48(), bus);
    }
}
// 0x1119b90 _ZN2nn3atk6SubMix13AddEffectImplEPNS0_9EffectAuxEiPvm
void SubMix::AddEffectImpl(EffectAux* effect, int bus, void* buffer, size_t size) {
    OutputMixer::AddEffectImpl(effect, bus, buffer, size);
    if (isUserMuteEnabled) {
        ChannelIndex index[6]; for (int i = 0; i < 6; ++i) index[i] = static_cast<ChannelIndex>(6);
        effect->GetChannel(index, 6); SetMuteForChannels(index, 6, bus);
    }
}
// 0x1119c00 _ZNK2nn3atk6SubMix7GetTypeEv
OutputMixer::Type SubMix::GetType() const { return Type_SubMix; }
// 0x1119c10 _ZNK2nn3atk6SubMix15GetChannelCountEv
int SubMix::GetChannelCount() const { return channelCount; }
// 0x1119c20 _ZNK2nn3atk6SubMix11GetBusCountEv
int SubMix::GetBusCount() const { return busCount; }
// 0x1119c30 _ZN2nn3atk6SubMix17AddReferenceCountEi
void SubMix::AddReferenceCount(int count) { referenceCount += count; }
} }
