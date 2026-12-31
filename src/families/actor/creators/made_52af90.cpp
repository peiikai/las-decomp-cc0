// Creates one kind of object and adds it to a world, everything in one function; see creators.cpp. Written by hand.
// Each class is known only by what its constructor sets: members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#define Object EnemyObject       // the common base class and the world, under other names: their counts are not those of the other creators
#define World EnemyWorld
#define CREATE_APART           // create() stays a function here
#include <unordered_map>
#include "actor/EnemyCreator.h"

namespace per {
// The settings of a kind; only the way it turns is read here.
struct SwordSetup { char _0[0x198]; float mTurnAngle, mTurnRate; };
extern const SwordSetup gSoldier, gMoblin, gMoriblin, gStalKnight;        // 0x16f66b8, 0x16f3d40, 0x16f415c, 0x16f6d10
// Seen by the cleanup of the constructor.
inline Turn::~Turn() {}
template <int N> inline StepsPart<N>::~StepsPart() {}
template <int N> inline NamesPart<N>::~NamesPart() {}
// A short name kept in place.
struct ShortName {
    template <int N> void set(const char (&s)[N]) { mLength = N - 1; __builtin_memcpy(mText, s, N - 1); mText[N - 1] = 0; }
    char mText[16] = {}; long mLength = 0; int mKind = 0x14140003;
};
// Looks for a target in a part of a circle around the enemy (table 0x1b693f8); as in made_51ad00.cpp.
struct Sight {
    Sight() {}
    virtual ~Sight() {}
    float m8 = 0.7f, mc = 0.7f; float m10 = 0, m14 = 0, m18 = 0; int m1c = 0x2aaaaaaa, m20 = 0x15555555, m24 = (int)0xeaaaaaab, m28 = 0; float m2c = -1.0f;
    short m30 = 0, m32 = -1; short m34 = 0x78;
};
struct Strike : BodyWork { Strike() {} ~Strike() override; bool _134 = false, _135 = false; };
template <int N> struct Gear;                                          // the parts it holds; only how often they are let go is known
struct GearSet { ~GearSet(); std::shared_ptr<Gear<100>> m[8]; };           // 0x2b5000
template <int N> struct Marked { char _0[0x50]; std::function<void(Gear<N>*)> mCall; };
struct Calls { std::vector<Marked<301>> m0; std::vector<Marked<302>> m18; std::unordered_map<long, std::weak_ptr<Gear<201>>> m30; };
struct Tally { int mCount = 0; std::weak_ptr<Gear<200>> mOwner; };
extern const std::function<void(Gear<300>*)> gOnSwing;                  // 0x1caffb0

struct Enemy_52af90 : EnemyWith<0x10, 0x103> {                 // size 0x1a90
    Enemy_52af90(const LevelArg& arg) : EnemyWith<0x10, 0x103>(arg) {
        switch (mKind) {
        case 0x35: mSettings = &gSoldier; mSword.set("SoldierSword"); break;
        case 0x13: mSettings = &gMoblin; mSword.set("MoblinSword"); break;
        case 0x08: mSettings = &gMoriblin; mSword.set("MoriblinSword"); break;
        case 0x2f: mSettings = &gStalKnight; mSword.set("StalKnightSword"); break;
        default: break;
        }
        m14e0.mAngle = (int)mSettings->mTurnAngle; m14e0.mRate = mSettings->mTurnRate; m14e0.mIsOn = true;
    }
    ~Enemy_52af90() override;
    StepsPart<20> mff0; const SwordSetup* mSettings = nullptr; float m14b8 = -1.0f; short m14bc = 0, m14be = -1; ShortName mSword;
    Turn m14e0{0x38e38e3, 1.0f, false}; Strike m1520; char _1660[0x10]; float m1670 = 0.2f; char _1674[0x1c];
    Sight m1690; char _16c8[0x88]; int m1750 = 0; char _1754[0xc];
    std::shared_ptr<Gear<0>> m1760; std::shared_ptr<Gear<1>> m1770; std::shared_ptr<Gear<2>> m1780; std::shared_ptr<Gear<3>> m1790;
    std::shared_ptr<Gear<4>> m17a0; std::shared_ptr<Gear<5>> m17b0; std::shared_ptr<Gear<6>> m17c0; std::shared_ptr<Gear<7>> m17d0; std::shared_ptr<Gear<8>> m17e0;
    GearSet m17f0; std::shared_ptr<Gear<9>> m1870; std::shared_ptr<Gear<10>> m1880; std::shared_ptr<Gear<11>> m1890; std::shared_ptr<Gear<12>> m18a0;
    long m18b0 = 0, m18b8 = 0, m18c0 = 0, m18c8 = 0, m18d0 = 0; std::shared_ptr<Gear<13>> m18d8; char _18e8[8];
    std::function<void(Gear<300>*)> m18f0; Calls m1920;
    Tally m1978, m1990; std::vector<std::weak_ptr<Gear<202>>> m19a8; int m19c0 = 0; char _19c4[0xc];
    std::function<void(Gear<300>*)> m19d0 = gOnSwing; bool m1a00 = false; char _1a01[0xf];
    std::function<void(Gear<303>*)> m1a10; long m1a40[7] = {}; int m1a78 = 0; int _1a7c; int m1a80 = 0;
};
static_assert(sizeof(Enemy_52af90) == 0x1a90, "");
}

template std::shared_ptr<Object> createOnly<per::Enemy_52af90>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0043a60 _Z10createOnlyIN3per12Enemy_52af90EENSt3__110shared_ptrI11EnemyObjectEERKNS3_I10EnemyWorldEEPKNS0_5ParamE
// family 0x052af90 _ZN7FactoryIN3per12Enemy_52af90EE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI10EnemyWorldEERK4Name
