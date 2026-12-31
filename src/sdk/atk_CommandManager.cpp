// nn::atk::detail::CommandManager: the way of a list of commands to another thread and back. The memory of the commands is a ring. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Command.h"
namespace nn { namespace atk { namespace detail {
// 0x11069e0 _ZN2nn3atk6detail14CommandManagerC2Ev
CommandManager::CommandManager() : isAvailable(false), memory(nullptr), memoryCount(0), memoryBegin(0), memoryEnd(0), isMemoryFull(true) { processFunction = nullptr; requestFunction = nullptr; }
// 0x1106a10 _ZN2nn3atk6detail14CommandManagerD2Ev
CommandManager::~CommandManager() { Finalize(); }
// 0x1106a60 _ZN2nn3atk6detail14CommandManager8FinalizeEv
void CommandManager::Finalize() { sendQueue.Finalize(); replyQueue.Finalize(); isAvailable = false; }
// 0x1106ab0 _ZN2nn3atk6detail14CommandManager10InitializeEPvmmiPFvPNS1_7CommandEE
void CommandManager::Initialize(void* buffer, size_t, size_t commandBufferSize, int queueCount, ProcessCommandListFunction function) {
    void* const p = static_cast<u8*>(buffer) + commandBufferSize; memory = static_cast<u32*>(buffer); memoryCount = commandBufferSize / sizeof(u32); memoryBegin = 0; memoryEnd = 0; isMemoryFull = false; listBegin = nullptr; requestFunction = nullptr; processFunction = function; listEnd = nullptr; tag = 0; sendQueue.buffer = static_cast<u64*>(p); replyQueue.buffer = static_cast<u64*>(p) + queueCount;
    sendQueue.Initialize(sendQueue.buffer, queueCount); replyQueue.Initialize(replyQueue.buffer, queueCount + 1); sendCount = 0; isAvailable = true;
}
// 0x1106b60 _ZN2nn3atk6detail14CommandManager21GetRequiredMemorySizeEmi
size_t CommandManager::GetRequiredMemorySize(size_t commandBufferSize, int queueCount) { return commandBufferSize + sizeof(u64) * queueCount + sizeof(u64) * (queueCount + 1); }
inline void CommandManager::FinishCommandList(Command* list) {
    finishedTag = list->tag; Command* last; do { allocateCount--; last = list; list = list->next; } while (list != nullptr); memoryEnd = last->end; isMemoryFull = false;
}
inline bool CommandManager::TryReceiveReply() { u64 message; if (!os::TryReceiveMessageQueue(&message, &replyQueue.queue)) { return false; } FinishCommandList(reinterpret_cast<Command*>(message)); return true; }
inline Command* CommandManager::ReceiveReply() {
    u64 message; if (!os::TryReceiveMessageQueue(&message, &replyQueue.queue)) { if (requestFunction != nullptr) { requestFunction(); } os::ReceiveMessageQueue(&message, &replyQueue.queue); }
    Command* const list = reinterpret_cast<Command*>(message); FinishCommandList(list); return list;
}
static inline u32* AllocateRing(u32* memory, size_t memoryCount, size_t& memoryBegin, const volatile size_t& end, size_t count) {
    if (end > memoryBegin) { if (memoryBegin + count > end) { return nullptr; } u32* const p = &memory[memoryBegin]; memoryBegin += count; return p; }
    else if (memoryBegin + count > memoryCount) { if (count > end) { return nullptr; } memoryBegin = count; return memory; }
    else { u32* const p = &memory[memoryBegin]; memoryBegin += count; return p; }
}
inline void* CommandManager::TryAllocateMemory(size_t size) {
    if (isMemoryFull) { return nullptr; } const size_t count = (size + sizeof(u32) - 1) / sizeof(u32); const volatile size_t end = memoryEnd; u32* const p = AllocateRing(memory, memoryCount, memoryBegin, end, count); if (p == nullptr) { return nullptr; } if (memoryBegin == end) { isMemoryFull = true; } reinterpret_cast<Command*>(p)->end = memoryBegin; return p;
}
inline u32 CommandManager::FlushList(bool isForced) {
    Command* list = listBegin; if (list == nullptr) { if (!isForced) { return 0; } Command* const command = static_cast<Command*>(AllocateMemory(sizeof(Command), false)); command->id = CommandId_Dummy; PushCommand(command); list = listBegin; }
    const u32 result = tag; ++sendCount; const u64 message = reinterpret_cast<u64>(list);
    if (!os::TrySendMessageQueue(&sendQueue.queue, message)) { if (!isForced) { return 0; } if (requestFunction != nullptr) { requestFunction(); } os::SendMessageQueue(&sendQueue.queue, message); }
    listBegin->tag = result; tag++; listBegin = nullptr; listEnd = nullptr; return result;
}
// OPEN 0x1106b80 _ZN2nn3atk6detail14CommandManager14AllocateMemoryEmb: shape of the loop that waits for free memory
void* CommandManager::AllocateMemory(size_t size, bool) {
    void* p = TryAllocateMemory(size); if (p == nullptr) { while (TryReceiveReply()) {} p = TryAllocateMemory(size); }
    while (p == nullptr) { if (listBegin != nullptr) { WaitCommandReply(FlushCommand(true)); } else { ReceiveReply(); } p = TryAllocateMemory(size); }
    allocateCount++; return p;
}
// 0x1106ef0 _ZN2nn3atk6detail14CommandManager19ProcessCommandReplyEv
void CommandManager::ProcessCommandReply() { while (TryReceiveReply()) {} }
// 0x1106f80 _ZN2nn3atk6detail14CommandManager5FlushEbb
u32 CommandManager::Flush(bool isForced, bool) { return FlushList(isForced); }
// 0x1107060 _ZN2nn3atk6detail14CommandManager16WaitCommandReplyEj
void CommandManager::WaitCommandReply(u32 value) { while (ReceiveReply()->tag != value) {} }
// 0x1107100 _ZN2nn3atk6detail14CommandManager11PushCommandEPNS1_7CommandE
u32 CommandManager::PushCommand(Command* command) { if (listEnd == nullptr) { listBegin = command; listEnd = command; } else { listEnd->next = command; listEnd = command; } command->next = nullptr; return tag; }
// 0x1107130 _ZN2nn3atk6detail14CommandManager12FlushCommandEb
u32 CommandManager::FlushCommand(bool isForced) { return FlushList(isForced); }
// 0x1107210 _ZN2nn3atk6detail14CommandManager14ProcessCommandEv
bool CommandManager::ProcessCommand() {
    u64 message; if (!os::TryReceiveMessageQueue(&message, &sendQueue.queue)) { return false; } --sendCount;
    if (reinterpret_cast<Command*>(message)->id != CommandId_Dummy) { processFunction(reinterpret_cast<Command*>(message)); } os::SendMessageQueue(&replyQueue.queue, message); return true;
}
} } }
