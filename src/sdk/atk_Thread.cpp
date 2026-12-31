// nn::atk::detail::fnd::Thread: a thread that runs a handler.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Thread.h"
namespace nn { namespace atk { namespace detail { namespace fnd {
// 0x11174f0 _ZN2nn3atk6detail3fnd10ThreadImpl3RunERNS2_6Thread11RunArgsBaseE
bool ThreadImpl::Run(Thread::RunArgsBase& args) {
    if (args.stack == nullptr) return false;
    if (args.stackSize == 0) return false;
    if (args.priority > 31) return false;
    if (args.handler == nullptr) return false;
    param = args.param; handler = args.handler;
    if (!Create(&thread, handle, args)) return false;
    SetName(args.name); if (args.coreMask != 0) SetCoreMask(args.idealCore, args.coreMask);
    priority = args.priority; OnRun(); return true;
}
} } } }
