// Orders to one of an actor's animated parts, which has a number. Names are guesses.
// build: lto
#include "lib/actor.h"
#include "lib/states.h"

namespace per {
struct Player;
struct Playing {                                 // one part's animation
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
    FOUR(0) FOUR(1)
    virtual bool isPlaying(int layer) const;                             // 0x40
    virtual void setTime(float time);                                    // 0x48
    virtual void c2();
    virtual float getLength() const;                                     // 0x58
    FOUR(3) FOUR(4)
    virtual bool hasMore(Player* player) const;                          // 0xa0
};
struct Animated : Object {
    Playing* part(int i) const { return i < mPartCount ? mParts[i] : nullptr; }
    float getLength(int i) const { Playing* p = part(i); return p ? p->getLength() : 0; }
    void setTime(int i, float time) { if (Playing* p = part(i)) p->setTime(time); }
    bool isPlaying(int i) const {
        if (i < 0) return false;
        Playing* p = part(i);
        return p && p->isPlaying(0);
    }
    bool hasMore(int i, Player* player) const { return mParts[i]->hasMore(player); }
    char _44[0xa0 - 0x44];
    Playing** mParts;                                                    // 0xa0
    char _a8[0x10];
    int mPartCount;                                                      // 0xb8
};
struct Player { virtual void v0(); virtual void v1(); virtual bool isReady() const; };          // 0x10

struct EndPart {
    std::shared_ptr<Animated> mActor;
    int mPart;                                                           // 0x10
    __attribute__((used)) void operator()() const;
};
void EndPart::operator()() const {
    if (!isAlive(mActor)) return;
    int i = mPart;
    if (i < 0) return;
    Animated* actor = mActor.get();
    actor->setTime(i, actor->getLength(i));
}

struct WaitForPart {
    std::shared_ptr<Animated> mActor;
    Player* mPlayer;                                                     // 0x10
    void* _18;
    int mPart;                                                           // 0x20
    __attribute__((used)) bool operator()() const;
};
bool WaitForPart::operator()() const {
    if (!isAlive(mActor) || !mPlayer->isReady()) return true;
    if (mActor->isPlaying(mPart)) return true;
    return !mActor->hasMore(mPart, mPlayer);
}

// Three values passed on to the owner of a callback.
struct Hit; struct Place;
struct Touched : Object {
#define SLOTS(n) virtual void w##n(); virtual void x##n(); virtual void y##n(); virtual void z##n();
    SLOTS(0) SLOTS(1) SLOTS(2) SLOTS(3) SLOTS(4) virtual void w5(); virtual void x5();
    virtual void onHit(const unsigned short& kind, const Hit& hit, const Place& place);     // 0x130
};
struct HitCallback {
    std::weak_ptr<Touched> mOwner;
    __attribute__((used)) void operator()(unsigned short kind, const Hit& hit, const Place& place) const {
        auto owner = mOwner.lock();
        if (isAlive(owner)) owner->onHit(kind, hit, place);
    }
};
}
// family 0x09c2650 _ZNK3per7EndPartclEv
// family 0x09c2b00 _ZNK3per11WaitForPartclEv
// family 0x01a0290 _ZNK3per11HitCallbackclEtRKNS_3HitERKNS_5PlaceE
