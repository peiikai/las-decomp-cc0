// nn::atk: the output mixers, which add up the channels of the sounds and hold the effects of their buses. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Command.h"
namespace nn { namespace atk {
using detail::driver::HardwareManager; using detail::DriverCommand;
namespace {
class ScopedLock { public: explicit ScopedLock(os::MutexType& m) : mutex(m) { os::LockMutex(&mutex); } ~ScopedLock() { os::UnlockMutex(&mutex); } os::MutexType& mutex; };
inline audio::AudioRendererConfig* GetConfig() { return HardwareManager::GetInstance().GetConfig(); }
}
// 0x1117a40 _ZN2nn3atk11OutputMixerC2Ev
OutputMixer::OutputMixer() { os::InitializeMutex(&effectMutex, true, 0); isEffectEnabled = false; effectList = nullptr; effectAuxList = nullptr; }
// 0x1117a80 _ZN2nn3atk11OutputMixer21GetRequiredMemorySizeEib
size_t OutputMixer::GetRequiredMemorySize(int busCount, bool isEffectEnabled) { return isEffectEnabled ? (sizeof(EffectList) + sizeof(EffectAuxList)) * busCount : 0; }
// 0x1117a90 _ZN2nn3atk11OutputMixer10InitializeEibPvm
void OutputMixer::Initialize(int busCount, bool isEnabled, void* buffer, size_t size) {
    if (isEnabled) {
        BufferAllocator allocator(buffer, size);
        effectList = static_cast<EffectList*>(allocator.Allocate(sizeof(EffectList), 8, busCount));
        for (int i = 0; i < busCount; ++i) new (&effectList[i]) EffectList();
        effectAuxList = static_cast<EffectAuxList*>(allocator.Allocate(sizeof(EffectAuxList), 8, busCount));
        for (int i = 0; i < busCount; ++i) new (&effectAuxList[i]) EffectAuxList();
    }
    isEffectEnabled = isEnabled;
}
// 0x1117c30 _ZN2nn3atk11OutputMixer8FinalizeEv
void OutputMixer::Finalize() { isEffectEnabled = false; effectAuxList = nullptr; effectList = nullptr; }
// 0x1117c40 _ZN2nn3atk11OutputMixer9HasEffectEi
bool OutputMixer::HasEffect(int bus) {
    if (!isEffectEnabled) return false;
    ScopedLock lock(effectMutex);
    if (effectList[bus].empty() && effectAuxList[bus].empty()) return false;
    return true;
}
// 0x1117cd0 _ZN2nn3atk11OutputMixer12AppendEffectEPNS0_10EffectBaseEiPvm
bool OutputMixer::AppendEffect(EffectBase* effect, int bus, void* buffer, size_t size) {
    EffectBase::ConvertSampleRateToInt(effect->GetSampleRate());
    DriverCommand& manager = DriverCommand::GetInstance();
    detail::DriverCommandEffect* command = manager.AllocateCommand<detail::DriverCommandEffect>();
    command->id = detail::DriverCommandId_EffectAppend; command->bus = bus; command->effect = effect; command->buffer = buffer; command->size = size; command->mixer = this;
    manager.PushCommand(command);
    AddReferenceCount(1); return true;
}
// 0x1117d80 _ZN2nn3atk11OutputMixer11ClearEffectEi
bool OutputMixer::ClearEffect(int bus) {
    DriverCommand& manager = DriverCommand::GetInstance();
    detail::DriverCommandEffect* command = manager.AllocateCommand<detail::DriverCommandEffect>();
    command->id = detail::DriverCommandId_EffectClear; command->bus = bus; command->mixer = this;
    manager.PushCommand(command);
    const u32 tag = manager.FlushCommand(true); manager.WaitCommandReply(tag); return true;
}
// 0x1117e00 _ZN2nn3atk11OutputMixer15UpdateEffectAuxEv
void OutputMixer::UpdateEffectAux() {
    ScopedLock lock(effectMutex);
    const int count = GetBusCount();
    for (int i = 0; i < count; ++i) for (EffectAuxList::iterator it = effectAuxList[i].begin(); it != effectAuxList[i].end(); ++it) it->Update();
}
// 0x1117ea0 _ZN2nn3atk11OutputMixer18OnChangeOutputModeEv
void OutputMixer::OnChangeOutputMode() {
    ScopedLock lock(effectMutex);
    const int count = GetBusCount();
    for (int i = 0; i < count; ++i) for (EffectAuxList::iterator it = effectAuxList[i].begin(); it != effectAuxList[i].end(); ++it) it->OnChangeOutputMode();
}
// 0x1117f40 _ZN2nn3atk11OutputMixer13AddEffectImplEPNS0_10EffectBaseEiPvm
void OutputMixer::AddEffectImpl(EffectBase* effect, int bus, void* buffer, size_t size) {
    HardwareManager& manager = HardwareManager::GetInstance();
    if ((manager.rendererSampleRate == 32000 && effect->GetSampleRate() == EffectBase::SampleRate_32000) || (manager.rendererSampleRate == 48000 && effect->GetSampleRate() == EffectBase::SampleRate_48000)) {
        effect->SetEffectBuffer(buffer, size);
        if (effect->AddEffect(GetConfig(), this)) {
            s8 list[6]; const int count = GetChannelCount();
            for (int i = 0; i < count; ++i) list[i] = static_cast<s8>(count * bus + i);
            effect->SetChannel(list, list, count, count);
            ScopedLock lock(effectMutex); effectList[bus].push_back(*effect);
        }
    }
}
// 0x1118100 _ZN2nn3atk11OutputMixer13AddEffectImplEPNS0_9EffectAuxEiPvm
void OutputMixer::AddEffectImpl(EffectAux* effect, int bus, void* buffer, size_t size) {
    if (!effect->Initialize()) return;
    effect->SetEffectBuffer(buffer, size);
    if (effect->AddEffect(GetConfig(), reinterpret_cast<const audio::AudioRendererParameter*>(&HardwareManager::GetInstance().rendererSampleRate), this)) {
        s8 list[6]; const int count = GetChannelCount();
        for (int i = 0; i < count; ++i) list[i] = static_cast<s8>(count * bus + i);
        effect->SetChannel(list, list, count, count);
        ScopedLock lock(effectMutex); effectAuxList[bus].push_back(*effect);
    }
}
// OPEN 0x1118280 _ZN2nn3atk11OutputMixer16RemoveEffectImplEPNS0_10EffectBaseEi: x8 and x9 are swapped (7 words)
void OutputMixer::RemoveEffectImpl(EffectBase* effect, int bus) {
    HardwareManager& manager = HardwareManager::GetInstance();
    ScopedLock lock(effectMutex);
    for (EffectList::iterator it = effectList[bus].begin(); it != effectList[bus].end(); ++it) {
        if (&*it == effect) { it->RemoveEffect(manager.GetConfig(), this); effectList[bus].erase(it); AddReferenceCount(-1); break; }
    }
}
// 0x1118360 _ZN2nn3atk11OutputMixer16RemoveEffectImplEPNS0_9EffectAuxEi
void OutputMixer::RemoveEffectImpl(EffectAux* effect, int bus) {
    HardwareManager& manager = HardwareManager::GetInstance();
    ScopedLock lock(effectMutex);
    for (EffectAuxList::iterator it = effectAuxList[bus].begin(); it != effectAuxList[bus].end(); ++it) {
        if (&*it == effect) { it->RemoveEffect(manager.GetConfig(), this); it->Finalize(); effectAuxList[bus].erase(it); AddReferenceCount(-1); break; }
    }
}
// 0x1118450 _ZN2nn3atk11OutputMixer15ClearEffectImplEi
void OutputMixer::ClearEffectImpl(int bus) {
    audio::AudioRendererConfig* config = GetConfig();
    ScopedLock lock(effectMutex);
    int count = 0;
    for (EffectList::iterator it = effectList[bus].begin(); it != effectList[bus].end(); ++it) { it->RemoveEffect(config, this); ++count; }
    effectList[bus].clear();
    for (EffectAuxList::iterator it = effectAuxList[bus].begin(); it != effectAuxList[bus].end(); ++it) { it->RemoveEffect(config, this); it->Finalize(); ++count; }
    effectAuxList[bus].clear();
    AddReferenceCount(-count);
}
} }
