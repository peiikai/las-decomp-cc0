// build: lto
// level: O3
// The people that take part in the event of a boss besides the first one (actor/Event.h). Names are guesses.
#include "actor/std.h"
#include "actor/Event.h"

namespace per {
__attribute__((used)) void Event::addOther(unsigned id, const std::weak_ptr<Talker>& other) noexcept { mOthers.emplace(id, other); }
__attribute__((used)) void makeRoom(Event& e, size_t count) { e.mOthers.rehash(count); }          // a second caller, so that the rehash stays a function
}

// Matched against the game (one address of each family):
// family 0x0163d70 _ZN3per5Event8addOtherEjRKNSt3__18weak_ptrINS_6TalkerEEE
