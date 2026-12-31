// Movement of an enemy that was hit. Names are ours.
#include "enemy/EnemyParts.h"
#include <algorithm>

bool countItem(int item, int count, int index) noexcept;  // 0x08d1a30, placeholder name
struct PlayerState {
    char _00[0x9c];
    unsigned char mFlags;  // 0x9c
};
extern PlayerState* gPlayerState;  // 0x1cc1368, a guess

// The enemy flies further when the hit is strong.
struct Strength {
    float mPower;
    signed char mSteps;

    void get(float& power, signed char& steps) const {
        power = mPower;
        steps = mSteps;
    }
};

extern const Strength cKnockback[5];  // 0x16f8eb0: {0.13f, 15}, {0.215f, 15}, {0.3f, 15}, {0.065f, 15}, {0.58f, 15}
extern const Strength cLaunch[5];     // 0x16f8ed8: {0.23f, 4}, {0.28f, 4}, {0.42f, 4}, {0.1f, 4}, {0.58f, 4}

// 0x07c6570 _ZN8TurnPart5enterER5Actor
void TurnPart::enter(Actor& actor) {
    updateSenses();
    bool done = turnToTarget(actor);
    isInScene(mSlots);
    setMotion(3, done, false);
    KnockbackPart::enter(actor);
}

// 0x07c8950 _ZN8WalkPart5enterER5Actor
void WalkPart::enter(Actor& actor) {
    updateSenses();
    bool done = walk(actor, false);
    isInScene(mSlots);
    setMotion(3, done, mBlend);
    mBlend = false;
    KnockbackPart::enter(actor);
}

// NON_MATCHING 0x07cfb70 _ZN13KnockbackPart13beginNextSlotEv: 43 words
bool KnockbackPart::beginNextSlot() {
    if (!isInScene(mSlots)) return false;
    if (mSlots->mCurrent == 4 || mSlots->mCurrent == 5) return false;
    mSlots->select(mSlots->mCount);
    SlotSet* set = mSlots.get();
    unsigned slot = set->mCurrent;
    if (set->mCount >= slot || set->mClosed.test(slot) || set->mIds[slot] == SlotSet::NONE) return false;
    for (unsigned long i = 11; i > slot; --i) {
        if (set->mUsed.test(i)) return false;
    }
    set->mUsed.set(slot);
    mSlots->mCounter.start(0.1f, 10);
    return true;
}

// 0x07ce140 _ZN13KnockbackPart11isStrongHitEv
bool KnockbackPart::isStrongHit() noexcept {
    if (!countItem(0x70, 1, -1) && !(gPlayerState->mFlags & 0x40)) return false;
    if (!isInScene(mSlots)) return false;
    if (mSlots->isGuarded()) return false;
    SlotSet* set = mSlots.get();
    if (!set->mHits) return false;
    // The kinds as a set of bits. A switch or a chain of comparisons compares with 15 instead of 14.
    enum { FIRST = Hit::SWORD, LAST = Hit::SHOT };
    enum { STRONG = 1 | 1 << (Hit::SPIN - FIRST) | 1 << (Hit::DASH - FIRST) | 1 << (Hit::THROW - FIRST) | 1 << (LAST - FIRST) };
    unsigned kind = set->mHits->at(set->mLastHit).mHit.mAttacker->mState - FIRST;
    if (kind > LAST - FIRST) return false;
    return STRONG >> kind & 1;
}

// 0x07ce390 _ZN13KnockbackPart4walkER5Actorb
bool KnockbackPart::walk(Actor& actor, bool kind) noexcept {
    if (!isInScene(mSlots)) return false;
    SlotSet* set = mSlots.get();
    if (const std::array<HitRecord, 8>* hits = set->mHits) {
        const Hit& hit = hits->at(set->mLastHit).mHit;
        int hitKind = set->hitKind();
        return walk(actor.mTransform.get(), hits, &hit, hitKind, kind, false);
    }
    int hitKind = set->hitKind();
    return walk(actor.mTransform.get(), nullptr, nullptr, hitKind, kind, false);
}

// 0x07cef40 _ZN13KnockbackPart12turnToTargetER5Actor
bool KnockbackPart::turnToTarget(Actor& actor) noexcept {
    if (!isInScene(mSlots)) return false;
    SlotSet* set = mSlots.get();
    const std::array<HitRecord, 8>* hits = set->mHits;
    const Hit* hit = hits ? &hits->at(set->mLastHit).mHit : nullptr;
    int hitKind = set->hitKind();
    return walk(actor.mTransform.get(), hits, hit, hitKind, mSlots->mTurns, true);
}

static inline bool isMoving(const std::shared_ptr<SlotSet>& slots) {
    if (!isInScene(slots)) return false;
    return slots->mCurrent != 4 && slots->mCurrent != 5;
}

// NON_MATCHING 0x07c72c0 _ZN10ThrownPart5enterER5Actor: 65 words
void ThrownPart::enter(Actor& actor) {
    updateSenses();
    bool done = walk(actor, true);
    isInScene(mSlots);
    if (isMoving(mSlots)) setMotion(3, done, false);
    KnockbackPart::enter(actor);
}

// 0x07ce2b0 _ZN13KnockbackPart11setStrengthERfR11StepCounterh
void KnockbackPart::setStrength(float& power, StepCounter& counter, unsigned char kind) {
    signed char steps;
    bool strong = isStrongHit();
    if (kind != 0 && strong) {
        cKnockback[4].get(power, steps);
    } else {
        switch (kind) {
        case 1: cKnockback[0].get(power, steps); break;
        case 2: cKnockback[1].get(power, steps); break;
        case 3: cKnockback[3].get(power, steps); break;
        case 4: cKnockback[2].get(power, steps); break;
        default: power = 0.0f; steps = 0; break;
        }
    }
    counter.mLimit = steps;
    counter.mInterval = steps ? 1.0f / steps : 0.0f;
    counter.mCount = 0;
}

// 0x07c8750 _ZN10LaunchPart11setStrengthERfR11StepCounterh
void LaunchPart::setStrength(float& power, StepCounter& counter, unsigned char kind) {
    signed char steps;
    bool strong = isStrongHit();
    if (kind != 0 && strong) {
        cLaunch[4].get(power, steps);
    } else {
        switch (kind) {
        case 1: cLaunch[0].get(power, steps); break;
        case 2: cLaunch[1].get(power, steps); break;
        case 3: cLaunch[3].get(power, steps); break;
        case 4: cLaunch[2].get(power, steps); break;
        default: power = 0.0f; steps = 0; break;
        }
    }
    counter.mLimit = steps;
    counter.mInterval = steps ? 1.0f / steps : 0.0f;
    counter.mCount = 0;
}

// Defined in the header.
// 0x07c8a00 _ZN8WalkPart4moveER5Actor
// 0x07c7420 _ZN10ThrownPart4moveER5Actor

static inline bool touchesLayers(std::shared_ptr<Type_1cab4a0> body, unsigned layers) noexcept {
    return body && body->countShapes() && (body->getShape(0)->mask() & layers) != 0;
}

static inline void removeLayers(std::shared_ptr<Type_1cab4a0> body, unsigned layers) noexcept {
    if (!body || !body->countShapes()) return;
    {
        CollisionFilter filter = body->filter(0);
        filter.removeMask(layers);
        body->setFilter(0, filter);
    }
    for (unsigned i = 1; i < body->countShapes(); ++i) {
        CollisionFilter filter = body->filter(i);
        filter.removeMask(layers);
        body->setFilter(i, filter);
    }
}

// The three parts of enter(). In the game the linker put them into it, and the slow path of push_back() into the first function.
// NON_MATCHING 0x07cdc50 _ZNSt3__110__function6__funcIZN13KnockbackPart15switchOffBodiesER5ActorE3$_0NS_9allocatorIS5_EEFbRKNS_10shared_ptrI12Type_1cab388EEEEclESC_: the slow path is a call here
void KnockbackPart::switchOffBodies(Actor& actor) {
    visitChildren<Type_1cab388>(&actor, [this](const std::shared_ptr<Type_1cab388>& body) {
        if (body->isActive()) {
            body->setActive(false);
            mHitBodies.push_back(body);
        }
        return true;
    });
}

// 0x07cd560 _ZNSt3__110__function6__funcIZN13KnockbackPart9hideNodesER5ActorE3$_1NS_9allocatorIS5_EEFbRKNS_10shared_ptrI12Type_1cab398EEEEclESC_
// 0x07cd600 _ZNSt3__16vectorINS_10shared_ptrI12Type_1cab398EENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
void KnockbackPart::hideNodes(Actor& actor) {
    visitChildren<Type_1cab398>(&actor, [this](const std::shared_ptr<Type_1cab398>& node) {
        if (node->isVisible()) {
            node->setVisible(false);
            mNodes.push_back(node);
        }
        return true;
    });
}

// 0x07ccb30 _ZNSt3__110__function6__funcIZN13KnockbackPart13untouchBodiesER5ActorE3$_2NS_9allocatorIS5_EEFbRKNS_10shared_ptrI12Type_1cab4a0EEEEclESC_
// 0x07c9e90 _ZNSt3__16vectorINS_10shared_ptrI12Type_1cab4a0EENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
void KnockbackPart::untouchBodies(Actor& actor) {
    mBodies.clear();
    visitChildren<Type_1cab4a0>(&actor, [this](const std::shared_ptr<Type_1cab4a0>& body) {
        if (touchesLayers(body, 0x10)) {
            removeLayers(body, 0x10);
            mBodies.push_back(body);
        }
        return true;
    });
}

// NON_MATCHING 0x07cc330 _ZN13KnockbackPart5enterER5Actor: the three functions above are inlined there
void KnockbackPart::enter(Actor& actor) {
    if (!mKnowsHit) updateSenses();
    if (mHides & 1) switchOffBodies(actor);
    if (mHides & 2) hideNodes(actor);
    untouchBodies(actor);
    mCounter.start(mSteps);
    _121 = false;
    if (isOnFloor() && _18 == _28 && mUpright == 1) turnUpright(mTurn, *reinterpret_cast<Turnable**>(reinterpret_cast<char*>(&actor) + 0x80));
    _d0();
}

// NON_MATCHING 0x07cdea0 _ZN13KnockbackPart5leaveER5Actor: the loop that empties mBodies stands before the visit in the game, else equal
void KnockbackPart::leave(Actor&) {
    std::for_each(mHitBodies.begin(), mHitBodies.end(), [](const std::shared_ptr<Type_1cab388>& body) { body->setActive(true); });
    mHitBodies.clear();
    std::for_each(mNodes.begin(), mNodes.end(), [](const std::shared_ptr<Type_1cab398>& node) { node->setVisible(true); });
    mNodes.clear();
    std::for_each(mBodies.begin(), mBodies.end(), [](const std::shared_ptr<Type_1cab4a0>& body) { addLayers(body, 0x10); });
    mBodies.clear();
    mKnowsHit = false;
    if (isInScene(mSlots)) mSlots->mSpeed = nn::util::Vector3f::ConstantZero;
}
