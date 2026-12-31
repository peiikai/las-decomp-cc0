// build: lto phases.cpp manager.cpp base_object.cpp
// flags: -g
// Functions that make a phase of an actor (lib/phases.h) and hand it out as a shared pointer, as in makers.cpp. Names are guesses.
#include "lib/phases.h"

#define KEEP __attribute__((used))

namespace per {
extern const Tempo kTempo;                                   // 0x16fdfd4: starts with 5.0
std::shared_ptr<Timed> makeUsual(Where place) { return std::shared_ptr<Timed>(new Timed(place, 0x0fdd9b16, &kTempo)); }                                // 0xadd030
std::shared_ptr<Timed> makeTimed(Where place, unsigned sound, const Tempo* tempo) { return std::shared_ptr<Timed>(new Timed(place, sound, tempo)); }   // 0xc2bfc0
std::shared_ptr<Waited> makeWaited(Where place, float length) { return std::shared_ptr<Waited>(new Waited(place, length)); }                           // 0x393480
std::shared_ptr<Reached> makeReached(Where place, unsigned char kind, float a, float b, float c) { return std::shared_ptr<Reached>(new Reached(place, kind, a, b, c, 1.0f)); }                // 0xa4c1d0
std::shared_ptr<Reached> makeReachedAt(Where place, unsigned char kind, float a, float b, float c, float d) { return std::shared_ptr<Reached>(new Reached(place, kind, a, b, c, d)); }        // 0xbcffe0
std::shared_ptr<Talk> makeTalk(const Behavior::Place& place, const std::shared_ptr<Speaker>& speaker) { return std::shared_ptr<Talk>(new Talk(place, speaker)); }     // 0xc53a10

template <int N> KEEP __attribute__((minsize)) void callers(void** p, Where place, unsigned sound, const Tempo* tempo, unsigned char kind, float a, float b, float c, float d, const Behavior::Place& below, const std::shared_ptr<Speaker>& speaker) {
#define CALL(x) new (p) auto(x)
    new Behavior(below);                                     // more makers in the game call the constructor of BaseObject
    CALL(makeTalk(below, speaker)); CALL(makeUsual(place)); CALL(makeTimed(place, sound, tempo)); CALL(makeWaited(place, a)); CALL(makeReached(place, kind, a, b, c)); CALL(makeReachedAt(place, kind, a, b, c, d));
}
template void callers<0>(void**, Where, unsigned, const Tempo*, unsigned char, float, float, float, float, const Behavior::Place&, const std::shared_ptr<Speaker>&);
template void callers<1>(void**, Where, unsigned, const Tempo*, unsigned char, float, float, float, float, const Behavior::Place&, const std::shared_ptr<Speaker>&);
}

// Matched against the game (one address of each family):
// family 0x0add030 _ZN3per9makeUsualERKN10BaseObject5PlaceE
// family 0x0c2bfc0 _ZN3per9makeTimedERKN10BaseObject5PlaceEjPKNS_5TempoE
// family 0x0393480 _ZN3per10makeWaitedERKN10BaseObject5PlaceEf
// family 0x0a4c1d0 _ZN3per11makeReachedERKN10BaseObject5PlaceEhfff
// family 0x0bcffe0 _ZN3per13makeReachedAtERKN10BaseObject5PlaceEhffff
// family 0x0c53a10 _ZN3per8makeTalkERKN8Behavior5PlaceERKNSt3__110shared_ptrINS_7SpeakerEEE
