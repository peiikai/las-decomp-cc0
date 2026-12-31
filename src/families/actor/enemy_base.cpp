// The base class of the enemies: constructor and destructor. Every enemy class has its own copy of both.
#include <stddef.h>
#include "actor/EnemyStates.h"

#define AT(m, o) static_assert(offsetof(per::Enemy, m) == o, #m)
AT(mWalk, 0x2b0); AT(mChase, 0x400); AT(mBack, 0x5a0); AT(mAttack, 0x6f0); AT(mHit, 0x8a0); AT(mPair, 0x9f0); AT(mLook, 0xa20);
AT(mThrow, 0xb20); AT(mCarry, 0xbc0); AT(mPath, 0xf40); AT(mIdle, 0xf80);

// family 0x01595d0 _ZN3per5EnemyC2ERK9CreateArg
per::Enemy::Enemy(const CreateArg& arg) : EnemyActor(arg) {}
// family 0x015a370 _ZN3per5EnemyD2Ev
per::Enemy::~Enemy() {}
