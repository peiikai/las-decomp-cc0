// Stand-in: declarations of the nn::os functions PhysX calls. Sizes and offsets are taken from the game's code, member names are guesses.
#pragma once
#include <stddef.h>
#include <stdint.h>
namespace nn {
class Result { uint32_t mValue; public: bool IsSuccess() const { return mValue == 0; } bool IsFailure() const { return mValue != 0; } };
class TimeSpan { int64_t mNanoSeconds; };
namespace os {
struct MutexType { uint64_t _storage[4]; };
struct ConditionVariableType { uint64_t _storage[1]; };
struct ThreadType { uint64_t _a[8]; uint32_t _b; int32_t _basePriority; uint64_t _c[44]; const char* _namePointer; uint64_t _d[2]; };
struct TlsSlot { uint32_t _innerValue; };
struct Tick { int64_t _value; explicit Tick(int64_t v) : _value(v) {} int64_t GetInt64Value() const { return _value; } };
typedef void (*ThreadFunction)(void*);

void InitializeMutex(MutexType*, bool recursive, int lockLevel);
void FinalizeMutex(MutexType*) noexcept;
void LockMutex(MutexType*);
bool TryLockMutex(MutexType*);
void UnlockMutex(MutexType*);

void InitializeConditionVariable(ConditionVariableType*);
void FinalizeConditionVariable(ConditionVariableType*) noexcept;
void BroadcastConditionVariable(ConditionVariableType*);
void WaitConditionVariable(ConditionVariableType*, MutexType*);
int TimedWaitConditionVariable(ConditionVariableType*, MutexType*, TimeSpan);

Result CreateThread(ThreadType*, ThreadFunction, void* argument, void* stack, size_t stackSize, int priority);
void DestroyThread(ThreadType*) noexcept;
void StartThread(ThreadType*);
void WaitThread(ThreadType*);
void YieldThread();
ThreadType* GetCurrentThread();
void SetThreadNamePointer(ThreadType*, const char*);
void SetThreadCoreMask(ThreadType*, int idealCore, uint64_t mask);
void GetThreadCoreMask(int* idealCore, uint64_t* mask, const ThreadType*);
uint64_t GetThreadAvailableCoreMask();

Result AllocateTlsSlot(TlsSlot*, void (*destructor)(uint64_t));
void FreeTlsSlot(TlsSlot);
uint64_t GetTlsValue(TlsSlot);
void SetTlsValue(TlsSlot, uint64_t);

int64_t GetSystemTickFrequency();
Tick GetSystemTick();
TimeSpan ConvertToTimeSpan(Tick);
} }
