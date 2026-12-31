// What every enemy class does with the player it finds: the same code compiled into about 100 classes.
// build: lto
#include "actor/Enemy.h"

struct HitInfo; struct Contact; struct Reaction { unsigned char kind, value; };
struct Source { char _0[0xd]; unsigned char type; };
struct Hit { char _0[0x20]; Source* source; void* data; };

bool playerTouch(Actor*, const void*, const void*, bool);     // 0x0131c80
void playerHit(Actor*, const unsigned char*, const void*, const void*);    // 0x0131230
void playerDamage(Actor*, const void*, const Hit&);           // 0x0131560
Reaction reactionTo(unsigned char type, void* data) noexcept;          // 0x00b3d40

struct ThrowState { void start(Object*); };                    // 0x07cbdb0
struct CarryState { char _0[0x1d]; unsigned char mPhase; void drop(); };      // 0x07d50a0


namespace per {
struct Filter { bool operator()(const std::shared_ptr<struct Target>&) const { return true; } };
struct Target : Actor {};
struct Enemy : Actor {
    std::shared_ptr<Target> target() const { return findAs<Target>(*this, Filter()); }
    char _de[0xb28 - 0xde];
    ThrowState mThrow; char _b29[0xa7];
    CarryState mCarry;

    __attribute__((used)) bool isPlayerFree();
    __attribute__((used)) void onHit(const unsigned char* type, const void*, const void*);
    __attribute__((used)) Reaction reaction(const void*, const Hit&);
    __attribute__((used)) void onDamage(const void*, const Hit&);
    __attribute__((used)) bool onTouch(const void*, const void*, bool);
};

// family 0x015b910 _ZN3per5Enemy12isPlayerFreeEv
bool Enemy::isPlayerFree() {
    std::shared_ptr<Target> p = target();
    if (!isAlive(p)) return false;
    if (p->mStep == 5) return mCarry.mPhase == 3;
    return p->mStep == 0;
}
// family 0x015bab0 _ZN3per5Enemy5onHitEPKhPKvS4_
void Enemy::onHit(const unsigned char* type, const void* a, const void* b) {
    if (*type == 3) return;
    std::shared_ptr<Actor> p = findPlayer(*this);
    if (isAlive(p)) playerHit(p.get(), type, a, b);
}
// family 0x015bc90 _ZN3per5Enemy8reactionEPKvRK3Hit
Reaction Enemy::reaction(const void*, const Hit& hit) {
    std::shared_ptr<Actor> p = findPlayer(*this);
    if (!isAlive(p)) return {3, 0};
    return reactionTo(hit.source->type, hit.data);
}
// family 0x015be20 _ZN3per5Enemy8onDamageEPKvRK3Hit
void Enemy::onDamage(const void* a, const Hit& hit) {
    std::shared_ptr<Actor> p = findPlayer(*this);
    if (isAlive(p)) playerDamage(p.get(), a, hit);
}
// family 0x015bfe0 _ZN3per5Enemy7onTouchEPKvS2_b
bool Enemy::onTouch(const void* a, const void* b, bool flag) {
    std::shared_ptr<Actor> p = findPlayer(*this);
    if (isAlive(p)) {
        if (playerTouch(p.get(), a, b, flag)) return true;
        switch (p->mStep) {
        case 4: mThrow.start(this); break;
        case 5: mCarry.drop(); break;
        }
    }
    return false;
}
}
