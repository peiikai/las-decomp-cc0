// nn::atk::SoundSystem: start and end of the sound library.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundSystem.h"
namespace nn { namespace util { void ReferSymbol(const void*); }
namespace atk {
using detail::driver::HardwareManager; using detail::driver::SoundThread; using detail::driver::MultiVoiceTable; using detail::driver::ChannelManager; using detail::DriverCommand; using detail::TaskManager; using detail::TaskThread;
namespace { extern const char MiddlewareInfo[] __attribute__((visibility("hidden"))) = "SDK MW+Nintendo+NintendoWare_Atk-8_2_0-Release"; }
bool SoundSystem::s_IsInitialized, SoundSystem::s_IsCommandInitialized; int SoundSystem::s_VoiceCount; size_t SoundSystem::s_CommandBufferSize, SoundSystem::s_TaskCommandBufferSize; void* SoundSystem::s_PerformanceBuffer; size_t SoundSystem::s_PerformanceBufferSize;
int SoundSystem::s_SampleRate, SoundSystem::s_EffectCount, SoundSystem::s_SubMixCount, SoundSystem::s_MixBufferCount; bool SoundSystem::s_IsProfilerEnabled, SoundSystem::s_IsStereoSubMixUsed, SoundSystem::s_IsDetailedProfilerEnabled, SoundSystem::s_IsAdditionalSubMixUsed, SoundSystem::s_IsEffectEnabled, SoundSystem::s_IsRecordingEnabled, SoundSystem::s_IsBufferSinkEnabled, SoundSystem::s_IsSubMixUsedParam, SoundSystem::s_IsSubMixUsed, SoundSystem::s_IsStereo, SoundSystem::s_IsBusVolumeUsed, SoundSystem::s_IsSoundThreadCreated = true;
bool SoundSystem::s_IsVoiceDropEnabled, SoundSystem::s_IsLowPassTableUnused, SoundSystem::s_IsManualExecution, SoundSystem::s_IsUserMuteEnabled, SoundSystem::s_IsUserSubMixUsed, SoundSystem::s_IsRendererErrorChecked, SoundSystem::s_IsBusMixUsed; int SoundSystem::s_BusCount; void* SoundSystem::s_SoundThreadStack; size_t SoundSystem::s_SoundThreadStackSize; void* SoundSystem::s_TaskThreadStack; size_t SoundSystem::s_TaskThreadStackSize;
int SoundSystem::s_TaskThreadPriorityKind; bool SoundSystem::s_IsTaskThreadCreated = true; int SoundSystem::s_CommandQueueCount, SoundSystem::s_TaskCommandQueueCount; detail::MemoryPool SoundSystem::s_MemoryPool; bool SoundSystem::s_IsVoiceMemoryInWorkBuffer = true, SoundSystem::s_IsSuspended;
namespace {
inline const int& Max(const int& a, const int& b) { return a < b ? b : a; } inline const int& Min(const int& a, const int& b) { return b < a ? b : a; }
inline OutputBusMixSettings MakeBusMixSettings(const SoundSystemParam& param) { OutputBusMixSettings settings; settings.isMixUsed = param.isBusMixUsed; settings.isVolumeUsed = param.isBusVolumeUsed; settings.busCount = Min(Max(param.busCount, 1), 24); return settings; }
inline void* AlignPointer(void* p, size_t alignment) { return reinterpret_cast<void*>(util::AlignUp(reinterpret_cast<size_t>(p), alignment)); }
inline void* Offset(void* p, size_t size) { return reinterpret_cast<void*>(reinterpret_cast<size_t>(p) + size); }
inline size_t AddHardwareMemSize(size_t size, const SoundSystemParam& param) {
    HardwareManager::Parameter parameter; SoundSystem::SetupHardwareManagerParam(&parameter, param);
    if (param.isProfilerEnabled) { size += HardwareManager::GetInstance().GetRequiredPerformanceMemorySize(parameter) * 3; size += 0x1040; } else { size += 0x1000; }
    if (param.isRecordingEnabled) { size += HardwareManager::GetInstance().GetRequiredRecordingMemorySize(parameter); }
    return size + HardwareManager::GetInstance().GetRequiredMemorySize(parameter);
}
inline size_t GetBufferSinkMemSize(const SoundSystemParam& param) { HardwareManager::Parameter p; SoundSystem::SetupHardwareManagerParam(&p, param); return HardwareManager::GetInstance().GetRequiredBufferSinkMemorySize(p); }
inline size_t GetVoiceMemSize(const SoundSystemParam& param) { const OutputBusMixSettings s = MakeBusMixSettings(param); const size_t channelSize = ChannelManager::GetInstance().GetRequiredMemorySize(param.voiceCount * 2, s); return util::AlignUp(channelSize + HardwareManager::GetInstance().GetRequiredVoiceMemorySize(param.voiceCount), 0x1000); }
}
// 0x10e65a0 _ZN2nn3atk11SoundSystem16SoundSystemParamC2Ev
SoundSystem::SoundSystemParam::SoundSystemParam() : soundThreadPriority(4), soundThreadStackSize(0x4000), soundThreadCommandBufferSize(0x20000), soundThreadCommandQueueCount(0x20), taskThreadPriority(3), taskThreadStackSize(0x4000), taskThreadCommandBufferSize(0x2000), taskThreadCommandQueueCount(0x20), taskThreadPriorityKind(1),
    rendererSampleRate(48000), effectCount(10), voiceCount(0x60), p5c(0x200), isProfilerEnabled(false), isDetailedProfilerEnabled(false), isRecordingEnabled(false), isBufferSinkEnabled(false), recordingSampleCount(8), soundThreadCore(0), taskThreadCore(0),
    isStereoSubMixUsed(false), isAdditionalSubMixUsed(false), isTaskThreadCreated(true), isSoundThreadCreated(true), isVoiceMemoryInWorkBuffer(true), isBufferSinkInWorkBuffer(true), isEffectEnabled(true), isSubMixUsed(true), isStereo(false), isVoiceDropEnabled(true), isDownMixEnabled(false), isLowPassTableUnused(false), isUserMuteEnabled(false), isEffectMuteUpdated(false), isFrontBypass(false), isManualExecution(false), isUserSubMixUsed(false),
    subMixCount(0), subMixBusCount(0), mixBufferCount(-1), busCount(4), isRendererErrorChecked(false), isBusMixUsed(false), isBusVolumeUsed(false) {}
// 0x10e6630 _ZN2nn3atk11SoundSystem18GetRequiredMemSizeERKNS1_16SoundSystemParamE
size_t SoundSystem::GetRequiredMemSize(const SoundSystemParam& param) {
    const OutputBusMixSettings settings = MakeBusMixSettings(param);
    size_t size = param.taskThreadStackSize; size += MultiVoiceTable::GetInstance().GetRequiredMemorySize(param.voiceCount, settings); size += param.soundThreadStackSize; size = AddHardwareMemSize(size, param);
    const size_t commandSize = DriverCommand::GetInstance().GetRequiredMemorySize(param.soundThreadCommandBufferSize, param.soundThreadCommandQueueCount);
    size += commandSize + DriverCommand::GetInstanceForTaskThread().GetRequiredMemorySize(param.taskThreadCommandBufferSize, param.taskThreadCommandQueueCount); size += 0x1000;
    if (param.isBufferSinkEnabled && param.isBufferSinkInWorkBuffer) { size += GetBufferSinkMemSize(param); }
    if (param.isVoiceMemoryInWorkBuffer) { size += GetVoiceMemSize(param); size += 0x1000; }
    return size;
}
// 0x10e6840 _ZN2nn3atk11SoundSystem25SetupHardwareManagerParamEPNS0_6detail6driver15HardwareManager9ParameterERKNS1_16SoundSystemParamE
void SoundSystem::SetupHardwareManagerParam(HardwareManager::Parameter* p, const SoundSystemParam& param) {
    p->sampleRate = param.rendererSampleRate; p->effectCount = param.effectCount; p->isProfilerEnabled = param.isProfilerEnabled; p->voiceCount = param.voiceCount; p->isEffectEnabled = param.isEffectEnabled; p->isStereo = param.isStereo; p->isRecordingEnabled = param.isRecordingEnabled; p->recordingSampleCount = param.recordingSampleCount;
    p->isBufferSinkEnabled = param.isBufferSinkEnabled; p->isMemoryPoolAttachChecked = param.isSoundThreadCreated; p->isVoiceDropEnabled = param.isVoiceDropEnabled; p->isDownMixEnabled = param.isDownMixEnabled; p->isLowPassTableUnused = param.isLowPassTableUnused; p->isUserMuteEnabled = param.isUserMuteEnabled;
    p->isEffectMuteUpdated = param.isEffectMuteUpdated; p->isFrontBypass = param.isFrontBypass; p->isManualExecution = param.isManualExecution; p->isRendererErrorChecked = param.isRendererErrorChecked;
    const int mixBufferCount = param.GetMixBufferCount();
    p->SetMixCounts(param.isStereo, param.isEffectEnabled, param.isSubMixUsed, param.isStereoSubMixUsed, param.isAdditionalSubMixUsed, param.isUserSubMixUsed, param.subMixCount, mixBufferCount);
}
// OPEN 0x10e6920 _ZN2nn3atk11SoundSystem14InitializeImplEPNS_6ResultERKNS1_16SoundSystemParamERKNS1_7BuffersE: order of the stores into the many statics (loads run ahead in the game), 221 of 359 words
bool SoundSystem::InitializeImpl(Result* out, const SoundSystemParam& param, const Buffers& buffers) {
    util::ReferSymbol(MiddlewareInfo); const OutputBusMixSettings settings = MakeBusMixSettings(param);
    if (s_IsInitialized) { if (out != nullptr) { *out = Result{0}; } return true; }
    void* buffer = buffers.workBuffer; void* voiceBuffer = buffers.voiceBuffer; void* sinkBuffer = buffers.sinkBuffer;
    if (!s_IsCommandInitialized) {
        const size_t commandSize = DriverCommand::GetInstance().GetRequiredMemorySize(param.soundThreadCommandBufferSize, param.soundThreadCommandQueueCount); const size_t taskCommandSize = DriverCommand::GetInstanceForTaskThread().GetRequiredMemorySize(param.taskThreadCommandBufferSize, param.taskThreadCommandQueueCount);
        SetupCommandManagers(param, buffer); buffer = Offset(buffer, commandSize); buffer = Offset(buffer, taskCommandSize);
    }
    buffer = AlignPointer(buffer, 0x1000); HardwareManager::Parameter parameter; SetupHardwareManagerParam(&parameter, param); s_VoiceCount = param.voiceCount;
    size_t size = HardwareManager::GetInstance().GetRequiredMemorySize(parameter); const size_t voiceSize = HardwareManager::GetInstance().GetRequiredVoiceMemorySize(s_VoiceCount);
    if (param.isRecordingEnabled) { size += HardwareManager::GetInstance().GetRequiredRecordingMemorySize(parameter); }
    size_t sinkSize; if (param.isBufferSinkEnabled) { sinkSize = HardwareManager::GetInstance().GetRequiredBufferSinkMemorySize(parameter); } else { sinkBuffer = nullptr; sinkSize = 0; }
    const Result result = HardwareManager::GetInstance().Initialize(buffer, size, voiceBuffer, voiceSize, sinkBuffer, sinkSize, parameter); if (out != nullptr) { *out = result; }
    if (result.value != 0) { if (s_IsCommandInitialized) { DriverCommand::GetInstance().Finalize(); DriverCommand::GetInstanceForTaskThread().Finalize(); s_CommandBufferSize = 0; s_TaskCommandBufferSize = 0; } return false; }
    buffer = Offset(buffer, size); void* channelBuffer = Offset(voiceBuffer, voiceSize); void* performanceBuffer = nullptr; size_t performanceSize = 0;
    if (param.isProfilerEnabled) { performanceBuffer = AlignPointer(buffer, 0x40); performanceSize = HardwareManager::GetInstance().GetRequiredPerformanceMemorySize(parameter) * 3; buffer = Offset(performanceBuffer, performanceSize); }
    s_PerformanceBuffer = performanceBuffer; s_PerformanceBufferSize = performanceSize;
    s_SampleRate = param.rendererSampleRate; s_EffectCount = param.effectCount; s_SubMixCount = param.subMixCount; s_MixBufferCount = param.GetMixBufferCount(); s_IsProfilerEnabled = param.isProfilerEnabled; s_IsDetailedProfilerEnabled = param.isDetailedProfilerEnabled; s_IsStereoSubMixUsed = param.isStereoSubMixUsed; s_IsAdditionalSubMixUsed = param.isAdditionalSubMixUsed; s_IsEffectEnabled = param.isEffectEnabled;
    s_IsRecordingEnabled = param.isRecordingEnabled; s_IsBufferSinkEnabled = param.isBufferSinkEnabled; s_IsSubMixUsed = parameter.isSubMixUsed; s_IsSubMixUsedParam = param.isSubMixUsed; s_IsStereo = param.isStereo; s_IsSoundThreadCreated = param.isSoundThreadCreated; s_IsVoiceDropEnabled = param.isVoiceDropEnabled; s_IsLowPassTableUnused = param.isLowPassTableUnused; s_IsManualExecution = param.isManualExecution; s_IsUserMuteEnabled = param.isUserMuteEnabled; s_IsUserSubMixUsed = param.isUserSubMixUsed; s_IsRendererErrorChecked = param.isRendererErrorChecked;
    s_IsBusMixUsed = param.isBusMixUsed; s_IsBusVolumeUsed = param.isBusVolumeUsed; s_BusCount = Min(Max(param.busCount, 1), 24);
    s_SoundThreadStack = AlignPointer(buffer, 0x1000); s_SoundThreadStackSize = param.soundThreadStackSize; buffer = Offset(s_SoundThreadStack, s_SoundThreadStackSize);
    SoundThread::GetInstance().Initialize(s_PerformanceBuffer, s_PerformanceBufferSize, s_IsProfilerEnabled, s_IsDetailedProfilerEnabled, s_IsManualExecution);
    void* taskStack = buffer; buffer = Offset(buffer, param.taskThreadStackSize); TaskManager::GetInstance().Initialize(param.isProfilerEnabled); s_TaskThreadStack = taskStack; s_TaskThreadStackSize = param.taskThreadStackSize; s_TaskThreadPriorityKind = param.taskThreadPriorityKind;
    MultiVoiceTable::GetInstance().GetRequiredMemorySize(s_VoiceCount, settings); MultiVoiceTable::GetInstance().Initialize(buffer, MultiVoiceTable::GetInstance().GetRequiredMemorySize(s_VoiceCount, settings), settings);
    const size_t channelSize = ChannelManager::GetInstance().GetRequiredMemorySize(s_VoiceCount * 2, settings); ChannelManager::GetInstance().Initialize(channelBuffer, channelSize, s_VoiceCount * 2, settings);
    detail::driver::SequenceSoundPlayer::InitializeGlobalVariables();
    if (param.isTaskThreadCreated) { TaskThread::GetInstance().Create(param.taskThreadPriority, s_TaskThreadStack, s_TaskThreadStackSize, param.taskThreadCore, 0, s_TaskThreadPriorityKind); s_IsTaskThreadCreated = true; } else { s_IsTaskThreadCreated = false; }
    DriverCommand::GetInstance().FlushCommand(false);
    if (s_IsSoundThreadCreated) { SoundThread::GetInstance().CreateSoundThread(param.soundThreadPriority, s_SoundThreadStack, s_SoundThreadStackSize, param.soundThreadCore, 0); }
    detail::driver::InitializeDecoder(); s_IsInitialized = true; return true;
}
// 0x10e6ec0 _ZN2nn3atk11SoundSystem20SetupCommandManagersERKNS1_16SoundSystemParamEPv
void SoundSystem::SetupCommandManagers(const SoundSystemParam& param, void* buffer) {
    if (s_IsCommandInitialized) { return; }
    const size_t size = DriverCommand::GetInstance().GetRequiredMemorySize(param.soundThreadCommandBufferSize, param.soundThreadCommandQueueCount); void* taskBuffer = Offset(buffer, size);
    const size_t taskSize = DriverCommand::GetInstanceForTaskThread().GetRequiredMemorySize(param.taskThreadCommandBufferSize, param.taskThreadCommandQueueCount);
    DriverCommand::GetInstance().Initialize(buffer, size, param.soundThreadCommandBufferSize, param.soundThreadCommandQueueCount); DriverCommand::GetInstanceForTaskThread().Initialize(taskBuffer, taskSize, param.taskThreadCommandBufferSize, param.taskThreadCommandQueueCount);
    s_CommandBufferSize = param.soundThreadCommandBufferSize; s_CommandQueueCount = param.soundThreadCommandQueueCount; s_TaskCommandBufferSize = param.taskThreadCommandBufferSize; s_TaskCommandQueueCount = param.taskThreadCommandQueueCount; s_IsCommandInitialized = true;
}
// 0x10e6fb0 _ZN2nn3atk11SoundSystem10InitializeERKNS1_16SoundSystemParamEPvm
bool SoundSystem::Initialize(const SoundSystemParam& param, void* buffer, size_t size) {
    Buffers in = {buffer, size, nullptr, 0, nullptr, 0}; Buffers buffers; SplitBuffers(&buffers, param, in);
    const bool isInitialized = InitializeImpl(nullptr, param, buffers);
    if (isInitialized) { HardwareManager::GetInstance().AttachMemoryPool(reinterpret_cast<audio::MemoryPoolType*>(&s_MemoryPool), buffers.voiceBuffer, buffers.voiceBufferSize, true); }
    return isInitialized;
}
// 0x10e7030 _ZN2nn3atk11SoundSystem12SplitBuffersEPNS1_7BuffersERKNS1_16SoundSystemParamERKS2_
void SoundSystem::SplitBuffers(Buffers* out, const SoundSystemParam& param, const Buffers& in) {
    s_IsVoiceMemoryInWorkBuffer = param.isVoiceMemoryInWorkBuffer;
    if (s_IsVoiceMemoryInWorkBuffer) {
        void* end = Offset(in.workBuffer, in.workBufferSize); const size_t size = GetVoiceMemSize(param); void* voiceBuffer = AlignPointer(in.workBuffer, 0x1000); void* rest = Offset(voiceBuffer, size);
        out->workBuffer = rest; out->workBufferSize = static_cast<char*>(end) - static_cast<char*>(rest); out->voiceBuffer = voiceBuffer; out->voiceBufferSize = size;
    }
    else { out->workBuffer = in.workBuffer; out->workBufferSize = in.workBufferSize; out->voiceBuffer = in.voiceBuffer; out->voiceBufferSize = in.voiceBufferSize; }
    if (param.isBufferSinkInWorkBuffer) {
        if (param.isBufferSinkEnabled) {
            const size_t size = GetBufferSinkMemSize(param); void* sinkBuffer = out->workBuffer;
            out->workBuffer = static_cast<char*>(sinkBuffer) + size; out->workBufferSize -= size; out->sinkBuffer = sinkBuffer; out->sinkBufferSize = size;
        }
        else { out->sinkBuffer = nullptr; out->sinkBufferSize = 0; }
    }
    else { out->sinkBuffer = in.sinkBuffer; out->sinkBufferSize = in.sinkBufferSize; }
}
// 0x10e71c0 _ZN2nn3atk11SoundSystem8FinalizeEv
void SoundSystem::Finalize() {
    if (!s_IsInitialized) { return; }
    if (s_IsSubMixUsed) { const u32 tag = DriverCommand::GetInstance().FlushCommand(true); if (s_IsManualExecution) { SoundThread::GetInstance().FrameProcess(SoundThread::UpdateType_AudioFrame); } DriverCommand::GetInstance().WaitCommandReply(tag); }
    if (s_IsTaskThreadCreated) { TaskManager::GetInstance().CancelAllTask(); TaskThread::GetInstance().Destroy(); TaskManager::GetInstance().Finalize(); } else { s_IsTaskThreadCreated = true; }
    if (s_IsSoundThreadCreated) { SoundThread::GetInstance().Destroy(); } else { s_IsSoundThreadCreated = true; }
    ChannelManager::GetInstance().Finalize();
    if (s_IsVoiceMemoryInWorkBuffer) { HardwareManager::GetInstance().DetachMemoryPool(reinterpret_cast<audio::MemoryPoolType*>(&s_MemoryPool), false); } else { s_IsVoiceMemoryInWorkBuffer = true; }
    MultiVoiceTable::GetInstance().Finalize(); HardwareManager::GetInstance().Finalize(); SoundThread::GetInstance().Finalize();
    if (s_IsCommandInitialized) { DriverCommand::GetInstance().Finalize(); DriverCommand::GetInstanceForTaskThread().Finalize(); s_CommandBufferSize = 0; s_TaskCommandBufferSize = 0; s_IsCommandInitialized = false; }
    s_IsBufferSinkEnabled = false; s_IsSuspended = false; s_IsInitialized = false;
}
// 0x10e7340 _ZN2nn3atk11SoundSystem13IsInitializedEv
bool SoundSystem::IsInitialized() { return s_IsInitialized; }
// 0x10e7350 _ZN2nn3atk11SoundSystem16AttachMemoryPoolEPNS0_6detail10MemoryPoolEPvm
void SoundSystem::AttachMemoryPool(detail::MemoryPool* pool, void* buffer, size_t size) { HardwareManager::GetInstance().AttachMemoryPool(reinterpret_cast<audio::MemoryPoolType*>(pool), buffer, size, true); }
// 0x10e7390 _ZN2nn3atk11SoundSystem16DetachMemoryPoolEPNS0_6detail10MemoryPoolE
void SoundSystem::DetachMemoryPool(detail::MemoryPool* pool) { HardwareManager::GetInstance().DetachMemoryPool(reinterpret_cast<audio::MemoryPoolType*>(pool), true); }
namespace detail {
// 0x10e73c0 _ZN2nn3atk6detail23GetOutputBusMixSettingsEv
OutputBusMixSettings GetOutputBusMixSettings() { OutputBusMixSettings settings; settings.isMixUsed = SoundSystem::s_IsBusMixUsed; settings.isVolumeUsed = SoundSystem::s_IsBusVolumeUsed; settings.busCount = SoundSystem::s_BusCount; return settings; }
}
} }
