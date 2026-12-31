// Small questions about where a thing looks: its rotation applied to the z axis. Names are guesses.
#include <math.h>
#include "actor/Matrix.h"

namespace per {
struct Rail { char _0[0x28]; int mFrom, mTo; };
struct Turner {
#define V(n) virtual void v##n();
#define ROW(h) V(h##0) V(h##1) V(h##2) V(h##3) V(h##4) V(h##5) V(h##6) V(h##7) V(h##8) V(h##9) V(h##a) V(h##b) V(h##c) V(h##d) V(h##e) V(h##f)
    ROW(0) ROW(1)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(2a)
    virtual const Lanes& rotation();                                                      // 0x158
    V(2c) V(2d) V(2e) V(2f)
    ROW(3)
    V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47) V(48)
    virtual void play(int motion, bool again, float speed);                               // 0x248
    bool looksRight();
    void startTurn();
    char _8[0x91c];
    int mFrom, mTo;                                                                       // 0x924, 0x928
    char _92c[0x14];
    int mAngle, mStep;                                                                    // 0x940, 0x944
    char _948[0x20];
    Rail* mRail;                                                                          // 0x968
    char _970[0xb9];
    bool mTurned;                                                                         // 0xa29
};
bool Turner::looksRight() { return rotate(rotation(), nn::util::Vector3f::ConstantUnitZ.mValue)[0] > 0.0f; }
void Turner::startTurn() {
    play(8, true, -1.0f);
    int from = mRail->mFrom, to = mRail->mTo;
    mTo = to;
    mFrom = from;
    Lanes ahead = rotate(rotation(), nn::util::Vector3f::ConstantUnitZ.mValue);
    mAngle = (long)(atan2f(ahead[0], ahead[2]) * 2147483648.0f / 3.14159274f);
    mStep = 0;
    mTurned = false;
}
}
// family 0x0b5bb50 _ZN3per6Turner10looksRightEv
// family 0x0b5a970 _ZN3per6Turner9startTurnEv
