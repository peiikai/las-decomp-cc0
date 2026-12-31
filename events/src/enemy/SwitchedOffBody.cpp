// The bodies of a defeated enemy come back. Names are guesses.
#include "game/Collision.h"

static inline bool isThere(std::shared_ptr<const SceneObject> body) { return body && !(body->mFlags & SceneObject::FLAG_REMOVED); }

// 0x07d0c70 _ZN15SwitchedOffBody8switchOnEv
void SwitchedOffBody::switchOn() {
    if (!isThere(mBody)) return;
    mBody->setActive(true);
    setDefeatedLayer(mBody);
}

// 0x07d4e40 _ZN15SwitchedOffBody7restoreEv
void SwitchedOffBody::restore() {
    if (!isThere(mBody)) return;
    mBody->setActive(true);
    setLayer(mBody, mLayerBit);
    if (mListener) {
        mBody->mListeners->remove(mListener);
        mListener = 0;
    }
}
