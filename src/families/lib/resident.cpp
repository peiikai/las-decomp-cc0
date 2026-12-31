// build: lto
// flags: -g
// The constructors of the things that stand in the level (lib/resident.h). Names are guesses.
#include "lib/resident.h"

namespace per {
Settled::Settled(Where place, Held held, std::weak_ptr<Guest> other) : Phase(place), mOther(other), mHeld(held) {}
Resident::Resident(Where place, Held held, int kind, int state, std::weak_ptr<Guest> other) : Settled(place, held, other), mKind(kind), mState(state) {}
}

// Matched against the game (one address of each family):
