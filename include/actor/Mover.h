#pragma once
// The body of an actor that walks: a component with a position in the world and a capsule that slides along walls (PhysX's
// character controller). Names are guesses; offsets are the game's.
#include "nn/Vector3f.h"
#include "actor/Enemy.h"

using nn::util::Vector3f;
extern const Vector3f cOrigin;                 // 0x1cc6e10

// What the capsule touched. Has a copy constructor of its own (as PhysX's PxFlags), so it is returned in memory.
struct Contacts {
    Contacts(unsigned char bits) : mBits(bits) {}
    Contacts(const Contacts& o) : mBits(o.mBits) {}
    unsigned char mBits;
};

// A way through water or over an edge that the step ends in.
struct Dive {
    Vector3f mFrom, mTo;
    bool mIsOn = false;                         // 0x20
    float mY = 0;                               // 0x24
};

// The type a component knows its owner as. A guess: it is not plain Object, whose weak_ptr::lock() has other profile counts
// (an owner is practically never missing there, in lockAs of families/lib the pointer sometimes is).
struct MoverOwner : Object {};
template <class T> std::shared_ptr<T> dynamicPointerCast(const std::shared_ptr<MoverOwner>& p) {
    Object* o = p.get();
    const Type& type = TypeOf<T>::get();
    if (o && o->isKindOf(type)) return std::shared_ptr<T>(p, static_cast<T*>(o));
    return std::shared_ptr<T>();
}

struct Component {
    std::shared_ptr<MoverOwner> owner() const { return mOwner.lock(); }
    const Vector3f& position() const noexcept { if (mIsMoved) const_cast<Component*>(this)->refresh(); return mPosition; }
    void refresh();                             // 0x0fb63e0
    void setPosition(const Vector3f& p);        // 0x0fb6e00

    char _0[0x48];
    std::weak_ptr<MoverOwner> mOwner;                // 0x48
    char _58[0x58];
    Vector3f mPosition;                         // 0xb0
    char _c0[0x20];
    bool mIsMoved;                              // 0xe0
};

struct Mover : Component {
    Contacts move(const Vector3f& step, float a, float b);          // 0x10b8120
    Contacts moveSimply(const Vector3f& step, float a, float b);    // 0x10b5fe0: in five classes, without the slopes of the other
};

// The player's part in a step: takes over his position while he holds the actor. 0x00dd770
void followPlayer(Mover& body, Vector3f& step, unsigned char& playerStep, bool dives, Dive& dive, bool isFlat, float height, float depth);
