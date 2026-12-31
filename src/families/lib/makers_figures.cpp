// build: lto figure.cpp manager.cpp
// flags: -g
// Functions that make a figure (lib/figure.h) and hand it out as a shared pointer, as in makers.cpp. Names are guesses.
#define BaseObject FigureObject   // as in figure.cpp
#include "lib/figure.h"

#define KEEP __attribute__((used))

namespace per {
typedef const Behavior::Place& Where;
NameRef nameOf(const char* text) { return {text, strlen(text)}; }

std::shared_ptr<Portrait> makeChefBear(Where place) { return std::shared_ptr<Portrait>(new Portrait(place, nameOf("NpcChefBear"), std::shared_ptr<Looks>())); }          // 0x943b40
std::shared_ptr<Portrait> makeGreatFairy(Where place) { return std::shared_ptr<Portrait>(new Portrait(place, nameOf("NpcGreatFairy"), std::shared_ptr<Looks>())); }     // 0x9cbb30

// Only here so that the makers are called.
template <int N> KEEP __attribute__((minsize)) void callers(void** p, Where place) { new (p) auto(makeChefBear(place)); new (p) auto(makeGreatFairy(place)); }
template void callers<0>(void**, Where);
template void callers<1>(void**, Where);
}
// family 0x0943b40 _ZN3per12makeChefBearERKN8Behavior5PlaceE
// family 0x09cbb30 _ZN3per14makeGreatFairyERKN8Behavior5PlaceE
