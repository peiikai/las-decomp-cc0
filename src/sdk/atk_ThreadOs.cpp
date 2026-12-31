// nn::atk::detail::fnd::Thread: the calls to the system.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Thread.h"
namespace nn { namespace atk { namespace detail { namespace fnd {
// 0x1117670 _ZN2nn3atk6detail3fnd10ThreadImpl6CreateEPNS_2os10ThreadTypeERS6_RNS2_6Thread11RunArgsBaseE
bool ThreadImpl::Create(os::ThreadType* type, os::ThreadType*&, Thread::RunArgsBase& args) {
    if (os::CreateThread(type, ThreadMain, this, args.stack, args.stackSize, args.priority, args.idealCore).value != 0) { handle = reinterpret_cast<os::ThreadType*>(static_cast<uintptr_t>(0xffffffff)); return false; }
    fsPriority = args.priorityKind; os::StartThread(type); handle = type; return true;
}
// 0x1117790 _ZN2nn3atk6detail3fnd10ThreadImpl11SetCoreMaskEij
void ThreadImpl::SetCoreMask(int idealCore, u32 mask) { os::SetThreadCoreMask(&thread, idealCore, mask); }
} } } }
