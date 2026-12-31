// The function that an event of a boss calls when it is done (actor/Event.h). In a file of its own because the two questions stay calls. Names are guesses.
#include "actor/std.h"
#include "actor/Event.h"

namespace per {
__attribute__((used)) void Event::endAndCall(const std::function<void(Done&)>& whenDone) {        // the empty function if none is given
    if (!isActorAlive() || !isOtherAlive()) return;
    mNumber = 14;
    mOnDone = whenDone ? whenDone : cNothing;
}
}

// Matched against the game (one address of each family):
// family 0x0201b10 _ZN3per5Event10endAndCallERKNSt3__18functionIFvRNS_4DoneEEEE
