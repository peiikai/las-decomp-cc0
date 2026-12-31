// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by hand.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#define Object EnemyObject       // the common base class and the world, under other names: their counts are not those of the other creators
#define World EnemyWorld
#define CREATE_APART           // create() stays a function here
#include "actor/EnemyCreator.h"

namespace per {
// The settings of a kind; only the way it turns is read here.
struct Setup { char _0[0xf0]; float mTurnAngle, mTurnRate; };
extern const Setup gSettings9, gSettings14, gSettings2e, gSettings36;     // 0x16f3ffc, 0x16f3be0, 0x16f6bb0, 0x16f6558
// Looks for a target in a part of a circle around the enemy (table 0x1b693f8).
struct Sight {
    Sight() {}
    virtual ~Sight();
    float m8 = 0.7f, mc = 0.7f; long m10 = 0; int m18 = 0, m1c = 0x2aaaaaaa, m20 = 0x15555555, m24 = (int)0xeaaaaaab, m28 = 0; float m2c = -1.0f;
    short m30 = 0, m32 = -1; unsigned char m34 = 0x78; bool m35 = false;
};
// The place a moved shape touches, and a query that keeps it (tables 0x1c50da8 and 0x1c50d88). The layout is that of PhysX's sweep buffer.
struct Touch { long mActor = 0, mShape = 0; int mFace = -1; short mFlags = 0; float mAt[3] = {}, mNormal[3] = {}; float mDistance = __FLT_MAX__; };
struct TouchList { TouchList() {} virtual ~TouchList(); Touch mBlock; bool mHasBlock = false; Touch* mTouches = nullptr; int mMax = 0, mCount = 0; };
struct TouchBuffer : TouchList { TouchBuffer() {} ~TouchBuffer() override; };
struct Query { Query() {} virtual ~Query(); char _8[0x28]; std::shared_ptr<Thing> mShape; bool mIsOn = false; };
struct Sweep : Query { Sweep() { mTouch = &mBuffer.mBlock; } ~Sweep() override; Touch* mTouch; TouchBuffer mBuffer; TouchBuffer* mResult = &mBuffer; };
struct Key { long m0 = 0, m8 = 0; };
struct Curve { Curve() { m10 = Key(); m24 = 0; m28 = 1.0f; } virtual ~Curve(); long m8 = 0; Key m10; float m20 = 1.0f, m24, m28; };       // table 0x1b94ab0

struct Enemy_51ad00 : EnemyWith<0x10, 0x103> {                 // size 0x18c0
    Enemy_51ad00(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {
        switch (mKind) {
        case 0x09: set(&gSettings9, 0x1d5); break;
        case 0x14: set(&gSettings14, 0x18d); break;
        case 0x2e: set(&gSettings2e, 0x1dd); break;
        case 0x36: set(&gSettings36, 0x1b0); break;
        default: break;
        }
        m1490.mAngle = (int)mSettings->mTurnAngle; m1490.mRate = mSettings->mTurnRate; m1490.mIsOn = true;
    }
    ~Enemy_51ad00() override;
    void set(const Setup* settings, short id) { mSettings = settings; m1478 = id; }
    StepsPart<19> mff0; const Setup* mSettings = nullptr; short m1478 = -1; int m147c = (int)0xbf800000; short m1480 = 0, m1482 = -1;
    Turn m1490{0x38e38e3, 1.0f, false}; float m14d0 = 0.2f; int m14d4 = 0, m14d8 = 0; nn::util::Vector3f m14e0 = nn::util::Vector3f::ConstantZero;
    Sight m14f0; char _1528[0x88]; int m15b0 = 0; char _15b4[0xc]; long m15c0[2] = {}; char _15d0[0x10]; char m15e0 = 0; char _15e1[0xf];
    Sweep m15f0; ListPart m16a0; long m16c0[4] = {}; char _16e0[0x10]; Curve m16f0;
    std::function<void(Thing*)> mOnTouch = [](Thing*) {}; int m1750 = 0; char _1754[0xc]; long m1760[0x2c] = {};
};
static_assert(sizeof(Enemy_51ad00) == 0x18c0, "");
}

template std::shared_ptr<Object> createOnly<per::Enemy_51ad00>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0043a60 _Z10createOnlyIN3per12Enemy_51ad00EENSt3__110shared_ptrI11EnemyObjectEERKNS3_I10EnemyWorldEEPKNS0_5ParamE
// family 0x051ad00 _ZN7FactoryIN3per12Enemy_51ad00EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI10EnemyWorldEERK4Name
