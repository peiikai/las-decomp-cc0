// build: lto
// Creates the event of a boss. Its constructor and what has to be undone show every member (see actor/Event.h).
#include "actor/std.h"
namespace per { struct Enemy; }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Enemy>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }   // 0x0159170
}}
#include "actor/Event.h"

namespace per {
// Two calls, so that std::make_shared stays a function as in the game.
__attribute__((used)) void makeEvent(std::shared_ptr<Event>& p) { p = std::make_shared<Event>(); p = std::make_shared<Event>(); }
}
// family 0x0169e80 _ZNSt3__110shared_ptrIN3per5EventEE11make_sharedIJEEES3_DpOT_
