// The step of enemy_move.cpp in the classes where it is part of the member function. One numbered class for each copy, so that each
// has counts of its own. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/Mover.h"

namespace per {
template <int N> struct OwnerOf : Object {};            // what the body knows its owner as: MoverOwner of actor/Mover.h
struct Carry {                                          // see actor/EnemyStep.h
    void land(unsigned char contacts, const Vector3f& position);        // 0x07d51b0
    char _0[0x1d]; unsigned char mPhase; char _1e[0x2ea]; float mHeight;
};
template <int N> struct EnemyOf : Kind<EnemyOf<N>, Actor> {
    char _de[0xbd0 - 0xde];
    Carry mCarry;                                       // 0xbd0
};
template <int N> std::shared_ptr<EnemyOf<N>> enemyFrom(const std::shared_ptr<OwnerOf<N>>& p) {
    Object* o = p.get();
    const Type& type = TypeOf<EnemyOf<N>>::get();
    if (o && o->isKindOf(type)) return std::shared_ptr<EnemyOf<N>>(p, static_cast<EnemyOf<N>*>(o));
    return std::shared_ptr<EnemyOf<N>>();
}
template <int N> struct BodyOf : Mover {
    __attribute__((used)) Contacts step(const Vector3f& step, float a, float b);
    std::shared_ptr<OwnerOf<N>> ownerOf() const { return reinterpret_cast<const std::weak_ptr<OwnerOf<N>>&>(mOwner).lock(); }
    const Vector3f& place() const noexcept { if (mIsMoved) const_cast<BodyOf*>(this)->refresh(); return mPosition; }
    char _e1[0x28c - 0xe1];
    float mHeight, mDepth;                              // 0x28c, 0x290
    bool mDives, mIsFlat;                               // 0x294, 0x295
};
template <int N> inline const Vector3f& positionOf(const Object& o) {
    const BodyOf<N>* body = *reinterpret_cast<const BodyOf<N>* const*>(reinterpret_cast<const char*>(&o) + 0x80);
    if (body) return body->place();
    return cOrigin;
}
// Two versions, as if the simple step were a function of its own: the two calls have different counts.
template <int N, bool cEnemy> inline void surface(BodyOf<N>& body, const Dive& dive, bool dives) {
    if (!dive.mIsOn || !dives) return;
    Vector3f p = body.place();
    p.mValue[1] = dive.mY;
    body.setPosition(p);
}
template <int N> inline Contacts stepOf(BodyOf<N>& body, const Vector3f& v, float a, float b, bool dives, float height, float depth, bool isFlat) {
    std::shared_ptr<OwnerOf<N>> owner = body.ownerOf();
    if (!owner) return body.move(v, a, b);
    int isEnemy = 0;                                    // an int: the game tests the whole register
    std::shared_ptr<EnemyOf<N>> me;
    if (std::shared_ptr<EnemyOf<N>> e = enemyFrom<N>(owner)) {
        me = std::move(e);
        isEnemy = 1;
        std::shared_ptr<Actor> player = findPlayer(*me);
        if (player && player->mStep == 5 && me->mCarry.mPhase == 3) { height = me->mCarry.mHeight; depth = 0.3f; dives = true; }
    }
    EnemyOf<N>* enemy = me.get();
    Vector3f way = v;
    Dive dive;
    unsigned char found = 0;
    followPlayer(body, way, found, dives, dive, isFlat, height, depth);
    Contacts r(0);
    if (!isEnemy) {
        r = body.move(way, a, b);
        surface<N, false>(body, dive, dives);
    } else {
        const unsigned char playerStep = found;
        if (playerStep != 5 || enemy->mCarry.mPhase != 2) {
            r = body.move(way, a, b);
            if (playerStep == 5 && enemy->mCarry.mPhase == 3) enemy->mCarry.land(r.mBits, positionOf<N>(*owner));
            surface<N, true>(body, dive, dives);
        }
    }
    return r;
}
template <int N> Contacts BodyOf<N>::step(const Vector3f& v, float a, float b) { return stepOf<N>(*this, v, a, b, mDives, mHeight, mDepth, mIsFlat); }
// family 0x023b8e0 _ZN3per6BodyOfILi201EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<201>;
// family 0x06fa7d0 _ZN3per6BodyOfILi202EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<202>;
// family 0x079f760 _ZN3per6BodyOfILi203EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<203>;
// family 0x07b7350 _ZN3per6BodyOfILi204EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<204>;
// family 0x09b30c0 _ZN3per6BodyOfILi205EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<205>;
// family 0x03b5510 _ZN3per6BodyOfILi206EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<206>;
// family 0x04acaa0 _ZN3per6BodyOfILi207EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<207>;
// family 0x05bceb0 _ZN3per6BodyOfILi208EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<208>;
// family 0x07929a0 _ZN3per6BodyOfILi209EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<209>;
// family 0x097e7d0 _ZN3per6BodyOfILi210EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<210>;
// family 0x049e510 _ZN3per6BodyOfILi211EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<211>;
// family 0x05aede0 _ZN3per6BodyOfILi212EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<212>;
// family 0x07c1170 _ZN3per6BodyOfILi213EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<213>;
// family 0x0248fe0 _ZN3per6BodyOfILi214EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<214>;
// family 0x0255090 _ZN3per6BodyOfILi215EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<215>;
// family 0x0540630 _ZN3per6BodyOfILi216EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<216>;
// family 0x0355070 _ZN3per6BodyOfILi217EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<217>;
// family 0x0528d90 _ZN3per6BodyOfILi218EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<218>;
// family 0x07054e0 _ZN3per6BodyOfILi219EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<219>;
// family 0x0559310 _ZN3per6BodyOfILi220EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<220>;
// family 0x036cf00 _ZN3per6BodyOfILi221EE4stepERKN2nn4util8Vector3fEff
template struct BodyOf<221>;
}
