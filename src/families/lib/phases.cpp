// build: lto
// flags: -g
// The constructors of the phases in lib/phases.h. Names are guesses.
#include "lib/phases.h"

namespace per {
Timed::Timed(Where place, unsigned sound, const Tempo* tempo) : Phase(place), mTempo(tempo), mSound(sound) {}
Timed::~Timed() {}
Waited::Waited(Where place, float length) : Phase(place), mLength(length) {}
Reached::Reached(Where place, unsigned char kind, float a, float b, float c, float d) : Phase(place), mKind(kind), mB(b), mD(d), mA(a), mC(c) {}
Talk::Talk(const Place& place, std::shared_ptr<Speaker> speaker) : Behavior(place), mSpeaker(speaker) {}
}
