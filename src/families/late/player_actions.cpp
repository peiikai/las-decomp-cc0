// Whether the clip of the player has come to its end. Names are guesses.
// A count row alone keeps the case of no clip apart from the other ways to say no (0x0d992a0).
#include "actor/std.h"
#define KEEP __attribute__((used))
struct Track {                                                      // one running clip
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20();
    virtual bool isBlending() const;                                // 0x28
    virtual void v30(); virtual void v38();
    virtual bool isAtEnd(bool last) const;                          // 0x40
};
struct Tracks {
    Track* first() const { return mCount > 0 ? mTracks[0] : nullptr; }
    char _000[0x1c8];
    int mCount;                                                     // 0x1c8
    Track** mTracks;                                                // 0x1d0
};
struct Queue { char _00[0x20]; int mNext; };                        // -1: nothing waits
struct Motions {
    struct Slot { char _00[0x10]; Queue* mQueue; };
    bool isBusy() const {
        if (mTracks->mCount > 0 && mTracks->mTracks[0] && mTracks->mTracks[0]->isBlending()) return true;
        return mSlot->mQueue && mSlot->mQueue->mNext != -1;
    }
    bool isAtEnd() const noexcept {
        if (isBusy()) return false;
        if (mTracks->mCount < 1) return false;
        return mTracks->mTracks[0] && mTracks->mTracks[0]->isAtEnd(true);
    }
    void* _00; Tracks* mTracks;                                     // 0x08
    char _10[0x68];
    Slot* mSlot;                                                    // 0x78
};
struct Player { char _0000[0x1568]; Motions* mMotions; };
struct Action { KEEP bool isDone(Player* p) const { return p->mMotions->isAtEnd(); } };
bool (Action::*gDone)(Player*) const = &Action::isDone;
// family 0x0d992a0 _ZNK6Action6isDoneEP6Player
