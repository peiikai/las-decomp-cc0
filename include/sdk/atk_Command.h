// nn::atk::detail: the commands that the program sends to the sound thread, as far as the mixers use them. The class names follow older sound
// libraries of the same family, the members are guesses.
#pragma once
#include "sdk/atk_Effect.h"
#include "sdk/atk_SoundThread.h"
namespace nn { namespace os { void SendMessageQueue(MessageQueueType*, u64); void ReceiveMessageQueue(u64*, MessageQueueType*); } }
namespace nn { namespace atk {
class BufferAllocator {
public:
    BufferAllocator(void* memory, size_t length);
    void* Allocate(size_t size, size_t alignment); void* Allocate(size_t size, size_t alignment, int count);
    char* base; size_t used, length;
};
namespace detail {
struct Command { Command* next; int id; u32 tag; size_t end; };              // 0x18 bytes
enum DriverCommandId { DriverCommandId_RegisterDisposeCallback = 0x43, DriverCommandId_UnregisterDisposeCallback = 0x44, DriverCommandId_EffectAppend = 0x45, DriverCommandId_EffectClear = 0x49, DriverCommandId_SubMixUpdateDestination = 0x4a, DriverCommandId_SubMixUpdateMixVolume = 0x4b, DriverCommandId_AllVoicesUpdate = 0x4d };
struct DriverCommandDisposeCallback : Command { void* callback; };
struct DriverCommandVoiceFlag : Command { u32 flags; };
struct DriverCommandEffect : Command { int bus; EffectBase* effect; void* buffer; size_t size; OutputMixer* mixer; };
struct DriverCommandSubMixUpdateDestination : Command { SubMix* mix; };
struct DriverCommandSubMixUpdateMixVolume : Command { SubMix* mix; int bus, channel, destinationBus, destinationChannel; };
class CommandManager {                                                     // 0x118 bytes
public:
    typedef void (*ProcessCommandListFunction)(Command* list); typedef void (*RequestProcessFunction)(); enum { CommandId_Dummy = -1 };
    CommandManager(); ~CommandManager();                    // 0x11069e0, 0x1106a10
    void Finalize();                                                       // 0x1106a60
    void Initialize(void* buffer, size_t size, size_t commandBufferSize, int queueCount, ProcessCommandListFunction function);   // 0x1106ab0
    static size_t GetRequiredMemorySize(size_t commandBufferSize, int queueCount);   // 0x1106b60
    void* AllocateMemory(size_t size, bool isWait);                        // 0x1106b80
    void ProcessCommandReply();                                            // 0x1106ef0
    u32 Flush(bool isForced, bool isWait);                                 // 0x1106f80
    void WaitCommandReply(u32 tag);                                        // 0x1107060
    u32 PushCommand(Command* command);                                     // 0x1107100
    u32 FlushCommand(bool isForced);                                       // 0x1107130
    bool ProcessCommand();                                                 // 0x1107210
protected:
    struct MessageQueue {                                                  // 0x58 bytes
        MessageQueue() : isInitialized(false) {}
        void Initialize(u64* p, int count) { if (!isInitialized) { os::InitializeMessageQueue(&queue, p, count); isInitialized = true; } } void Finalize() { if (isInitialized) { os::FinalizeMessageQueue(&queue); isInitialized = false; } }
        os::MessageQueueType queue; u64 p30[3]; u64* buffer; bool isInitialized;   // 0, 0x48, 0x50
    };
    void* TryAllocateMemory(size_t size); void FinishCommandList(Command* list); bool TryReceiveReply(); Command* ReceiveReply(); u32 FlushList(bool isForced);
    bool isAvailable; ProcessCommandListFunction processFunction; RequestProcessFunction requestFunction; MessageQueue sendQueue, replyQueue;   // 0, 8, 0x10, 0x18, 0x70
    Command* listBegin; Command* listEnd; std::atomic<int> sendCount; u32 tag, finishedTag; u32* memory; size_t memoryCount, memoryBegin, memoryEnd; bool isMemoryFull; UNKNOWN(10c, 0x110); int allocateCount;   // 0xc8, 0xd0, 0xd8, 0xdc, 0xe0, 0xe8 .. 0x100, 0x108, 0x110
};
class DriverCommand : public CommandManager {
public:
    static DriverCommand& GetInstance(); static DriverCommand& GetInstanceForTaskThread();   // 0x1107d60, 0x1107de0
    size_t GetRequiredMemorySize(size_t commandBufferSize, int queueCount) const; void Initialize(void* buffer, size_t size, size_t commandBufferSize, int queueCount);   // 0x1107e60, 0x1107e70
    static void ProcessCommandList(Command* list); static void RequestProcessCommand();   // 0x1107290, 0x1107eb0
    template <class T> T* AllocateCommand(bool isWait = true) { return static_cast<T*>(AllocateMemory(sizeof(T), isWait)); }
};
} } }
