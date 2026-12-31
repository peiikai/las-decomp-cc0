// nn::atk::detail: work that is done on a thread of its own (loading of sound data and streams). The names are guesses, except "TaskThread", which is a string.
#pragma once
#include "sdk/atk_SoundThread.h"
namespace nn {
namespace os {
struct EventType { u64 data[5]; }; enum EventClearMode { EventClearMode_ManualClear, EventClearMode_AutoClear };
void InitializeEvent(EventType*, bool, EventClearMode); void FinalizeEvent(EventType*) noexcept; void SignalEvent(EventType*); void ClearEvent(EventType*); void WaitEvent(EventType*); bool TryWaitEvent(EventType*);
void InitializeMessageQueue(MessageQueueType*, u64*, u64); void SendMessageQueue(MessageQueueType*, u64);
}
namespace atk { namespace detail {
struct CacheProfile { CacheProfile() : begin(0), length(0), position(0), player(nullptr) {} size_t begin, length, position; const void* player; };   // 0x20 bytes
struct DecodeProfile { os::Tick beginTick; int count; os::Tick decodeTick, skipTick; };   // 0x20 bytes, the members are guesses
struct TaskProfile {                                                       // 0x58 bytes, the members are guesses
    enum Type { Type_LoadStreamBlock, Type_DecodeStreamBlock };
    struct LoadProfile { void SetData(const os::Tick& begin, const os::Tick& end, const CacheProfile& cache); os::Tick beginTick, endTick; size_t cacheBegin, cacheLength, position; const void* player; };   // 0x1119eb0
    struct StreamDecodeProfile { void SetData(const os::Tick& begin, const os::Tick& end, const DecodeProfile& profile, const CacheProfile& cache); os::Tick beginTick, endTick; size_t cacheBegin, cacheLength, position; os::Tick decodeBegin, decodeTick, skipTick; int count; const void* player; };   // 0x1119ef0
    Type type; union { LoadProfile load; StreamDecodeProfile decode; };    // 0, 8
};
class TaskProfileLogger { public: TaskProfileLogger(); ~TaskProfileLogger() { os::FinalizeMutex(&mutex); } void Record(const TaskProfile& profile); util::IntrusiveListNode root; os::MutexType mutex; bool isEnabled; };   // 0x1119f50, 0x1119f90
class Task {                                                               // table 0x1c53ef8, 0x48 bytes
public:
    enum Status { Status_Free, Status_Append, Status_Execute, Status_Done, Status_Cancel };
    Task(); virtual ~Task(); virtual void Execute(TaskProfileLogger& logger) = 0;
    void SetId(u32 value) { id = value; } u32 GetId() const { return id; }
    void Cancel() { status = Status_Cancel; event.Signal(); }
    struct Event { Event() { os::InitializeEvent(&event, false, os::EventClearMode_ManualClear); } ~Event() { os::FinalizeEvent(&event); } void Signal() { os::SignalEvent(&event); } void Clear() { os::ClearEvent(&event); } void Wait() { os::WaitEvent(&event); } bool TryWait() { return os::TryWaitEvent(&event); } os::EventType event; };
    util::IntrusiveListNode link; Event event; Status status; u32 id;      // 8, 0x18, 0x40
};
class TaskManager {                                                        // 0x1e0 bytes
public:
    enum Priority : u32 { Priority_Low, Priority_Middle, Priority_High, Priority_Count }; enum { MessageCount = 32 };
    static TaskManager& GetInstance();                                     // 0x1108e50
    void Initialize(bool isProfilerEnabled); void Finalize(); void CancelAllTask();   // 0x1108f30, 0x1108f40, 0x1109330
    void AppendTask(Task* task, Priority priority); Task* PopTask(); Task* GetNextTask(); void ExecuteTask(); void CancelTask(u32 id); void CancelTaskById(u32 id); void WaitTask(); void CancelWaitTask();
private:
    typedef util::IntrusiveList<Task, 8> TaskList;
    TaskManager() : isWaitCancelled(false) {}
    struct Lock_ { Lock_() { os::InitializeMutex(&mutex, true, 0); } ~Lock_() { os::FinalizeMutex(&mutex); } os::MutexType mutex; };
    struct Queue { Queue() { os::InitializeMessageQueue(&queue, buffer, MessageCount); } ~Queue() { os::FinalizeMessageQueue(&queue); } os::MessageQueueType queue; UNKNOWN(30, 0x48); u64 buffer[MessageCount]; };
    Task* GetNextTask(Priority priority, bool isRemove);
    TaskList list[Priority_Count]; volatile bool isWaitCancelled; Lock_ lock; Queue queue; TaskProfileLogger logger;   // 0x30, 0x38, 0x58, 0x1a0
};
class TaskThread : public fnd::ThreadHandler {                             // table 0x1c53f30, 0x228 bytes
public:
    static TaskThread& GetInstance();                                      // 0x1109650
    virtual ~TaskThread(); virtual u32 Run(void* param);
    bool Create(int priority, void* stack, size_t stackSize, int idealCore, int coreMask, int priorityKind); void Destroy();
private:
    TaskThread() : isFinished(false), isCreated(false), priorityKind(1) {}
    struct Lock_ { Lock_() { os::InitializeMutex(&mutex, true, 0); } ~Lock_() { os::FinalizeMutex(&mutex); } os::MutexType mutex; };
    fnd::Thread thread; Lock_ lock; volatile bool isFinished; bool isCreated; int priorityKind;   // 8, 0x1f8, 0x218
};
} } }
