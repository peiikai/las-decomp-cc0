// What touches what: the filters that the physics library calls, and bodies that are switched off. Names are guesses.
#include "game/Collision.h"

namespace {
enum { KEEP = 0, SUPPRESS = 2 };
enum : unsigned { KINEMATIC = 0x10, TRIGGER = 0x20 };
}  // namespace

// 0x0829920 _Z10filterPairj15CollisionFilterjS_R9PairFlagsPKvj
FilterFlags filterPair(unsigned attributesA, CollisionFilter a, unsigned attributesB, CollisionFilter b, PairFlags& pair, const void*, unsigned) {
    if (a.mKind == CollisionFilter::NOTHING || b.mKind == CollisionFilter::NOTHING) return SUPPRESS;
    if (!a.touches(b)) return SUPPRESS;
    if (!b.touches(a)) return SUPPRESS;
    if (a.mGroup != 0 && a.mGroup == b.mGroup) return SUPPRESS;
    if ((attributesA | attributesB) & TRIGGER) {
        pair = 0x414;
        return KEEP;
    }
    if (attributesA & attributesB & KINEMATIC) {
        pair = 0x61c;
        return KEEP;
    }
    pair = 0x61d;
    return KEEP;
}

// 0x08299d0 _Z16filterTouchPairsj15CollisionFilterjS_R9PairFlagsPKvj
FilterFlags filterTouchPairs(unsigned, CollisionFilter a, unsigned, CollisionFilter b, PairFlags& pair, const void*, unsigned) {
    if (a.mKind == CollisionFilter::NOTHING || b.mKind == CollisionFilter::NOTHING) return SUPPRESS;
    if (!a.touches(b)) return SUPPRESS;
    if (!b.touches(a)) return SUPPRESS;
    if (a.mGroup != 0 && a.mGroup == b.mGroup) return SUPPRESS;
    pair = 0x61c;
    return KEEP;
}

static inline bool canTouch(const CollisionFilter& a, const CollisionFilter& b) {
    if (a.mKind == CollisionFilter::NOTHING || b.mKind == CollisionFilter::NOTHING) return false;
    if (!a.touches(b) || !b.touches(a)) return false;
    if (a.mGroup != 0 && a.mGroup == b.mGroup) return false;
    return true;
}

// 0x0829a60 _ZN11QueryFilter9preFilterERK15CollisionFilterPK12PhysicsShapePKvRt
int QueryFilter::preFilter(const CollisionFilter& filter, const PhysicsShape* shape, const void*, unsigned short&) {
    CollisionFilter other = shape->getFilter();
    if (!canTouch(filter, other)) return 0;
    return 1;
}

static inline bool isApart(const CollisionFilter& a, const CollisionFilter& b) {
    if (a.mKind == CollisionFilter::NOTHING || b.mKind == CollisionFilter::NOTHING) return true;
    if (!a.touches(b) || !b.touches(a)) return true;
    return a.mGroup != 0 && a.mGroup == b.mGroup;
}

// 0x0829b00 _ZN16ControllerFilter6filterERK10ControllerS2_
bool ControllerFilter::filter(const Controller& a, const Controller& b) {
    CollisionFilter first = a.mBody->mData->mShape->getFilter();
    CollisionFilter second = b.mBody->mData->mShape->getFilter();
    if (isApart(first, second)) return false;
    return true;
}

// 0x07d40f0 _ZN15SwitchedOffBodyC1ERKNSt3__110shared_ptrI13CharacterBodyEENS0_8functionIFvRK5TouchEEE
SwitchedOffBody::SwitchedOffBody(const std::shared_ptr<CharacterBody>& body, TouchFunction onTouch) : mBody(body), mListener(0) {
    body->setActive(false);
    mListener = mBody->mListeners->add(onTouch);
    mLayerBit = layerBit(body);
}
