// build: lto ../lib/types.cpp
// The small questions about the event of a boss. The same code as in lib/linked.cpp, here for the class of the other enemy files.
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "actor/Event.h"
#include "lib/states.h"

namespace per {
// family 0x015e2a0 _ZNK3per5Event12isActorAliveEv
__attribute__((used)) bool Event::isActorAlive() const { return isAlive(mActor); }
// family 0x015e3a0 _ZNK3per5Event12isOtherAliveEv
__attribute__((used)) bool Event::isOtherAlive() const { return isAlive(mTalker); }
}
