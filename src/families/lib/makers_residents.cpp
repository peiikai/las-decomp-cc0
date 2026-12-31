// build: lto resident.cpp manager.cpp base_object.cpp
// flags: -g
// Functions that make a thing that stands in the level (lib/resident.h) and hand it out as a shared pointer, as in makers.cpp. Names are guesses.
#include "lib/resident.h"

#define KEEP __attribute__((used))

namespace per {
std::shared_ptr<Resident> makeResident(Where place, const Held& held, const int& state, const std::weak_ptr<Guest>& other) { return std::shared_ptr<Resident>(new Resident(place, held, 1, state, other)); }     // 0xc83c10
std::shared_ptr<Settled> makeSettled(Where place, const Held& held, const std::weak_ptr<Guest>& other) { return std::shared_ptr<Settled>(new Settled(place, held, other)); }     // 0xb30dc0

template <int N> KEEP __attribute__((minsize)) void callers(void** p, Where place, const Held& held, const int& kind, const int& state, const std::weak_ptr<Guest>& other) {
#define CALL(x) new (p) auto(x)
    CALL(makeResident(place, held, state, other)); CALL(makeSettled(place, held, other));
    new Resident(place, held, kind, state, other);           // the game has a caller that gives another kind
}
template void callers<0>(void**, Where, const Held&, const int&, const int&, const std::weak_ptr<Guest>&);
template void callers<1>(void**, Where, const Held&, const int&, const int&, const std::weak_ptr<Guest>&);
}

// Matched against the game (one address of each family):
// family 0x0c83c10 _ZN3per12makeResidentERKN10BaseObject5PlaceERKNS_4HeldERKiRKNSt3__18weak_ptrINS_5GuestEEE
// family 0x0b30dc0 _ZN3per11makeSettledERKN10BaseObject5PlaceERKNS_4HeldERKNSt3__18weak_ptrINS_5GuestEEE
// family 0x104d610 _ZN3per8ResidentC2ERKN10BaseObject5PlaceENS_4HeldEiiNSt3__18weak_ptrINS_5GuestEEE
