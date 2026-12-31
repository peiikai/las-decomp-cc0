#pragma once
#include "enemy/EnemyParts.h"

// The reactions every enemy class has, as states of its state machine. All names are ours.

void beginReaction(Actor& actor);   // 0x07cfcf0
void endReaction(Actor& actor);     // 0x07d0120
void finishReaction(Actor& actor);  // 0x07cff10, asks for the next state

template <class Enemy>
class Reaction {
public:
    virtual ~Reaction() {}
    virtual void enter(Enemy& enemy) = 0;
    virtual void update(Enemy& enemy) = 0;
    virtual void leave(Enemy& enemy) = 0;
};

// Makes a state out of a part. The part is a base class: its table follows the one of the state in the program.
template <class Enemy, class Part>
class PartReaction : public Reaction<Enemy>, public Part {
public:
    inline ~PartReaction() override {}
    void enter(Enemy& enemy) override {
        Part::enter(enemy);
        beginReaction(enemy);
    }
    void update(Enemy& enemy) override {
        if (Part::move(enemy)) return;
        Part::finish(enemy);
        finishReaction(enemy);
    }
    void leave(Enemy& enemy) override {
        Part::leave(enemy);
        endReaction(enemy);
    }
};

// The base of the enemy classes. Type is the enemy itself.
template <class Type>
class Enemy : public Actor {
public:
    // Not complete: the original sets up all the members, inside the constructors of the enemies.
    Enemy() {}
    ~Enemy() override {}
    void setUp() override {
        mWobble.mShake.setUp(*this);
        mDefeat.mShake.setUp(*this);
    }

    // True when the enemy has no reaction left to finish.
    virtual bool isFree() const {
        auto slots = findSlots();
        if (!isInScene(slots)) return false;
        if (slots->mCount == 5) return mDefeat.mStates.current() == 3;
        return slots->mCount == 0;
    }
    virtual void beginSlot(const unsigned char& kind, void* from, void* data) {
        if (kind == HitResult::NONE) return;
        auto slots = findSlots();
        if (isInScene(slots)) slots->begin(kind, from, data);
    }
    virtual HitResult testHit(void*, const Hit& hit) {
        auto slots = findSlots();
        if (isInScene(slots)) return hitResult(hit.mAttacker->mState, hit.mAttack);
        return {HitResult::NONE, 0};
    }
    virtual void endSlot(void* from, void* data) {
        auto slots = findSlots();
        if (isInScene(slots)) slots->end(from, data);
    }
    virtual bool tryBeginSlot(void* from, void* data, bool force) {
        auto slots = findSlots();
        if (!isInScene(slots)) return false;
        if (slots->tryBegin(from, data, force)) return true;
        switch (slots->mCount) {
            case 4: mWobble.restart(*this); break;
            case 5: mDefeat.restart(); break;
        }
        return false;
    }

    std::shared_ptr<SlotSet> findSlots() {
        return findChild<SlotSet>(this, [](const std::shared_ptr<SlotSet>&) { return true; });
    }

    std::shared_ptr<const SlotSet> findSlots() const {
        return findChild<SlotSet>(this, [](const std::shared_ptr<const SlotSet>&) { return true; });
    }

    PartReaction<Type, TurnPart> mTurn;      // 0x2b0
    PartReaction<Type, BouncePart> mBounce;  // 0x400
    PartReaction<Type, ThrownPart> mThrown;  // 0x5a0
    PartReaction<Type, LaunchPart> mLaunch;  // 0x6f0
    PartReaction<Type, WalkPart> mWalk;      // 0x8a0
    PartReaction<Type, ShrinkPart> mShrink;  // 0x9f0
    PartReaction<Type, FallPart> mFall;      // 0xa20
    PartReaction<Type, WobblePart> mWobble;  // 0xb20
    PartReaction<Type, DefeatPart> mDefeat;  // 0xbc0
    PartReaction<Type, EffectPart> mEffect;  // 0xf40
    PartReaction<Type, VanishPart> mVanish;  // 0xf80
};
