// nn::atk::detail::driver::HardwareManager: opens the audio renderer, with its mixers, sinks and memory pools. The class name follows the public library, most others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Command.h"
#include "sdk/atk_SoundThread.h"
#include "sdk/atk_BiquadFilter.h"
namespace nn { namespace atk { namespace detail { namespace driver {
namespace {
struct UpdateLock { UpdateLock() { HardwareManager::GetInstance().Lock(); } ~UpdateLock() { HardwareManager::GetInstance().Unlock(); } };
struct SubMixListLock { SubMixListLock() { HardwareManager::GetInstance().subMixListMutex.Lock(); } ~SubMixListLock() { HardwareManager::GetInstance().subMixListMutex.Unlock(); } };
inline char* AlignPointer(char* p, size_t alignment) { return reinterpret_cast<char*>(util::AlignUp(reinterpret_cast<size_t>(p), alignment)); }
struct BiquadFilters { BiquadFilterLowPass f0; BiquadFilterHighPass f1; BiquadFilterBandPass512 f2; BiquadFilterBandPass1024 f3; BiquadFilterBandPass2048 f4; BiquadFilterLowPassCompatible f5; BiquadFilterHighPassCompatible f6; BiquadFilterBandPass512Compatible f7; BiquadFilterBandPass1024Compatible f8; BiquadFilterBandPass2048Compatible f9; }; BiquadFilters DefaultFilters;
const s8 ChannelOrder[] = {0, 1, 2, 3, 4, 5}; const s8 SinkOrder[] = {0, 1, 4, 5, 2, 3};
}
// OPEN 0x10f0b90 _ZN2nn3atk6detail6driver15HardwareManager9Parameter12SetMixCountsEbbbbbbii: one register, 2 words
void HardwareManager::Parameter::SetMixCounts(bool isStereo_, bool isEffectUsed, bool isUsed, bool isStereoUsed, bool isAdditionalUsed, bool isUserSubMix, int mixCount, int bufferCount) {
    isAdditionalEffect = isUserSubMix && isUsed && !(isStereoUsed || isAdditionalUsed); isSubMixUsed = isUsed && !isAdditionalEffect; isStereoSubMixUsed = isStereoUsed && !isAdditionalEffect; isAdditionalSubMixUsed = isAdditionalUsed && !isAdditionalEffect;
    const int channelCount = isStereo_ ? 2 : 6; if (isAdditionalEffect) { subMixCount = mixCount; mixBufferCount = bufferCount + channelCount; } else { int count = 1; int buffers = isEffectUsed ? 30 : channelCount * 2; const int stereo = isEffectUsed ? 6 : 2; if (isStereoUsed) { count++; buffers += stereo; } if (isAdditionalUsed) { buffers += isEffectUsed ? channelCount : 0; count++; } mixBufferCount = isUsed ? buffers : channelCount; subMixCount = isUsed ? count : 0; }
}
// 0x10f0c50 _ZN2nn3atk6detail6driver15HardwareManagerC2Ev
HardwareManager::HardwareManager() : isInitialized(false), p910(), isBusUsed(false), extraSubMixes(true), hasExtraSubMix(false), hasAdditionalSubMix(false), isStereo(false), isMemoryPoolAttachChecked(true), isLowPassTableUnused(false), isRendererErrorChecked(false) {
    recordingState = 0; isRecordingPaused = false; recorder = nullptr; bufferSinkState = 0; isManualExecution = false;
    interpolation = 2; masterVolume.InitValue(1.0f); outputVolume.InitValue(1.0f); modes[0] = 4; finalModes[0] = 4;
    SetupRendererParameter(&rendererParameter, Parameter()); if (!audio::IsValidAudioRendererParameter(rendererParameter)) { NN_ABORT(); }
}
inline void HardwareManager::SetupRendererParameter(audio::AudioRendererParameter* p, const Parameter& parameter) {
    audio::InitializeAudioRendererParameter(p);
    p->sampleRate = parameter.sampleRate; p->sampleCount = parameter.sampleRate * 5 / 1000; p->mixBufferCount = parameter.mixBufferCount; p->subMixCount = parameter.subMixCount; p->voiceCount = parameter.voiceCount;
    p->sinkCount = 1; p->effectCount = parameter.effectCount + 4; p->performanceFrameCount = 0; p->isVoiceDropEnabled = parameter.isVoiceDropEnabled;
    if (parameter.isProfilerEnabled) { p->performanceFrameCount = 3; } if (!parameter.isEffectEnabled) { p->effectCount = 0; } if (parameter.isRecordingEnabled) { ++p->sinkCount; } if (parameter.isBufferSinkEnabled) { ++p->sinkCount; }
    if (parameter.isManualExecution) { p->executionMode = 1; p->renderingDevice = 1; }
}
// 0x10f0e00 _ZN2nn3atk6detail6driver15HardwareManager21GetRequiredMemorySizeERKNS3_9ParameterE
size_t HardwareManager::GetRequiredMemorySize(const Parameter& parameter) {
    const bool isEffectEnabled = parameter.isEffectEnabled; audio::AudioRendererParameter p; SetupRendererParameter(&p, parameter);
    size_t size = audio::GetAudioRendererWorkBufferSize(p); size += audio::GetAudioRendererConfigWorkBufferSize(p); size += FinalMix::GetRequiredMemorySize(isEffectEnabled);
    if (parameter.isSubMixUsed) {
        const int busCount = parameter.isEffectEnabled ? 4 : 1; const int channelCount = parameter.isStereo ? 2 : 6; const bool isAdditional = parameter.isAdditionalSubMixUsed;
        size += SubMix::GetRequiredMemorySize(busCount, channelCount, 1, channelCount, isEffectEnabled, true);
        if (isAdditional) { size += SubMix::GetRequiredMemorySize(1, channelCount, 1, channelCount, isEffectEnabled, true) + 8; }
        if (parameter.isStereoSubMixUsed) { size += SubMix::GetRequiredMemorySize(3, 2, 1, channelCount, isEffectEnabled, true) + 8; }
    }
    return size;
}
// 0x10f0fd0 _ZN2nn3atk6detail6driver15HardwareManager26GetRequiredVoiceMemorySizeEi
size_t HardwareManager::GetRequiredVoiceMemorySize(int voiceCount) { return LowLevelVoices::GetRequiredMemorySize(voiceCount); }
// 0x10f0fe0 _ZN2nn3atk6detail6driver15HardwareManager30GetRequiredRecordingMemorySizeERKNS3_9ParameterE
size_t HardwareManager::GetRequiredRecordingMemorySize(const Parameter& parameter) { const size_t size = util::AlignUp(GetCircularBufferSize(parameter) + 0x1000, 0x1000); return size + GetCircularBufferSize(parameter); }
// 0x10f1030 _ZN2nn3atk6detail6driver15HardwareManager31GetRequiredBufferSinkMemorySizeERKNS3_9ParameterE
size_t HardwareManager::GetRequiredBufferSinkMemorySize(const Parameter& parameter) { return util::AlignUp(GetCircularBufferSize(parameter) + 0x1000, 0x1000); }
// 0x10f1050 _ZN2nn3atk6detail6driver15HardwareManager21GetCircularBufferSizeERKNS3_9ParameterE
size_t HardwareManager::GetCircularBufferSize(const Parameter& parameter) { audio::AudioRendererParameter p; SetupRendererParameter(&p, parameter); return audio::GetRequiredBufferSizeForCircularBufferSink(&p, GetChannelCount(), parameter.recordingSampleCount, audio::SampleFormat_PcmInt16); }
// 0x10f1160 _ZNK2nn3atk6detail6driver15HardwareManager21GetOutputChannelCountEv
int HardwareManager::GetOutputChannelCount() const { return GetChannelCount(); }
// 0x10f1220 _ZN2nn3atk6detail6driver15HardwareManager14StartRecordingEv
void HardwareManager::StartRecording() {
    GetInstance().Lock(); NN_ABORT_UNLESS_RESULT_SUCCESS(audio::AddCircularBufferSink(GetConfig(), &recordingSink, finalMix.GetAudioFinalMix(), ChannelOrder, GetChannelCount(), recordingBuffer, recordingBufferSize, audio::SampleFormat_PcmInt16)); GetInstance().Unlock(); recordingState = 1;
}
// 0x10f12c0 _ZN2nn3atk6detail6driver15HardwareManager15StartBufferSinkEb
void HardwareManager::StartBufferSink(bool isForced) {
    if (!isForced && bufferSinkState != 2) { return; }
    GetInstance().Lock(); NN_ABORT_UNLESS_RESULT_SUCCESS(audio::AddCircularBufferSink(GetConfig(), &bufferSink, finalMix.GetAudioFinalMix(), ChannelOrder, GetChannelCount(), bufferSinkBuffer, bufferSinkSize, audio::SampleFormat_PcmInt16)); GetInstance().Unlock(); bufferSinkState = 1;
}
// 0x10f1370 _ZN2nn3atk6detail6driver15HardwareManager16AttachMemoryPoolEPNS_5audio14MemoryPoolTypeEPvmb
void HardwareManager::AttachMemoryPool(audio::MemoryPoolType* pool, void* p, size_t size, bool isWait) {
    GetInstance().Lock(); audio::AcquireMemoryPool(GetConfig(), pool, p, size); audio::RequestAttachMemoryPool(pool); GetInstance().Unlock();
    if (isWait && isMemoryPoolAttachChecked && !isManualExecution) { while (GetMemoryPoolState(pool) != audio::MemoryPoolState_Attached) { os::SleepThread(TimeSpan::FromMilliSeconds(5)); } }
    else { NN_ABORT_UNLESS_RESULT_SUCCESS(RequestUpdate()); }
}
// 0x10f1490 _ZN2nn3atk6detail6driver15HardwareManager13RequestUpdateEv
Result HardwareManager::RequestUpdate() {
    UpdateLock lock; const Result result = audio::RequestUpdateAudioRenderer(handle, GetConfig()); ++updateCount;
    if (result.IsFailure()) {
        switch (result.value & 0x1ff) { case 0x99: switch (result.value & 0x3ffe00) { case 0x5400: if (isRendererErrorChecked) { NN_ABORT(); } break; case 0x5200: NN_ABORT(); break; default: return result; } break; default: return result; }
    }
    return Result{0};
}
// 0x10f1540 _ZN2nn3atk6detail6driver15HardwareManager16DetachMemoryPoolEPNS_5audio14MemoryPoolTypeEb
void HardwareManager::DetachMemoryPool(audio::MemoryPoolType* pool, bool isWait) {
    GetInstance().Lock(); audio::RequestDetachMemoryPool(pool); GetInstance().Unlock();
    if (isWait && isMemoryPoolAttachChecked && !isManualExecution) { while (GetMemoryPoolState(pool) != audio::MemoryPoolState_Detached) { os::SleepThread(TimeSpan::FromMilliSeconds(5)); } }
    else if (isManualExecution) {
        SoundThread::GetInstance().frameLock.Lock(); GetInstance().Lock();
        while (GetMemoryPoolState(pool) != audio::MemoryPoolState_Detached) { NN_ABORT_UNLESS_RESULT_SUCCESS(RequestUpdate()); ExecuteRendering(); os::WaitSystemEvent(&updateEvent.event); }
        GetInstance().Unlock(); SoundThread::GetInstance().frameLock.Unlock();
    }
    else { while (GetMemoryPoolState(pool) != audio::MemoryPoolState_Detached) { NN_ABORT_UNLESS_RESULT_SUCCESS(RequestUpdate()); os::WaitSystemEvent(&updateEvent.event); } }
    GetInstance().Lock(); audio::ReleaseMemoryPool(GetConfig(), pool);
    if (isManualExecution) { SoundThread::GetInstance().frameLock.Lock(); ExecuteRendering(); SoundThread::GetInstance().frameLock.Unlock(); }
    GetInstance().Unlock();
}
// 0x10f17c0 _ZN2nn3atk6detail6driver15HardwareManager13StopRecordingEv
void HardwareManager::StopRecording() { ExecuteRendering(); }
// 0x10f1810 _ZN2nn3atk6detail6driver15HardwareManager20GetElapsedFrameCountEv
u64 HardwareManager::GetElapsedFrameCount() { return audio::GetAudioRendererElapsedFrameCount(GetConfig()); }
// 0x10f1820 _ZN2nn3atk6detail6driver15HardwareManager32GetRequiredPerformanceMemorySizeERKNS3_9ParameterE
size_t HardwareManager::GetRequiredPerformanceMemorySize(const Parameter& parameter) { audio::AudioRendererParameter p; SetupRendererParameter(&p, parameter); return util::AlignUp(audio::GetRequiredBufferSizeForPerformanceFrames(p), 0x40); }
// OPEN 0x10f1910 _ZN2nn3atk6detail6driver15HardwareManager10InitializeEPvmS4_mS4_mRKNS3_9ParameterE: registers of the buffer pointers, size 1,824 against 1,836
Result HardwareManager::Initialize(void* buffer, size_t, void* voiceBuffer, size_t, void* sinkBuffer, size_t, const Parameter& parameter) {
    if (isInitialized) { return Result{0x2d1}; }
    isBusUsed = parameter.isEffectEnabled; extraSubMixes = parameter.isSubMixUsed; hasExtraSubMix = parameter.isStereoSubMixUsed; hasAdditionalSubMix = parameter.isAdditionalSubMixUsed; isStereo = parameter.isStereo; isRendererErrorChecked = parameter.isRendererErrorChecked;
    SetupRendererParameter(&rendererParameter, parameter); if (!audio::IsValidAudioRendererParameter(rendererParameter)) { NN_ABORT(); }
    const size_t rendererSize = audio::GetAudioRendererWorkBufferSize(rendererParameter); rendererBuffer = buffer;
    const Result result = audio::OpenAudioRenderer(&handle, &updateEvent, rendererParameter, rendererBuffer, rendererSize); if (result.value != 0) { rendererBuffer = nullptr; return result; }
    updateCount = 0; char* const config_ = static_cast<char*>(buffer) + rendererSize;
    const size_t configSize = audio::GetAudioRendererConfigWorkBufferSize(rendererParameter); configBuffer = config_; audio::InitializeAudioRendererConfig(GetConfig(), rendererParameter, configBuffer, configSize); char* const mix = config_ + configSize;
    const bool isEffectUsed = isBusUsed; const size_t finalMixSize = FinalMix::GetRequiredMemorySize(isEffectUsed); finalMix.Initialize(GetConfig(), GetChannelCount(), isEffectUsed, mix, finalMixSize);
    if (!parameter.isManualExecution) {
        audio::AddDeviceSink(GetConfig(), &deviceSink, finalMix.GetAudioFinalMix(), SinkOrder, GetChannelCount(), "MainAudioOut");
        if (parameter.isDownMixEnabled) { audio::DeviceSinkType::DownMixParameter downMix = {}; downMix.coefficient[0] = 1.0f; downMix.coefficient[1] = 0.0f; downMix.coefficient[2] = 0.0f; downMix.coefficient[3] = 1.0f; audio::SetDownMixParameter(&deviceSink, &downMix); audio::SetDownMixParameterEnabled(&deviceSink, true); }
        else { audio::SetDownMixParameterEnabled(&deviceSink, false); }
    }
    char* p = mix + finalMixSize;
    if (parameter.isRecordingEnabled) {
        char* const sink = AlignPointer(p, 0x1000); recordingBufferSize = audio::GetRequiredBufferSizeForCircularBufferSink(&rendererParameter, GetChannelCount(), parameter.recordingSampleCount, audio::SampleFormat_PcmInt16); const size_t size = util::AlignUp(recordingBufferSize, 0x1000);
        recordingBuffer = sink; AttachMemoryPool(&recordingPool, recordingBuffer, size, false); StartRecording(); recordingReadBuffer = sink + size; p = static_cast<char*>(recordingReadBuffer) + recordingBufferSize;
    }
    if (parameter.isBufferSinkEnabled) {
        char* sink = AlignPointer(static_cast<char*>(sinkBuffer), 0x1000); bufferSinkSize = audio::GetRequiredBufferSizeForCircularBufferSink(&rendererParameter, GetChannelCount(), parameter.recordingSampleCount, audio::SampleFormat_PcmInt16);
        bufferSinkBuffer = sink; AttachMemoryPool(&bufferSinkPool, bufferSinkBuffer, util::AlignUp(bufferSinkSize, 0x1000), false); StartBufferSink(true);
    }
    isLowPassTableUnused = parameter.isLowPassTableUnused; isMemoryPoolAttachChecked = parameter.isMemoryPoolAttachChecked; isEffectMuteUpdated = parameter.isEffectMuteUpdated; isFrontBypass = parameter.isFrontBypass; isManualExecution = parameter.isManualExecution;
    NN_ABORT_UNLESS_RESULT_SUCCESS(RequestUpdate());
    const size_t voiceSize = LowLevelVoices::GetRequiredMemorySize(parameter.voiceCount); voices.Initialize(parameter.voiceCount, voiceBuffer, voiceSize); audio::StartAudioRenderer(handle); p_c8 = 0;
    for (int i = 0; i < BiquadFilterCount; i++) { biquadFilters[i] = nullptr; }
    biquadFilters[1] = &DefaultFilters.f0; biquadFilters[2] = &DefaultFilters.f1; biquadFilters[3] = &DefaultFilters.f2; biquadFilters[4] = &DefaultFilters.f3; biquadFilters[5] = &DefaultFilters.f4; biquadFilters[6] = &DefaultFilters.f5; biquadFilters[7] = &DefaultFilters.f6; biquadFilters[8] = &DefaultFilters.f7; biquadFilters[9] = &DefaultFilters.f8; biquadFilters[10] = &DefaultFilters.f9;
    finalModes[0] = 2; SetOutputMode(2, OutputDevice_Main); for (int i = 0; i < 32; i++) { lineDevices[i] = i == 0; }
    isInitialized = true;
    if (extraSubMixes) {
        const bool isMuteEnabled = parameter.isUserMuteEnabled; const int busCount = parameter.isEffectEnabled ? 4 : 1; const int channelCount = GetChannelCount(); const bool isAdditional = parameter.isAdditionalSubMixUsed;
        const size_t size = SubMix::GetRequiredMemorySize(busCount, channelCount, 1, channelCount, isEffectUsed, true); subMixes[0].Initialize(busCount, channelCount, 1, channelCount, isEffectUsed, true, p, size); subMixes[0].SetUserMuteEnabled(isMuteEnabled); p += size;
        if (isAdditional) {
            p = AlignPointer(p, 8); const size_t additionalSize = SubMix::GetRequiredMemorySize(1, channelCount, 1, channelCount, isEffectUsed, true); subMixes[2].Initialize(1, channelCount, 1, channelCount, isEffectUsed, true, p, additionalSize); subMixes[2].SetUserMuteEnabled(isMuteEnabled); p += additionalSize;
            subMixes[0].SetDestination(&subMixes[2]); subMixes[2].SetDestination(&finalMix); for (int i = 0; i < busCount; i++) { subMixes[0].SetSend(i, 0, 1.0f); } subMixes[2].SetSend(0, 0, 1.0f);
        }
        else { subMixes[0].SetDestination(&finalMix); for (int i = 0; i < busCount; i++) { subMixes[0].SetSend(i, 0, 1.0f); } }
        if (parameter.isStereoSubMixUsed) {
            p = AlignPointer(p, 8); const size_t stereoSize = SubMix::GetRequiredMemorySize(3, 2, 1, channelCount, isEffectUsed, true); subMixes[1].Initialize(3, 2, 1, channelCount, isEffectUsed, true, p, stereoSize); subMixes[1].SetUserMuteEnabled(isMuteEnabled);
            subMixes[1].SetDestination(&finalMix); for (int i = 0; i < 3; i++) { subMixes[1].SetSend(i, 0, 1.0f); }
        }
    }
    return Result{0};
}
// 0x10f2040 _ZN2nn3atk6detail6driver15HardwareManager13SetOutputModeEiNS3_12OutputDeviceE
void HardwareManager::SetOutputMode(int mode, OutputDevice device) {
    if (modes[device] == static_cast<u32>(mode)) { return; } modes[device] = mode;
    DriverCommand& commands = DriverCommand::GetInstance(); DriverCommandVoiceFlag* command = commands.AllocateCommand<DriverCommandVoiceFlag>(); command->id = DriverCommandId_AllVoicesUpdate; command->flags = 8; commands.PushCommand(command);
    if (isBusUsed) { GetInstance().subMixListMutex.Lock(); for (SubMix& mix : subMixList) { mix.OnChangeOutputMode(); } GetInstance().subMixListMutex.Unlock(); finalMix.OnChangeOutputMode(); }
}
// 0x10f2100 _ZN2nn3atk6detail6driver15HardwareManager8FinalizeEv
void HardwareManager::Finalize() {
    if (!isInitialized) { return; }
    voices.Finalize(); audio::StopAudioRenderer(handle);
    if (isBusUsed) {
        if (extraSubMixes) {
            for (int i = 0; i < subMixes[0].GetBusCount(); i++) { subMixes[0].ClearEffectImpl(i); }
            if (hasExtraSubMix) { for (int i = 0; i < subMixes[1].GetBusCount(); i++) { subMixes[1].ClearEffectImpl(i); } }
            if (hasAdditionalSubMix) { subMixes[2].ClearEffectImpl(0); }
            isBusUsed = false;
        }
        finalMix.ClearEffectImpl(0);
    }
    for (int i = 0; i < SubMixCount; i++) { subMixes[i].Finalize(); } subMixList.clear();
    NN_ABORT_UNLESS_RESULT_SUCCESS(RequestUpdate()); finalMix.Finalize(GetConfig()); audio::CloseAudioRenderer(handle); os::DestroySystemEvent(&updateEvent.event);
    if (recordingState != 0) { recordingState = 0; }
    interpolation = 2; masterVolume.InitValue(1.0f); outputVolume.InitValue(1.0f); modes[0] = 4; finalModes[0] = 4; SetupRendererParameter(&rendererParameter, Parameter()); if (!audio::IsValidAudioRendererParameter(rendererParameter)) { NN_ABORT(); }
    bufferSinkState = 0; isMemoryPoolAttachChecked = true; isLowPassTableUnused = false; isInitialized = false; extraSubMixes = true; hasExtraSubMix = false; hasAdditionalSubMix = false; isStereo = false; isEffectMuteUpdated = false; isFrontBypass = false; isManualExecution = false; isRendererErrorChecked = false;
}
// 0x10f2560 _ZN2nn3atk6detail6driver15HardwareManager12WaitForEventENS_8TimeSpanE
bool HardwareManager::WaitForEvent(TimeSpan time) { return os::TimedWaitSystemEvent(&updateEvent.event, time); }
// 0x10f2570 _ZN2nn3atk6detail6driver15HardwareManager9AddSubMixEPNS0_6SubMixE
void HardwareManager::AddSubMix(SubMix* mix) { GetInstance().subMixListMutex.Lock(); subMixList.push_back(*mix); GetInstance().subMixListMutex.Unlock(); }
// 0x10f25d0 _ZN2nn3atk6detail6driver15HardwareManager12RemoveSubMixEPNS0_6SubMixE
void HardwareManager::RemoveSubMix(SubMix* mix) { GetInstance().subMixListMutex.Lock(); for (auto it = subMixList.begin(); it != subMixList.end(); ++it) { if (&*it == mix) { subMixList.erase(it); break; } } GetInstance().subMixListMutex.Unlock(); }
inline SubMix* HardwareManager::FindSubMix(int index) {
    if (!extraSubMixes) { SubMixListLock lock; int i = 0; for (SubMix& mix : subMixList) { if (i == index) { return &mix; } i++; } }
    return &subMixes[index];
}
// 0x10f2660 _ZN2nn3atk6detail6driver15HardwareManager17GetSubMixReceiverEi
OutputReceiver* HardwareManager::GetSubMixReceiver(int index) { return reinterpret_cast<OutputReceiver*>(FindSubMix(index)); }
// 0x10f2710 _ZN2nn3atk6detail6driver15HardwareManager9GetSubMixEi
SubMix* HardwareManager::GetSubMix(int index) { return FindSubMix(index); }
// 0x10f27c0 _ZN2nn3atk6detail6driver15HardwareManager14GetSubMixCountEv
int HardwareManager::GetSubMixCount() { return static_cast<int>(subMixList.size()); }
// 0x10f27f0 _ZNK2nn3atk6detail6driver15HardwareManager15GetOutputVolumeEv
float HardwareManager::GetOutputVolume() const { return masterVolume.GetValue() * outputVolume.GetValue(); }
// OPEN 0x10f2870 _ZN2nn3atk6detail6driver15HardwareManager12SetBusVolumeEfiii: two registers exchanged
void HardwareManager::SetBusVolume(float volume, int bus, int time, int subMix) {
    volume = volume > 128.0f ? 128.0f : volume < -128.0f ? -128.0f : volume;
    if (subMix == 0) { subMixes[0].SetBusVolume(bus + 1, volume, time); } else { subMixes[1].SetBusVolume(bus + 1, volume, time); }
    if (time == 0) { subMixes[subMix].UpdateMixVolume(bus + 1); }
}
} } } }
