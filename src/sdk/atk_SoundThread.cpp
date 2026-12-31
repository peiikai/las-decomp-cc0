// nn::atk::detail::driver::SoundThread: starting and stopping the sound thread, and the work of one sound frame.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Command.h"
namespace nn { namespace atk { namespace detail { namespace driver {
// The parts of the driver this calls; the names are guesses.
class MultiVoiceManager { public: static MultiVoiceManager& GetInstance(); void UpdateAll(); void UpdateSome(); void FinishAll(); void FinishSome(); };   // 0x110ea40, 0x110efa0, 0x110efe0, 0x110f040, 0x110f0b0
class ChannelManager { public: static ChannelManager& GetInstance(); void UpdateAll(); void UpdateAudioFrame(); };   // 0x110c340, 0x110c780, 0x110c810
u16 GetRandom();       // 0x110af60
namespace {
// 0x11081b0 _ZN2nn3atk6detail6driver12_GLOBAL__N_17GetTickEPNS_2os4TickE
void GetTick(os::Tick* tick) { *tick = os::GetSystemTick(); }
void IgnoreTick(os::Tick*) {}
}

// 0x1107ed0 _ZN2nn3atk6detail6driver11SoundThread11GetInstanceEv
SoundThread& SoundThread::GetInstance() { static SoundThread instance; return instance; }
// 0x1108050 _ZN2nn3atk6detail6driver11SoundThreadD2Ev
SoundThread::~SoundThread() {}

// 0x11080b0 _ZN2nn3atk6detail6driver11SoundThread17CreateSoundThreadEiPvmij
bool SoundThread::CreateSoundThread(int priority, void* stack, size_t stackSize, int idealCore, u32 mask) {
    coreMask = mask;
    fnd::Thread::RunArgsBase args;
    args.name = "nn::atk::detail::driver::SoundThread";
    args.stack = stack; args.stackSize = stackSize; args.idealCore = idealCore; args.coreMask = mask; args.priority = priority; args.param = nullptr; args.handler = this;
    created = thread.Run(args);
    return created;
}

// OPEN 0x1108140 _ZN2nn3atk6detail6driver11SoundThread10InitializeEPvmbbb: register of one flag and where it is stored, 8 words
void SoundThread::Initialize(void* buffer, size_t size, bool usePerformance, bool ticks, bool user) {
    performance = usePerformance;
    getTick = ticks ? GetTick : IgnoreTick;
    writer = nullptr;
    performanceIndex = 0;
    recording = user;
    state = 0;
    performanceBufferSize = size / 3;
    count = 0; previousCount = 0;
    performanceBuffer[0] = buffer;
    performanceBuffer[1] = reinterpret_cast<void*>(performanceBufferSize + reinterpret_cast<size_t>(performanceBuffer[0]));
    performanceBuffer[2] = reinterpret_cast<void*>(performanceBufferSize + reinterpret_cast<size_t>(performanceBuffer[1]));
}

// 0x11081f0 _ZN2nn3atk6detail6driver11SoundThread7DestroyEv
void SoundThread::Destroy() {
    if (!created) return;
    os::JamMessageQueue(&queue.queue, 0x20000000);
    if (recording) HardwareManager::GetInstance().StopRecording();
    thread.WaitForExit();
    thread.Release();
    coreMask = 0; created = false;
}

// 0x1108250 _ZN2nn3atk6detail6driver11SoundThread8FinalizeEv
void SoundThread::Finalize() {
    for (auto it = playerCallbacks.begin(); it != playerCallbacks.end();) { auto current = it++; current->OnShutdownSoundThread(); }
    writer = nullptr; performanceIndex = 0; performanceBufferSize = 0; performanceBuffer[2] = nullptr; performanceBuffer[1] = nullptr; performanceBuffer[0] = nullptr;
}

// 0x11082c0 _ZN2nn3atk6detail6driver11SoundThread11ForceWakeupEv
void SoundThread::ForceWakeup() { os::TrySendMessageQueue(&queue.queue, 0x30000000); }

// 0x11082d0 _ZN2nn3atk6detail6driver11SoundThread26RegisterSoundFrameCallbackEPNS3_18SoundFrameCallbackE
void SoundThread::RegisterSoundFrameCallback(SoundFrameCallback* callback) { frameLock.Lock(); frameCallbacks.push_back(*callback); frameLock.Unlock(); }

// 0x1108330 _ZN2nn3atk6detail6driver11SoundThread28UnregisterSoundFrameCallbackEPNS3_18SoundFrameCallbackE
void SoundThread::UnregisterSoundFrameCallback(SoundFrameCallback* callback) { frameLock.Lock(); frameCallbacks.erase(frameCallbacks.at(frameCallbacks.ToNode(*callback))); frameLock.Unlock(); }

// 0x11083a0 _ZN2nn3atk6detail6driver11SoundThread22RegisterPlayerCallbackEPNS3_14PlayerCallbackE
void SoundThread::RegisterPlayerCallback(PlayerCallback* callback) { playerCallbacks.push_back(*callback); }

// 0x1108400 _ZN2nn3atk6detail6driver11SoundThread12FrameProcessENS3_10UpdateTypeE
void SoundThread::FrameProcess(UpdateType type) {
    frameLock.Lock();
    void* frameBuffer = nullptr;
    audio::AudioRendererConfig* config = HardwareManager::GetInstance().GetConfig();
    if (performance) {
        HardwareManager::GetInstance().Lock();
        frameBuffer = audio::SetPerformanceFrameBuffer(config, performanceBuffer[performanceIndex], performanceBufferSize);
        HardwareManager::GetInstance().Unlock();
        ++performanceIndex; if (performanceIndex > 2) performanceIndex = 0;
    }
    const os::Tick start = os::GetSystemTick();
    callbackLock.Lock();
    for (auto it = frameCallbacks.begin(); it != frameCallbacks.end();) { auto current = it++; current->OnBeginSoundFrame(); }
    if (type != UpdateType_AudioFrame) MultiVoiceManager::GetInstance().UpdateAll(); else MultiVoiceManager::GetInstance().UpdateSome();
    while (DriverCommand::GetInstanceForTaskThread().ProcessCommand()) {}
    while (DriverCommand::GetInstance().ProcessCommand()) {}
    const int frames = GetElapsedFrames();
    for (auto it = playerCallbacks.begin(); it != playerCallbacks.end();) {
        auto current = it++;
        if (type != UpdateType_AudioFrame) current->OnUpdateFrameSoundThread(frames); else current->OnUpdateFrameSoundThreadWithAudioFrequency(frames);
    }
    if (type != UpdateType_AudioFrame) { ChannelManager::GetInstance().UpdateAll(); MultiVoiceManager::GetInstance().FinishAll(); }
    else { ChannelManager::GetInstance().UpdateAudioFrame(); MultiVoiceManager::GetInstance().FinishSome(); }
    callbackLock.Unlock();
    HardwareManager::GetInstance().UpdateEffects();
    GetRandom();
    callbackLock.Lock();
    for (auto it = frameCallbacks.begin(); it != frameCallbacks.end();) { auto current = it++; current->OnEndSoundFrame(); }
    callbackLock.Unlock();
    if (userCallback) userCallback(userArgument);
    HardwareManager::GetInstance().UpdateRecorder();
    frameLock.Unlock();
    const os::Tick finish = os::GetSystemTick();
    if (frameBuffer && performance) {
        audio::PerformanceInfo info;
        if (info.SetBuffer(frameBuffer, performanceBufferSize)) do RecordProfile(info, begin, end, 0); while (info.MoveToNextFrame());
        if (writer) writer->Record(frameBuffer, performanceBufferSize, start);
    }
    begin = start; end = finish;
}

// 0x11086a0 _ZN2nn3atk6detail6driver11SoundThread13RecordProfileERNS_5audio15PerformanceInfoENS_2os4TickES8_i
void SoundThread::RecordProfile(audio::PerformanceInfo& info, os::Tick begin, os::Tick end, int extra) {
    if (readers.empty()) return;
    SoundThreadProfile profile;
    profile.frame = info.GetFrameIndex();
    profile.limitExceeded = info.IsRenderingTimeLimitExceeded();
    int count = 0, voices = 0, time = 0;
    const audio::PerformanceEntry* entries = info.GetEntries(&count);
    profile.total.begin.value = 0;
    profile.total.end = os::ConvertToTick(TimeSpan::FromMicroSeconds(info.GetTotalProcessingTime()));
    profile.voices.begin.value = 0;
    for (int i = 0; i < count; ++i) {
        const audio::PerformanceEntry& entry = entries[i];
        const os::Tick from = os::ConvertToTick(TimeSpan::FromMicroSeconds(entry.start));
        const os::Tick to = os::ConvertToTick(TimeSpan::FromMicroSeconds(static_cast<s64>(entry.start) + entry.time));
        switch (entry.type) {
        case 1:
            time += entry.time; profile.voiceNodeId[voices] = entry.nodeId; profile.voice[voices].begin = from; profile.voice[voices].end = to;
            ++voices;
            break;
        case 2: {
            HardwareManager& hardware = HardwareManager::GetInstance();
            if (hardware.extraSubMixes) {
                if (audio::GetSubMixNodeId(hardware.GetSubMix(0)->GetAudioSubMix()) == entry.nodeId) { profile.subMix.begin = from; profile.subMix.end = to; }
                else if (hardware.hasExtraSubMix && audio::GetSubMixNodeId(hardware.GetSubMix(1)->GetAudioSubMix()) == entry.nodeId) { profile.extraSubMix.begin = from; profile.extraSubMix.end = to; }
            } else {
                if (audio::GetSubMixNodeId(hardware.GetSubMix(0)->GetAudioSubMix()) == entry.nodeId) { profile.subMix.begin = from; profile.subMix.end = to; }
                else if (hardware.GetSubMixCount() > 1 && audio::GetSubMixNodeId(hardware.GetSubMix(1)->GetAudioSubMix()) == entry.nodeId) { profile.extraSubMix.begin = from; profile.extraSubMix.end = to; }
            }
            break;
        }
        case 3: profile.finalMix.begin = from; profile.finalMix.end = to; break;
        case 4: {
            HardwareManager& hardware = HardwareManager::GetInstance();
            if (!recording && audio::GetSinkNodeId(&hardware.deviceSink) == entry.nodeId) { profile.deviceSink.begin = from; profile.deviceSink.end = to; }
            else if (hardware.bufferSinkState != 0 && audio::GetSinkNodeId(&hardware.bufferSink) == entry.nodeId) { profile.bufferSink.begin = from; profile.bufferSink.end = to; }
            break;
        }
        }
    }
    profile.thread.begin = begin; profile.thread.end = end;
    profile.voices.end = os::ConvertToTick(TimeSpan::FromMicroSeconds(time));
    profile.rendererVoiceCount = voices; profile.extraVoiceCount = extra; profile.voiceCount = voices + extra;
    profile.dropCount = info.GetVoiceDropCount();
    { const os::Tick b = profile.thread.begin, e = profile.thread.end; profile.threadTime = e - b; }
    for (auto it = readers.begin(); it != readers.end(); ++it) it->Record(profile);
}

// 0x1108990 _ZN2nn3atk6detail6driver11SoundThread3RunEPv
u32 SoundThread::Run(void*) {
    for (;;) {
        if (paused) { os::SleepThread(TimeSpan::FromMilliSeconds(5)); continue; }
        if (wakeCallback) wakeCallback(wakeArgument);
        ticks.frame = os::GetSystemTick();
        u64 message;
        const u32 kind = os::TryReceiveMessageQueue(&message, &queue.queue) ? static_cast<u32>(message) & 0xf0000000 : 0;
        if (kind == 0x30000000) {
            while (DriverCommand::GetInstance().ProcessCommand()) {}
            while (DriverCommand::GetInstanceForTaskThread().ProcessCommand()) {}
        } else if (kind == 0x20000000) {
            break;
        } else {
            getTick(&ticks.ticks[0]);
            previousCount = count; count = HardwareManager::GetInstance().GetElapsedFrameCount();
            getTick(&ticks.ticks[1]);
            getTick(&ticks.ticks[2]);
            { const u32 value = HardwareManager::GetInstance().modes[0]; HardwareManager::GetInstance().voices.Prepare(value); }
            getTick(&ticks.ticks[3]);
            getTick(&ticks.ticks[12]);
            FrameProcess(UpdateType_AudioFrame);
            getTick(&ticks.ticks[13]);
            getTick(&ticks.ticks[4]);
            { const u32 value = HardwareManager::GetInstance().modes[0]; HardwareManager::GetInstance().voices.Update(value); }
            getTick(&ticks.ticks[5]);
            getTick(&ticks.ticks[10]);
            HardwareManager::GetInstance().FinishSubMixes();
            getTick(&ticks.ticks[11]);
        }
        getTick(&ticks.ticks[6]);
        NN_ABORT_UNLESS_RESULT_SUCCESS(HardwareManager::GetInstance().RequestUpdate());
        getTick(&ticks.ticks[7]);
        ticks.request = os::GetSystemTick();
        if (requestCallback) requestCallback(requestArgument);
        getTick(&ticks.ticks[8]);
        while (!HardwareManager::GetInstance().WaitForEvent(TimeSpan::FromMilliSeconds(100))) {
            state += 100;
            if (state >= 5000) state.load();        // a warning was printed here
        }
        state = 0;
        getTick(&ticks.ticks[9]);
        if (!tickReaders.empty()) {
            lockB.Lock();
            for (auto it = tickReaders.begin(); it != tickReaders.end(); ++it) it->Write(ticks);
            lockB.Unlock();
        }
    }
    return 0;
}

// 0x11083d0 _ZN2nn3atk6detail6driver11SoundThread24UnregisterPlayerCallbackEPNS3_14PlayerCallbackE
void SoundThread::UnregisterPlayerCallback(PlayerCallback* callback) { playerCallbacks.erase(playerCallbacks.at(playerCallbacks.ToNode(*callback))); }

} } } }
