// Keeps a function under a name, or replaces the one that is there.
// build: lto
// level: O3 (the loop is split by whether the name is missing, which clang 7 does only at -O3)
#include "actor/std.h"
#include "actor/Callbacks.h"

namespace per { struct Event; }
typedef std::function<void(per::Event*)> Callback;

// family 0x015e430 _ZN12CallbackListINSt3__18functionIFvPN3per5EventEEEEE3setERK4NameRKS6_
// family 0x015e8a0 _ZNSt3__16vectorIN12CallbackListINS_8functionIFvPN3per5EventEEEEE4ItemENS_9allocatorIS9_EEE21__push_back_slow_pathIS9_EEvOT_
// family 0x015eae0 _ZNSt3__16vectorIN12CallbackListINS_8functionIFvPN3per5EventEEEEE4ItemENS_9allocatorIS9_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS9_RSB_EE
// family 0x015ea30 _ZNSt3__114__split_bufferIN12CallbackListINS_8functionIFvPN3per5EventEEEEE4ItemERNS_9allocatorIS9_EEEC2EmmSC_
__attribute__((used)) void setTwo(CallbackList<Callback>& list, const Name& name, const Callback& f) {  // some caller
    list.set(name, f);
    list.set(name, f);
}
