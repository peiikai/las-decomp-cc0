// Collision callbacks that keep a weak pointer to their actor and do nothing once it is gone: the classes whose
// callbacks release the actor in place (the others are in ../lib/weak.cpp). Names are guesses.
// build: lto ../lib/types.cpp
#include "lib/actor.h"
#include "lib/states.h"
#define KEEP __attribute__((used))

namespace per {
struct Pair { unsigned char a, b; };             // two small numbers passed by value
struct Hit;
struct Answer {                                  // 3: no answer
    unsigned char kind, value;
    Answer(int k, int v) : kind(k), value(v) {}  // the constructor decides the order in which the two halves are put together
};
template <int N> struct Struck : Object {
    void onHit(const Pair& kinds, Hit* a, Hit* b);
    void onPush(Hit* a, Hit* b);
    bool accepts(Hit* other);
    Answer onAsk(Hit* a, Hit* b);
};
struct Chooser : Object {
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36();
    virtual bool accepts(Hit* other);            // 0x128
};

template <class T> struct Callback {
    std::weak_ptr<T> mActor;
    KEEP void hit(Pair kinds, Hit* a, Hit* b) const {
        auto actor = mActor.lock();
        if (isAlive(actor)) actor->onHit(kinds, a, b);
    }
    KEEP void push(Hit* a, Hit* b) const {
        auto actor = mActor.lock();
        if (isAlive(actor)) actor->onPush(a, b);
    }
    KEEP bool accepts(Hit* other) const {
        auto actor = mActor.lock();
        if (!isAlive(actor)) return false;
        return actor->accepts(other);
    }
    KEEP Answer askAny(Hit* a, Hit* b) const {   // does not look whether the actor is dying
        auto actor = mActor.lock();
        if (actor) return actor->onAsk(a, b);
        return {3, 0};
    }
    KEEP Answer ask(Hit* a, Hit* b) const {
        auto actor = mActor.lock();
        if (!isAlive(actor)) return {3, 0};
        return actor->onAsk(a, b);
    }
};
template struct Callback<Struck<1>>;
template struct Callback<Struck<2>>;
template struct Callback<Struck<3>>;
KEEP bool chooserAccepts(const Callback<Chooser>& c, Hit* h) { return c.accepts(h); }
}
// family 0x0185d10 _ZNK3per8CallbackINS_6StruckILi1EEEE3hitENS_4PairEPNS_3HitES6_
// family 0x0185000 _ZNK3per8CallbackINS_6StruckILi1EEEE4pushEPNS_3HitES5_
// family 0x0185fa0 _ZNK3per8CallbackINS_6StruckILi1EEEE7acceptsEPNS_3HitE
// family 0x0248890 _ZNK3per8CallbackINS_6StruckILi2EEEE3hitENS_4PairEPNS_3HitES6_
// family 0x0248350 _ZNK3per8CallbackINS_6StruckILi2EEEE4pushEPNS_3HitES5_
// family 0x0224be0 _ZNK3per8CallbackINS_6StruckILi3EEEE3askEPNS_3HitES5_
// family 0x01a04a0 _ZNK3per8CallbackINS_7ChooserEE7acceptsEPNS_3HitE
// family 0x022e3f0 _ZNK3per8CallbackINS_6StruckILi3EEEE6askAnyEPNS_3HitES5_
