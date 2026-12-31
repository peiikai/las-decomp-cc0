// The controller of the player. In a source of its own: these functions are put into their users at link time.
#include "actor/std.h"
#include "ui/Pad.h"
bool Pad::pressed(unsigned mask) const {
    if (!mIsLocked && mSource) {
        const Buttons& b = mSource->buttons();
        return (b.mNow & ~b.mBefore & mask) != 0;
    }
    return false;
}
bool Pad::held(unsigned mask) const {
    if (!mIsLocked && mSource && (mSource->buttons().mNow & mask)) return true;
    return false;
}
bool Pad::repeats(int a) const { if (!mIsLocked && mSource && mRepeaters[a].mIsOn) return true; return false; }
bool Pad::left() const { if (!mIsLocked && mSource && (mRepeaters[6].mIsOn || mRepeaters[12].mIsOn)) return true; return false; }
bool Pad::right() const { if (!mIsLocked && mSource && (mRepeaters[4].mIsOn || mRepeaters[13].mIsOn)) return true; return false; }
bool Pad::up() const { if (!mIsLocked && mSource && (mRepeaters[7].mIsOn || mRepeaters[15].mIsOn)) return true; return false; }
bool Pad::down() const { if (!mIsLocked && mSource && (mRepeaters[5].mIsOn || mRepeaters[14].mIsOn)) return true; return false; }
namespace ui { std::shared_ptr<Pads> pads() { return PlayerManager::instance().mPads; } }
