// The states of a defeated enemy. All names are ours.
#include <float.h>
#include <algorithm>
#include "actor/Angles.h"
#include "enemy/EnemyParts.h"

static inline bool isInScene(std::shared_ptr<Actor> actor) { return actor && !(actor->mFlags & Actor::FLAG_REMOVED); }

static inline void removeLayers(std::shared_ptr<CharacterBody> body, unsigned layers) noexcept {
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

// 0x07d02a0 _ZN10DefeatPart4hideEv
void DefeatPart::hide() {
    if (isInScene(mNode)) mNode->setVisible(false);
    if (mFrame >= mFrames) mStates.mDone = true;
}

// 0x07d0370 _ZN10DefeatPart11updateBurstEv
void DefeatPart::updateBurst() {
    if (!mStates.mDone) {
        if (mFrame >= mFrames) {
            if (mShakes) finishShake();
            mStates.mDone = true;
        }
        return;
    }
    if (mShakes && !mShake.update()) return;
    if (_31e) return;
    mStates.change(STATE_BURST);
}

// 0x07d03f0 _ZN10DefeatPart9stopShakeEh
void DefeatPart::stopShake(unsigned char) { mShake.stop(); }

// 0x07d0420 _ZN10DefeatPart11updateShakeEv
void DefeatPart::updateShake() {
    if (!mStates.mDone) {
        if (mFrame >= mFrames) {
            if (mShakes) finishShake();
            mStates.mDone = true;
        }
        return;
    }
    if (mShake.update()) mOwner->_250 = true;
}

// 0x07d0490 _ZN10DefeatPart14stopShakeAgainEh
void DefeatPart::stopShakeAgain(unsigned char) { mShake.stop(); }

// 0x07d04b0 _ZN10DefeatPart4showEh
void DefeatPart::show(unsigned char) {
    if (isInScene(mNode)) {
        mNode->setVisible(true);
    } else {
        for (const std::unique_ptr<SwitchedOffBody>& body : mBodies) body->switchOn();
    }
    _307 = false;
    _30c = 0;
}

// 0x07d50a0 _ZN10DefeatPart7restartEv
void DefeatPart::restart() {
    if (mShake.mSwing <= FLT_MIN) return;
    mShake.stop();
    if (mShowsStun) {
        if (isInScene(mStun)) mStun->play();
    }
    int frames = mBurstFrames == 0 ? 360 : mBurstFrames;
    mFrames = frames;
    mStep = 1.0f / frames;
    mFrame = 0;
    mStates.change(1);
}

// 0x07d0e40 _ZN10DefeatPart11finishShakeEv
void DefeatPart::finishShake() {
    if (!isInScene(mStun)) return;
    stopAnimation(mStun->mAnimation);
    std::shared_ptr<Actor> parent = mStun->parent();
    if (isInScene(parent)) {
        mShake.start(parent->worldPosition());
        mStun->close();
    }
}

// 0x07d21e0 _ZNK10SetVisibleclERKNSt3__110shared_ptrI12Type_1cab398EE
void SetVisible::operator()(const std::shared_ptr<Type_1cab398>& node) const {
    if (isInScene(node)) node->setVisible(mVisible);
}

// 0x07d2df0 _ZN10DefeatPart4landEv
void DefeatPart::land() {
    if (isInScene(mBody)) {
        mWasActive = mBody->isActive();
        mBody->setActive(false);
        mBody->mSpeed = nn::util::Vector3f::ConstantZero;
        _305 = mBody->_1c4;
    }
    if (mOnLand) mOnLand();
    std::for_each(mNodes.begin(), mNodes.end(), SetVisible{false});
    if (mShowsStun) {
        if (isInScene(mStun)) {
            mStun->play();
            loopAnimation(mStun->mAnimation);
        }
    }
    mMover->_173 = false;
    _364 = false;
    _31e = false;
    mStates.change(2);
}

// 0x07d4cd0 _ZN10DefeatPart10stopMovingEv
void DefeatPart::stopMoving() {
    if (state() == 2) {
        mOwner->_250 = true;
    } else if (state() == 3) {
        if (isInScene(mBody)) {
            mBody->allow(_305);
            addLayers(mBody, 0x10);
        }
        mStates.change(1);
    }
    mMover->mSpeed = nn::util::Vector3f::ConstantZero;
}

// 0x07d4570 _ZN12StateMachineI10DefeatPartLi5EE6updateEv
// 0x07d45c0 _ZN12StateMachineI10DefeatPartLi5EE3runEv
template class StateMachine<DefeatPart, 5>;

// The bodies of a defeated enemy are out of the way until it is seen again. In the game this is a part of enter() (0x07d3260).
// NON_MATCHING 0x07d3ef0 _ZNSt3__110__function6__funcIZN10DefeatPart9switchOffEvE3$_0NS_9allocatorIS3_EEFbRKNS_10shared_ptrI13CharacterBodyEEEEclESA_: 21 words, the landing pads stand in another order
// 0x07d4230 _ZNSt3__16vectorINS_10unique_ptrI15SwitchedOffBodyNS_14default_deleteIS2_EEEENS_9allocatorIS5_EEE21__push_back_slow_pathIS5_EEvOT_
// 0x07d4390 _ZNSt3__16vectorINS_10unique_ptrI15SwitchedOffBodyNS_14default_deleteIS2_EEEENS_9allocatorIS5_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS5_RS7_EE
std::function<bool(const std::shared_ptr<CharacterBody>&)> DefeatPart::switchOff() {
    return [this](const std::shared_ptr<CharacterBody>& body) {
        if (body->isActive()) {
            mBodies.push_back(std::make_unique<SwitchedOffBody>(body, mOnTouch));
        }
        return true;
    };
}

static inline bool isAttackerInScene(std::shared_ptr<const Actor> actor) { return actor && !(actor->mFlags & Actor::FLAG_REMOVED); }
nn::util::Vector3f hitDirection();  // 0x0d56b80, a guess

// NON_MATCHING 0x07d2490 _ZN10DefeatPart6launchENSt3__110shared_ptrIK5ActorEE: 181 words, only the order of the last blocks; the counts are not found
void DefeatPart::launch(std::shared_ptr<const Actor> attacker) {
    mFlight.mValue = hitDirection().mValue * 1.25f;
    nn::util::Quaternion up = aroundAxis(nn::util::Vector3f(cross(mFlight.mValue, nn::util::Vector3f::ConstantUnitY.mValue)), radians(20.0f));
    mFlight.mValue = rotate(up.mValue, mFlight.mValue);
    if (isInScene(mBody)) {
        mBody->setActive(mWasActive);
        mBody->mSpeed = nn::util::Vector3f::ConstantZero;
        mBody->allow(false);
        removeLayers(mBody, 0x10);
    }
    std::for_each(mNodes.begin(), mNodes.end(), SetVisible{true});
    if (isAttackerInScene(attacker)) mGroundHeight = attacker->worldPosition().GetY();
    else mGroundHeight = findGroundHeight();
    if (mOnLaunch) mOnLaunch();
    mMover->_173 = true;
    mStates.change(3);
}

// Also a part of the constructor (0x07d1130) in the game.
// 0x07d2340 _ZNSt3__128__invoke_void_return_wrapperIvE6__callIJRZN10DefeatPart8launcherEvE3$_1NS_10shared_ptrIK5ActorEEEEEvDpOT_
std::function<void(std::shared_ptr<const Actor>)> DefeatPart::launcher() {
    return [this](std::shared_ptr<const Actor> attack) { launch(attack); };
}
