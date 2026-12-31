// nn::atk::detail::driver::SoundThread, the thread that updates all sounds. The class name comes from a string of the game.
#pragma once
#include "sdk/atk_Effect.h"
namespace nn {
namespace os { struct MessageQueueType { u64 data[6]; }; struct Tick { s64 value; }; void FinalizeMutex(MutexType*) noexcept; void FinalizeMessageQueue(MessageQueueType*) noexcept; void InitializeMessageQueue(MessageQueueType*, u64*, u64); void JamMessageQueue(MessageQueueType*, u64);
               bool TrySendMessageQueue(MessageQueueType*, u64); bool TryReceiveMessageQueue(u64*, MessageQueueType*); Tick GetSystemTick(); void SleepThread(TimeSpan); Tick ConvertToTick(TimeSpan);
               inline Tick operator-(Tick a, Tick b) { return Tick{ a.value - b.value }; } }
namespace audio {
void* SetPerformanceFrameBuffer(AudioRendererConfig*, void*, size_t);
struct PerformanceEntry { int nodeId; int start, time; u8 type; u8 subType; int extra[2]; };
class PerformanceInfo { public: PerformanceInfo(); ~PerformanceInfo(); bool SetBuffer(const void*, size_t); bool MoveToNextFrame();
    int GetFrameIndex() const; bool IsRenderingTimeLimitExceeded() const; const PerformanceEntry* GetEntries(int*) const; int GetTotalProcessingTime() const; int GetVoiceDropCount() const; u64 data[5]; };
}
namespace atk { namespace detail {
namespace fnd {
class ThreadHandler;
class Thread {
public:
    struct RunArgsBase { RunArgsBase(); const char* name; void* stack; size_t stackSize; int idealCore, coreMask; int priority, priorityKind; void* param; ThreadHandler* handler; };   // 0x11174b0
    Thread(); ~Thread() noexcept;                                                        // 0x11174e0
    bool Run(RunArgsBase& args);                                           // 0x11174f0
    void WaitForExit();                                                    // 0x11175e0
    void Release();                                                        // 0x11175f0
    u64 data[0x3e];
};
class ThreadHandler { public: virtual ~ThreadHandler() {} virtual u32 Run(void* param) = 0; };
struct CriticalSection { CriticalSection() { os::InitializeMutex(&mutex, true, 0); } ~CriticalSection() { os::FinalizeMutex(&mutex); } void Lock() { os::LockMutex(&mutex); } void Unlock() { os::UnlockMutex(&mutex); } os::MutexType mutex; };
struct MessageQueue { enum { MessageCount = 32 }; MessageQueue() { os::InitializeMessageQueue(&queue, buffer, MessageCount); } ~MessageQueue() { os::FinalizeMessageQueue(&queue); } os::MessageQueueType queue; u64 p30[3]; u64 buffer[MessageCount]; u64 p148; };
}
namespace driver {
struct TickRange { TickRange() : begin(), end() {} TickRange(os::Tick a, os::Tick b) : begin(a), end(b) {} os::Tick begin, end; };
struct SoundThreadProfile {                                                // 0xfa8 bytes, the names are guesses
    u32 frame;                                                             // 0
    TickRange thread, subMix, finalMix, voices, deviceSink, bufferSink, total;   // 8
    int voiceCount, rendererVoiceCount, extraVoiceCount, dropCount;        // 0x78
    bool limitExceeded;                                                    // 0x88
    os::Tick threadTime;                                                   // 0x90
    TickRange extraSubMix;                                                 // 0x98
    TickRange voice[192];                                                  // 0xa8
    int voiceNodeId[192];                                                  // 0xca8
};
struct ThreadTicks { ThreadTicks() : frame(), request(), ticks() {} os::Tick frame, request, ticks[14]; };                // 0x80 bytes, a guess
template <class T> struct RingReader {                                      // a ring of these, a guess
    void Write(const T& t) {
        if (count < capacity) { items[index++] = t; if (index == capacity) index = 0; ++count; }
    }
    util::IntrusiveListNode link; u64 p10; T* items; int capacity, index, p28; std::atomic<int> count;
};
typedef RingReader<ThreadTicks> ThreadTickReader;
class ProfileReader { public: void Record(const SoundThreadProfile& profile); util::IntrusiveListNode link; };    // 0x1119e60
class PerformanceWriter { public: void Record(const void* data, size_t size, os::Tick begin); struct Frame { void* buffer; size_t size; os::Tick begin; }; Frame* frames; int count; std::atomic<int> writeIndex, readIndex; };                // 0x1119c50
class SoundThread : public fnd::ThreadHandler {                            // table 0x1c53ea8
public:
    class SoundFrameCallback { public: virtual ~SoundFrameCallback() {} virtual void OnBeginSoundFrame(); virtual void OnEndSoundFrame(); util::IntrusiveListNode link; };
    class PlayerCallback { public: virtual ~PlayerCallback() {} virtual void OnUpdateFrameSoundThread(u32 frames); virtual void OnUpdateFrameSoundThreadWithAudioFrequency(u32 frames); virtual void OnShutdownSoundThread(); util::IntrusiveListNode link; };
    SoundThread() : created(false), paused(false), begin(), end(), performanceIndex(0), performance(false), getTick(nullptr), recording(false), writer(nullptr), state(0) {}
    virtual ~SoundThread();
    virtual u32 Run(void* param);
    static SoundThread& GetInstance();                                     // 0x1107ed0
    bool CreateSoundThread(int priority, void* stack, size_t stackSize, int idealCore, u32 coreMask);   // 0x11080b0
    void Initialize(void* buffer, size_t size, bool performance, bool ticks, bool user);     // 0x1108140
    void Destroy();                                                        // 0x11081f0
    void Finalize();                                                       // 0x1108250
    void ForceWakeup();                                                    // 0x11082c0
    void RegisterSoundFrameCallback(SoundFrameCallback* callback); void UnregisterSoundFrameCallback(SoundFrameCallback* callback);
    void RegisterPlayerCallback(PlayerCallback* callback); void UnregisterPlayerCallback(PlayerCallback* callback);
    enum UpdateType { UpdateType_AudioFrame, UpdateType_GameFrame };       // guesses
    void FrameProcess(UpdateType type);                                    // 0x1108400
    void RecordProfile(audio::PerformanceInfo& info, os::Tick begin, os::Tick end, int extra);    // 0x11086a0
    int GetElapsedFrames() const { const int n = static_cast<int>(count - previousCount); return n < 0 ? 0 : n; }
    fnd::Thread thread;                                                    // 8
    fnd::MessageQueue queue;                                               // 0x1f8
    fnd::CriticalSection frameLock, callbackLock;                          // 0x348
    util::IntrusiveList<SoundFrameCallback, 8> frameCallbacks;             // 0x388
    util::IntrusiveList<PlayerCallback, 8> playerCallbacks;                // 0x398
    void (*volatile userCallback)(void*); void* userArgument;                       // 0x3a8
    void (*volatile wakeCallback)(void*); void* wakeArgument;                       // 0x3b8
    void (*volatile requestCallback)(void*); void* requestArgument;                 // 0x3c8
    u32 coreMask; bool created, paused;                                    // 0x3d8
    os::Tick begin, end;                                                   // 0x3e0
    void* performanceBuffer[3]; size_t performanceBufferSize;              // 0x3f0
    int performanceIndex; bool performance;                                // 0x410
    void (*getTick)(os::Tick*);                                            // 0x418
    bool recording;                                                        // 0x420
    util::IntrusiveList<ProfileReader, 0> readers;                         // 0x428
    PerformanceWriter* writer;                                             // 0x438
    util::IntrusiveList<ProfileReader, 0> p440;                            // 0x440
    fnd::CriticalSection lockA;                                            // 0x450
    ThreadTicks ticks;                                                     // 0x470
    util::IntrusiveList<ThreadTickReader, 0> tickReaders;                  // 0x4f0
    fnd::CriticalSection lockB;                                            // 0x500
    std::atomic<int> state;                                                // 0x520
    u64 previousCount, count;                                              // 0x528
};
} } } }
