// nn::atk::detail::fnd::ThreadImpl: what fnd::Thread is inside; the member names are guesses.
#pragma once
#include "sdk/atk_SoundThread.h"
namespace nn { namespace os {
struct ThreadType { u64 data[0x38]; }; Result CreateThread(ThreadType*, void (*)(void*), void*, void*, size_t, int, int); void StartThread(ThreadType*); void SetThreadCoreMask(ThreadType*, int, u64);
}
namespace atk { namespace detail { namespace fnd {
class ThreadImpl {                                                         // Thread as this file sees it
public:
    bool Run(Thread::RunArgsBase& args); bool Create(os::ThreadType* type, os::ThreadType*& out, Thread::RunArgsBase& args); void SetName(const char* name); void SetCoreMask(int idealCore, u32 mask); void OnRun();   // 0x1117670, 0x1117770, 0x1117790, 0x11177a0
    static void ThreadMain(void* argument);                                // 0x11176f0
    u32 state; os::ThreadType thread; os::ThreadType* handle; int priority, fsPriority; void* param; ThreadHandler* handler; bool isFinished;   // 0, 8, 0x1c8, 0x1d0, 0x1d8, 0x1e0, 0x1e8
};
} } } }
