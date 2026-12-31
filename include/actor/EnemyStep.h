// A step of an enemy's body, for enemy_move.cpp and enemy_move_inline.cpp. Names are guesses.
#pragma once
#include "actor/Mover.h"

// MOVE and STEP: which of the two kinds of movement the classes of a source file use, and the name of the function here.
#ifndef STEP
#define MOVE move
#define STEP step
#define BODY_SIZE 0x28c                         // where the members of the body begin, 0x1d4 with the simpler movement
#endif

namespace per { struct Enemy; }
#ifndef STEP_INLINE
// Kept as functions in the game (0x0162140 and 0x0159170; matched in families/lib).
template <> __attribute__((noinline)) inline const Type& TypeOf<per::Enemy>::get() { static TypeOf type; return type; }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Enemy>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
}}
#endif

struct Carry {                                  // see CarryWork in EnemyStates.h
    void land(unsigned char contacts, const Vector3f& position);        // 0x07d51b0
    char _0[0x1d]; unsigned char mPhase; char _1e[0x2ea]; float mHeight;
};

namespace per {
struct Enemy : Kind<Enemy, Actor> {
    char _de[0xbd0 - 0xde];
    Carry mCarry;                               // 0xbd0
};

struct Body : Mover {
    __attribute__((used)) Contacts STEP(const Vector3f& step, float a, float b);
    char _e1[BODY_SIZE - 0xe1];
    float mHeight, mDepth;                      // 0x28c, 0x290
    bool mDives, mIsFlat;                       // 0x294, 0x295
};

// Where an object is: its body's position, or the origin if it has none (0x80: the same place as Node::mFirstChild in Factory.h).
inline const Vector3f& positionOf(const Object& o) {
    const Component* body = *reinterpret_cast<const Component* const*>(reinterpret_cast<const char*>(&o) + 0x80);
    if (body) return body->position();
    return cOrigin;
}

inline void surface(Body& body, const Dive& dive, bool dives) {
    if (!dive.mIsOn || !dives) return;
    Vector3f p = body.position();
    p.mValue[1] = dive.mY;
    body.setPosition(p);
}

// One function in the classes that have a second caller, inlined into Body::step in the others (STEP_INLINE).
#ifndef STEP_INLINE
__attribute__((noinline))
#endif
static Contacts STEP(Body& body, const Vector3f& v, float a, float b, bool dives, float height, float depth, bool isFlat) {
    std::shared_ptr<MoverOwner> owner = body.owner();
    if (!owner) return body.MOVE(v, a, b);
    std::shared_ptr<Enemy> me = dynamicPointerCast<Enemy>(owner);
    if (me) {
        std::shared_ptr<Actor> player = findPlayer(*me);
        if (player && player->mStep == 5 && me->mCarry.mPhase == 3) { height = me->mCarry.mHeight; depth = 0.3f; dives = true; }
    }
    Enemy* enemy = me.get();
    const bool isEnemy = bool(me);
    Vector3f way = v;
    Dive dive;
    unsigned char found = 0;
    followPlayer(body, way, found, dives, dive, isFlat, height, depth);
    Contacts r(0);
    if (!isEnemy) {
        r = body.MOVE(way, a, b);
        surface(body, dive, dives);
    } else {
        const unsigned char playerStep = found;
        if (playerStep != 5 || enemy->mCarry.mPhase != 2) {
            r = body.MOVE(way, a, b);
            if (playerStep == 5 && enemy->mCarry.mPhase == 3) enemy->mCarry.land(r.mBits, positionOf(*owner));
            surface(body, dive, dives);
        }
    }
    return r;
}
Contacts Body::STEP(const Vector3f& v, float a, float b) { return per::STEP(*this, v, a, b, mDives, mHeight, mDepth, mIsFlat); }
}
