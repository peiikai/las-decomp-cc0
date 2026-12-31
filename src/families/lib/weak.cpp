// build: lto types.cpp
// Callbacks that keep a weak pointer to their actor and do nothing once it is gone (collision callbacks, mostly).
#include "lib/actor.h"
#include "lib/states.h"

#define KEEP __attribute__((used))

namespace per {
struct Pair { unsigned char a, b; };             // two small numbers passed by value
struct Hit;
void wake(Object* o);                            // 0xac4a10
void stop(Object* o, bool now);                  // 0xac47d0

struct Answer { unsigned char kind, value; };       // 3: no answer
template <int N> struct Class : Kind<Class<N>, Scenery> {
    void onHit(const Pair& kinds, Hit* a, Hit* b);
    void onTouch(Hit* a, Hit* b, bool leaving = false);
    void onPush(Hit* a, Hit* b);
    bool accepts(Hit* other);
    void onEnd() noexcept;
    Answer onAsk(Hit* a, Hit* b);
    void onCall(Hit* a, Hit* b);
};

template <class T> struct Callback {
    std::weak_ptr<T> mActor;
    KEEP void hit(Pair kinds, Hit* a, Hit* b) const {
        auto actor = mActor.lock();
        if (isAlive(actor)) actor->onHit(kinds, a, b);
    }
    KEEP void touch(Hit* a, Hit* b) const {
        auto actor = mActor.lock();
        if (isAlive(actor)) actor->onTouch(a, b);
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
    KEEP void end() const {                                                      // 0x1941e0
        auto actor = mActor.lock();
        if (isAlive(actor)) actor->onEnd();
    }
    KEEP Answer ask(Hit* a, Hit* b) const {                                      // 0x19f720
        auto actor = mActor.lock();
        if (isAlive(actor)) return actor->onAsk(a, b);
        return {3, 0};
    }
    KEEP void ignore() const {                                                   // 0x393a40: the function called is empty in this class
        auto actor = mActor.lock();
        if (isAlive(actor)) {}
    }
    KEEP void call(Hit* a, Hit* b) const {                                       // 0x209960
        auto actor = mActor.lock();
        if (actor) actor->onCall(a, b);
    }
};
template struct Callback<Class<1>>;

// The actor an object belongs to, if it is a T (0x984340).
// The owner is kept as another class than Object: its lock() ran with other counts than the one of Object::mWeakThis (named.cpp).
struct Part { char _0[0x48]; std::weak_ptr<Placed> mOwner; };
template <class T> std::shared_ptr<T> dynamicPointerCast(const std::shared_ptr<Placed>& p) {
    Placed* o = p.get();
    const Type& type = TypeOf<T>::get();
    if (o && o->isKindOf(type)) return std::shared_ptr<T>(p, static_cast<T*>(o));
    return std::shared_ptr<T>();
}
template <class T> std::shared_ptr<T> ownerOf(const Part* part) { return dynamicPointerCast<T>(part->mOwner.lock()); }
KEEP void useOwner(std::shared_ptr<Class<1>>& p, const Part* a) { p = ownerOf<Class<1>>(a); }
KEEP bool hasOwner(const Part* a) { return ownerOf<Class<1>>(a) != nullptr; }

// isAlive again with counts of its own: in these loops the actors were nearly always alive.
inline bool isStillAlive(std::shared_ptr<Object> p) { return p && !(p->mFlags & Object::cDead); }

// Calls a function of every actor in a list that is still alive (0x16feb0, 0x170330).
KEEP void wakeAll(const std::weak_ptr<Class<2>>* first, const std::weak_ptr<Class<2>>* last) {
    for (; first != last; ++first) { auto actor = first->lock(); if (isStillAlive(actor)) wake(actor.get()); }
}
KEEP void stopAll(const std::weak_ptr<Class<2>>* first, const std::weak_ptr<Class<2>>* last) {
    for (; first != last; ++first) { auto actor = first->lock(); if (isStillAlive(actor)) stop(actor.get(), true); }
}

// The cast itself as a function, for a class whose type object is set up in place (0x71100) and one with the getter called (0x55e20).
KEEP bool isThird(const std::shared_ptr<Object>& p) { return dynamicPointerCast<Class<3>>(p) != nullptr; }
KEEP void castThird(std::shared_ptr<Class<3>>& r, const std::shared_ptr<Object>& p) { r = dynamicPointerCast<Class<3>>(p); }
KEEP bool isFourth(const std::shared_ptr<Object>& p) { return dynamicPointerCast<Class<4>>(p) != nullptr; }
KEEP void castFourth(std::shared_ptr<Class<4>>& r, const std::shared_ptr<Object>& p) { r = dynamicPointerCast<Class<4>>(p); }

// Makes an object that is owned from the start (0x96bd70 with one argument, 0x1795c0 with three).
template <int N> struct Made : Object { ~Made() override; Made(Object* a); Made(Object* a, Object* b, const void* c); char _44[N - 0x44]; };
struct Setup { char _0[0x10]; int mPart; };
template <int N> std::shared_ptr<Made<N>> make(Object* a) { return std::shared_ptr<Made<N>>(new Made<N>(a)); }
template <int N> std::shared_ptr<Made<N>> make(Object* a, Object* b, const Setup& s) { return std::shared_ptr<Made<N>>(new Made<N>(a, b, &s.mPart)); }
KEEP void makeOne(std::shared_ptr<Made<0x2e0>>& r, Object* a) { r = make<0x2e0>(a); }
KEEP void makeOther(std::shared_ptr<Made<0x2e0>>& r, Object* a) { make<0x2e0>(a).swap(r); }
KEEP void makeOne(std::shared_ptr<Made<0x2a0>>& r, Object* a, Object* b, const Setup& s) { r = make<0x2a0>(a, b, s); }
KEEP void makeOther(std::shared_ptr<Made<0x2a0>>& r, Object* a, Object* b, const Setup& s) { make<0x2a0>(a, b, s).swap(r); }
}

// Matched against the game (one address of each family):
// family 0x01766d0 _ZNK3per8CallbackINS_5ClassILi1EEEE3hitENS_4PairEPNS_3HitES6_
// family 0x01768d0 _ZNK3per8CallbackINS_5ClassILi1EEEE7acceptsEPNS_3HitE
// family 0x0175bd0 _ZNK3per8CallbackINS_5ClassILi1EEEE5touchEPNS_3HitES5_
// family 0x0175e10 _ZNK3per8CallbackINS_5ClassILi1EEEE4pushEPNS_3HitES5_
// family 0x0170330 _ZN3per7stopAllEPKNSt3__18weak_ptrINS_5ClassILi2EEEEES6_
// family 0x016feb0 _ZN3per7wakeAllEPKNSt3__18weak_ptrINS_5ClassILi2EEEEES6_
// family 0x01795c0 _ZN3per4makeILi672EEENSt3__110shared_ptrINS_4MadeIXT_EEEEEP6ObjectS7_RKNS_5SetupE
// family 0x01941e0 _ZNK3per8CallbackINS_5ClassILi1EEEE3endEv
// family 0x019f720 _ZNK3per8CallbackINS_5ClassILi1EEEE3askEPNS_3HitES5_
// family 0x0209960 _ZNK3per8CallbackINS_5ClassILi1EEEE4callEPNS_3HitES5_
// family 0x0071100 _Z18dynamicPointerCastIN3per5ClassILi3EEEENSt3__110shared_ptrIT_EERKNS4_I6ObjectEE
// family 0x0055e20 _Z18dynamicPointerCastIN3per5ClassILi4EEEENSt3__110shared_ptrIT_EERKNS4_I6ObjectEE
// family 0x096bd70 _ZN3per4makeILi736EEENSt3__110shared_ptrINS_4MadeIXT_EEEEEP6Object
// family 0x0393a40 _ZNK3per8CallbackINS_5ClassILi1EEEE6ignoreEv
// family 0x00e3350 _ZNSt3__120__shared_ptr_pointerIPN3per4MadeILi672EEENS_14default_deleteIS3_EENS_9allocatorIS3_EEED0Ev
// family 0x0984340 _ZN3per7ownerOfINS_5ClassILi1EEEEENSt3__110shared_ptrIT_EEPKNS_4PartE
