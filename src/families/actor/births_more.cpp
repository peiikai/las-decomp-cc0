// More actors that ask for another object while the game runs, see births.cpp. One number for each function; names are guesses.
// build: lto ../lib/types.cpp spots.cpp birth_made.cpp
#include "actor/Birth.h"
#include "actor/Matrix.h"
#include "engine/FixedString.h"
#include "util/Random.h"
#pragma GCC visibility pop
#include <functional>
#include <math.h>
#include <list>
#include <array>
#include <vector>
#pragma GCC visibility push(hidden)
#define USED __attribute__((used))
#define V(n) virtual void v##n();
namespace birth {
struct Me44 : Mother<44> {};
struct Child44 : Object { char _44[0x2d4]; std::weak_ptr<Me44> mThrower; };       // 0x318
void throw44(Child44* child, NOESCAPE const Vector3f& from, NOESCAPE const Vector3f& direction);        // 0x0cc42b0
void selfInto44(NOESCAPE std::shared_ptr<Me44>* out, Object* self, void* count);
MAKER std::shared_ptr<Me44> selfOf44(Object* self, void* count) { std::shared_ptr<Me44> made; selfInto44(&made, self, count); return made; }       // 0x0b80660
struct Mother44 : Mother<44> { USED void bearThrown(); };
// family 0x0b81150 _ZN5birth8Mother4410bearThrownEv
void Mother44::bearThrown() {
    Birth<44> birth(0x1f0, mNumber);
    birth.mOptions.mAt[0] = mId;
    auto child = childOf<Child44>(bear(mLevel.lock(), birth));
    Vector3f ahead; ahead.mValue = rotate(Mother::spot().mTurn.mValue, Vector3f(0, 0, 1).mValue);
    const Vector3f& at = Mother::spot().mAt;
    Vector3f from; from.mValue = ahead.mValue * 0.2f;
    from.mValue[1] = 0.85f;
    from = from + at;
    throw44(child.get(), from, ahead);
    const Self& me = reinterpret_cast<const Self&>(weak_from());
    child->mThrower = selfOf44(me.object, me.count);
}
}
namespace birth {
struct Limb45 : Object {}; struct Frame45;
struct Living45 : Object {};
struct Child45 : Living45 { char _44[0x3c]; std::shared_ptr<Limb45> mLimb; };              // 0x80
inline bool isAlive45(std::shared_ptr<Living45> child) { return child && (child->mFlags & Object::cDead) == 0; }
struct Mother45 : Mother<45> { char _290[0x11e8]; unsigned short mWhat; };        // 0x1478
struct Frame45 { USED void fill(Mother45* const& mother); char _0[0x10]; std::shared_ptr<Child45> mChild; };       // 0x10
void hold45(Limb45* limb, Frame45* by, int index, NOESCAPE const unsigned char& kind);         // 0x0fb83f0
// family 0x0522740 _ZN5birth7Frame454fillERKPNS_8Mother45E
void Frame45::fill(Mother45* const& mother) {
    if (!isAlive45(mChild)) {
        auto* m = mother;
        Birth<45> birth(m->mWhat, m->mNumber);
        birth.mOptions.mAt[0] = m->mId;
        mChild = childOf<Child45>(bear(m->mLevel.lock(), birth));
    }
    if (isAlive45(mChild)) {
        auto limb = mChild->mLimb;
        if (limb) hold45(limb.get(), this, 0, 7);
    }
}
}
namespace birth {
struct Text47 { char _0[0x2b8]; const char* mName; };
struct Child47 : Object {
    V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36)
    virtual void show(bool isOn) noexcept; virtual void start() noexcept; virtual void join(int what, unsigned id) noexcept; virtual void turn(const Vector3f& to) noexcept;
    char _44[0x49c]; Text47* mText; char _4e8[0x28]; Effect<47>* mEffect; char _518[0x134]; float mTime; char _650[7]; bool mIsA; bool mIsB; };
struct Hand47 { V(00) V(01) virtual const Vector3f& place(); };
struct Motion47 { V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22)
    virtual bool isOver(int layer); };
struct Steps47 { void go(int state); char _0[0x10]; };                 // 0x01e2020
struct __attribute__((visibility("hidden"))) Frame47 { static float sPerSecond; };       // 0x1cc6e80
struct Mother47 : Mother<47> { USED void throwOnce(); char _290[0xd80]; Steps47 mSteps; char _1020[0x360]; Vector3f mSpeed; char _1390[0x10]; Vector3f mWay; char _13b0[4]; bool mIsThrown; char _13b5[0x1b]; Motion47* mMotion; char _13d8[0x78]; Hand47* mHand; };
// family 0x01e4560 _ZN5birth8Mother479throwOnceEv
void Mother47::throwOnce() {
    if (!mIsThrown) {
    const Vector3f& at = mHand->place();
    const Quaternion& turn = Mother::spot().mTurn;
    Spot spot{at, turn, Vector3f::ConstantOne};
    Birth<47> birth(0x1f9, mNumber);
    birth.mSpot = spot;
    birth.mOptions.mAt[0].set(Option::cFloat, bitsOf(0.0f));
    birth.mOptions.mAt[1].set(Option::cFloat, bitsOf(0.1f));
    birth.mOptions.mAt[2].set(Option::cFloat, bitsOf(0.45f));
    birth.mOptions.mAt[3] = 0x8706389au;
    birth.mOptions.mAt[4] = 0x810634dau;
    birth.mOptions.mAt[5] = 0x24u;
    birth.mOptions.mAt[6].set(Option::cFloat, bitsOf(2.0f));
    birth.mOptions.mAt[7].set(Option::cFloat, bitsOf(0.15f));
    auto child = childOf<Child47>(bear(mLevel.lock(), birth));
    child->mText->mName = "";
    child->mTime = 5;
    child->mEffect->disable(1);
    child->mIsA = true;
    child->mIsB = true;
    child->start();
    child->turn(Vector3f(0, -1, 0));
    child->join(1, mId);
    child->show(true);
    mIsThrown = true;
    }
    float seconds = Frame47::sPerSecond;
    mSpeed.mValue = mWay.mValue * seconds;
    if (mMotion->isOver(0)) mSteps.go(0);
}
}
namespace birth {
struct Me40 : Mother<40> {}; struct Child40;
struct Hub40 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void listen(const std::function<void()>& call); };
struct Child40 : Mother<40> { void whenEnded(const std::function<void()>& call) { mHub->listen(call); } char _290[0x40]; Hub40* mHub; };                    // 0x2d0
void childInto40(NOESCAPE std::shared_ptr<Child40>* out, const std::shared_ptr<Born<40>>& born);
MAKER std::shared_ptr<Child40> childOf40(const std::shared_ptr<Born<40>>& born) { std::shared_ptr<Child40> made; childInto40(&made, born); return made; }                 // 0x0055e20
void selfInto40(NOESCAPE std::shared_ptr<Me40>* out, Object* self, void* count);
MAKER std::shared_ptr<Me40> selfOf40(Object* self, void* count) { std::shared_ptr<Me40> made; selfInto40(&made, self, count); return made; }                        // 0x0050670
struct Kept40 {                                                     // a child and what it is for
    Kept40(const std::shared_ptr<Child40>& child, int state, const int& what) : mChild(child), mState(state), mWhat(what) {}
    std::weak_ptr<Child40> mChild; int mState; int mWhat; };
struct Birth40 : Birth<40> { Birth40(unsigned short kind, int number); };
struct Mother40 : Mother<40> { USED void bearFirst(int what, unsigned char kind, int number); USED void bearSecond(int what, unsigned char kind, int number); void ended(int what); char _290[0x1b0]; std::vector<Kept40> mKept; };
// family 0x00551f0 _ZN5birth8Mother409bearFirstEihi
void Mother40::bearFirst(int what, unsigned char kind, int number) {
    Birth40 birth(0x213, mNumber);
    birth.mOptions.mAt[0] = unsigned(kind);
    birth.mOptions.mAt[1] = number;
    auto level = mLevel.lock();
    if (!level) return;
    auto child = childOf40(bear(level, birth));
    if (!child) return;
    const Self& me = reinterpret_cast<const Self&>(weak_from());
    std::weak_ptr<Me40> self = selfOf40(me.object, me.count);
    std::weak_ptr<Child40> weak = child;
    child->whenEnded([this, self, weak, what] { if (!self.expired() && !weak.expired()) ended(what); });
    mKept.emplace_back(child, 0, what);
}
// family 0x0055860 _ZN5birth8Mother4010bearSecondEihi
void Mother40::bearSecond(int what, unsigned char kind, int number) {
    Birth40 birth(0x213, mNumber);
    birth.mOptions.mAt[0] = unsigned(kind);
    birth.mOptions.mAt[1] = number;
    auto level = mLevel.lock();
    if (!level) return;
    auto child = childOf40(bear(level, birth));
    if (!child) return;
    const Self& me = reinterpret_cast<const Self&>(weak_from());
    std::weak_ptr<Me40> self = selfOf40(me.object, me.count);
    std::weak_ptr<Child40> weak = child;
    child->whenEnded([this, self, weak, what] { if (!self.expired() && !weak.expired()) ended(what); });
    mKept.emplace_back(child, 1, what);
}
}
namespace birth {
struct Body48;
void place48(Body48* body, const Spot& spot);                       // 0x0fb68e0
struct Living48 : Object {};
struct Child48 : Living48 {};
inline bool isAlive48(std::shared_ptr<Living48> child) { return child && (child->mFlags & Object::cDead) == 0; }
struct Shown48 { V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20)
    virtual void show(bool isOn); V(22) V(23) virtual void restart(); };
struct Steps48 { void go(int state); char _0[0x10]; };                 // 0x03d4430
struct Mother48 : Mother<48> {
    std::shared_ptr<Body48> body() const { return reinterpret_cast<const std::shared_ptr<Body48>&>(mBody); }
    void placeBody(const Spot& spot) { if (auto* body = reinterpret_cast<Body48*>(mBody)) place48(body, spot); }
    USED void begin(); void prepare(); void leave();
    char _290[0xdf0]; Shown48* mFirst; char _1088[8]; Shown48* mSecond; char _1098[0x28]; Steps48 mSteps; char _10d0[0x3a0]; Shown48* mMotion; char _1478[0x68]; std::shared_ptr<Child48> mChild; };
// family 0x03d37e0 _ZN5birth8Mother485beginEv
void Mother48::begin() {
    mFirst->show(true);
    mSecond->show(true);
    mMotion->restart();
    if (body()) placeBody(mSpot);
    if (!isAlive48(mChild)) {
        Birth<48> birth(0x1c0, mNumber);
        birth.mOptions.mAt[0] = mId;
        birth.mSpot = mSpot;
        mChild = childOf<Child48>(bear(mLevel.lock(), birth));
        if (!isAlive48(mChild)) { leave(); return; }                // 0x0fac040
    }
    prepare();                                                      // 0x03d4280
    mSteps.go(0);
}
}
namespace birth {
struct Living49 : Born<49> {}; struct Child49 : Living49 { char _44[0x2cd]; bool _311; };
struct Look49 { char _0[0x2b8]; const float* mStretch; };
struct Shown49 { V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) virtual void show(bool isOn); };
struct Rock49 : Living49 { char _44[0x44c]; Shown49* mShown; char _498[0x48]; Look49* mLook; char _4e8[0x150]; float mFast; char _63c[0x10]; float mHigh; char _650[7]; bool _657, _658; char _659[5]; bool _65e; };
void turnOn49(Rock49* rock, bool isOn) noexcept;                             // 0x0a8d510
extern const float kStretch49[2];                                   // 0x1701a08: 1, 1
void rockInto49(NOESCAPE std::shared_ptr<Rock49>* out, const std::shared_ptr<Born<49>>& born);
MAKER std::shared_ptr<Rock49> rockOf49(const std::shared_ptr<Born<49>>& born) { std::shared_ptr<Rock49> made; rockInto49(&made, born); return made; }      // 0x0cec570
void ended49(Born<49>& born);
void turnOn49(Child49* child, bool isOn);                           // 0x0897440
void show49(Child49* child, bool isOn);                             // 0x0897600
void speed49(Child49* child, float speed);                          // 0x08977c0
inline bool isAlive49(std::shared_ptr<Living49> child) { return child && (child->mFlags & Object::cDead) == 0; }
struct Set49 { int _0; float mWait; float mMore; float mSpeed; float mSize; };
struct Kept49 { std::weak_ptr<Born<49>> mChild; std::function<void(Born<49>&)> mThen; float mWait = 0; };       // a child, what to do later, and when
struct Kepts49 { void add(const Kept49& kept); char _0[0x30]; };    // 0x0cec780
struct Mother49 : Mother<49> { USED void bearAt(const Vector3f& at, unsigned short kind); USED void bearRock(const Vector3f& at); char _290[0x128]; Kepts49 mKept; const Set49* mSet; };
inline float between49(float low, float high) { return low + (high - low) * gRandom.nextFloat(); }
// family 0x0cee7a0 _ZN5birth8Mother496bearAtERKN2nn4util8Vector3fEt
void Mother49::bearAt(const Vector3f& at, unsigned short kind) {
    Kept49 kept;
    Birth<49> birth(kind, mNumber);
    birth.mSpot = Spot{at, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    birth.mOptions.mAt[0] = 0;
    birth.mOptions.mAt[1] = 0xd602;
    birth.mOptions.mAt[2] = 0.0f;
    birth.mOptions.mAt[3] = mSet->mSize;
    birth.mOptions.mAt[4] = 0.0f;
    auto born = bear(mLevel.lock(), birth);
    auto child = childOf<Child49>(born);
    if (isAlive49(child)) {
        turnOn49(child.get(), true);
        show49(child.get(), true);
        child->_311 = true;
        speed49(child.get(), mSet->mSpeed);
    }
    kept.mChild = born;
    kept.mWait = mSet->mWait + between49(0.0f, mSet->mMore);
    mKept.add(kept);
}
// family 0x0cebed0 _ZN5birth8Mother498bearRockERKN2nn4util8Vector3fE
void Mother49::bearRock(const Vector3f& at) {
    Kept49 kept;
    Birth<49> birth(0xfa, mNumber);
    birth.mSpot = Spot{at, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    birth.mOptions.mAt[0] = 0.1f;
    birth.mOptions.mAt[1] = 4.0f;
    birth.mOptions.mAt[2] = 0.45f;
    birth.mOptions.mAt[3] = 0x8726389au;
    birth.mOptions.mAt[4] = 0x812634dau;
    birth.mOptions.mAt[5] = 0x23u;
    birth.mOptions.mAt[6] = 2.0f;
    birth.mOptions.mAt[7] = 0.15f;
    auto child = rockOf49(bear(mLevel.lock(), birth));
    if (isAlive49(child)) {
        child->mHigh = 20.0f;
        child->mLook->mStretch = kStretch49;
        turnOn49(child.get(), true);
        child->mFast = 25.0f;
        child->_657 = child->_658 = true;
        child->_65e = true;
        child->mShown->show(true);
    }
    kept.mChild = child;
    kept.mThen = [](Born<49>& born) { ended49(born); };
    kept.mWait = 1.0f + between49(0.0f, 0.1f);
    mKept.add(kept);
}
}
namespace birth {
struct Line54 { const char* mText; unsigned mLength; TextPart text() const { return TextPart(mText, mLength); } };
inline void put(engine::FixedString<64>& to, const TextPart& text) { to.assign(text.mText, text.mLength); }            // a text of the data
struct Talk54 {                                                     // guess: what is said, from the data
    char _0[0x10]; Line54 mFirst, mThird, mFourth; int mSecondNumber, mFirstNumber; Line54 mFifth, mSecond;
};
struct Living54 : Object {};
struct Sign54 : Living54 {
    char _44[0x274]; engine::FixedString<64> mFirst, mSecond, mThird, mFourth, mFifth; int mNumber, mOther;      // 0x2b8, 0x300, 0x348, 0x390, 0x3d8
};
inline bool isAlive54(std::shared_ptr<Living54> child) { return child && (child->mFlags & Object::cDead) == 0; }
void signInto54(NOESCAPE std::shared_ptr<Sign54>* out, const std::shared_ptr<Born<54>>& born);
MAKER std::shared_ptr<Sign54> signOf54(const std::shared_ptr<Born<54>>& born) { std::shared_ptr<Sign54> made; signInto54(&made, born); return made; }     // 0x0a4dd80
struct Mother54 : Mother<54> { std::shared_ptr<Sign54> bearSign(const Talk54* talk, const Vector3f& at); char _290[0x18]; std::weak_ptr<Level<54>> mPlace; };
// family 0x0a4cc40 _ZN5birth8Mother548bearSignEPKNS_6Talk54ERKN2nn4util8Vector3fE
std::shared_ptr<Sign54> Mother54::bearSign(const Talk54* talk, const Vector3f& at) {
    auto level = mPlace.lock();
    Birth<54> birth(0x1cf, mNumber);
    birth.mSpot = Spot{at, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    auto child = signOf54(bear(level, birth));
    if (!isAlive54(child)) return nullptr;
    if (talk) {
        Sign54& sign = *child;
        put(sign.mFirst, talk->mFirst.text());
        put(sign.mSecond, talk->mSecond.text());
        put(sign.mThird, talk->mThird.text());
        put(sign.mFourth, talk->mFourth.text());
        put(sign.mFifth, talk->mFifth.text());
        sign.mNumber = talk->mFirstNumber;
        sign.mOther = talk->mSecondNumber;
    }
    return child;
}
}
namespace birth {
USED void useSign(std::shared_ptr<Sign54>& to, Mother54* mother, const Talk54* talk, const Vector3f& at) { to = mother->bearSign(talk, at); }
USED bool hasSign(Mother54* mother, const Talk54* talk, const Vector3f& at) { return mother->bearSign(talk, at) != nullptr; }
}
namespace birth {
struct Living57 : Mother<570> {}; struct Player57 : Living57 {};
struct Child57 : Object { V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38)
    virtual void shoot(const Vector3f& from, const Vector3f& to); };                                                               // 0x138
struct Mount57 { const Vector3f& place() const noexcept; char _0[0x100]; };                                                                 // 0x0fd3c10
struct Mother57 : Mother<57> { USED void shootAtPlayer(); char _290[0x1390]; Mount57 mMount; };                                    // 0x1620
}
namespace nn { namespace util { namespace detail { extern const __attribute__((visibility("default"))) struct SinCosSample { float cos, sin, cosStep, sinStep; } SinCosSampleTable[256]; } } }
namespace birth {
const float kLimit57 = 0.7372773289680481f;                         // cosine of 42.5 degrees; a whole turn is 2^32
struct Turned57 {                                                   // guess: a table entry and the part of the way to the next one
    Turned57(unsigned turn) : mIndex(turn >> 24), mPart(turn & 0xffffff) {}
    Vector3f towards() const {
        const nn::util::detail::SinCosSample& sample = nn::util::detail::SinCosSampleTable[mIndex];
        const float rest = float(mPart) * 5.960464477539063e-08f;
        float sin = sample.sin, cos = sample.cos;
        sin += sample.sinStep * rest;
        cos += sample.cosStep * rest;
        return Vector3f(sin, 0, cos);
    }
    unsigned mIndex, mPart;
};
inline Vector3f operator-(const Vector3f& a, const Vector3f& b) { Vector3f r; r.mValue = a.mValue - b.mValue; return r; }
inline bool isAlive57(std::shared_ptr<Living57> player) { return player && (player->mFlags & Object::cDead) == 0; }
// family 0x0399a30 _ZN5birth8Mother5713shootAtPlayerEv
void Mother57::shootAtPlayer() {
    Birth<57> birth(0x20a, mNumber);
    birth.mOptions.mAt[0] = mId;
    auto child = childOf<Child57>(bear(mLevel.lock(), birth));
    const Vector3f& from = mMount.place();
    std::shared_ptr<Player57> player = *(const std::shared_ptr<Player57>*)((char*)&Players::instance() + 0x4b8);
    if (isAlive57(player)) {
        Vector3f direction = player->position() - from;
        direction.mValue[1] = 0;
        direction.mValue = normalized(direction.mValue);
        if (direction.GetZ() < kLimit57) {
            Turned57 turned(0x1e38e380);
            if (position().GetX() >= player->position().GetX()) turned = Turned57(0xe1c71c80);
            direction = turned.towards();
        }
        child->shoot(from, direction);
    } else {
        child->shoot(from, Vector3f(0, 0, 1));
    }
}
}
namespace birth {
struct Text62 { char _0[0x2b8]; const char* mName; };
struct Aimed62 : Object {}; struct Target62 : Aimed62 {};
struct Body62 {
    void attach(const std::shared_ptr<Aimed62>& target, unsigned flags, const unsigned char& how);        // 0x0fb83f0
    void refreshAll();                                              // 0x0fb6b70
    char _0[0x80]; Spot mOffset;                                    // 0x080
};
struct Living62 : Object {
    std::shared_ptr<Body62> body() const { return mBody; }
    char _44[0x3c]; std::shared_ptr<Body62> mBody;                  // 0x080
};
struct Child62 : Living62 {
    void follow(const std::shared_ptr<Aimed62>& target) { if (auto body = this->body()) body->attach(target, 0, 3); }
    void setBoth(bool a, bool b) { mIsA = a; mIsB = b; }
    void setOffset(const Spot& spot) { auto body = this->body(); body->mOffset = spot; body->refreshAll(); }
    char _90[0x450]; Text62* mText;                                 // 0x4e0
    char _4e8[0x28]; Effect<62>* mEffect;                           // 0x510
    char _518[0x134]; float mTime;                                  // 0x64c
    char _650[7]; bool mIsA; bool mIsB;                             // 0x657
};
inline bool isAlive62(std::shared_ptr<Living62> child) { return child && (child->mFlags & Object::cDead) == 0; }
struct Mother62 : Mother<62> {
    USED void bearInHand();
    char _290[0x13f8]; std::shared_ptr<Target62> mTarget;           // 0x1688
    char _1698[0x1e8]; std::shared_ptr<Child62> mChild;             // 0x1880
};
// family 0x03cbc10 _ZN5birth8Mother6210bearInHandEv
void Mother62::bearInHand() {
    const Vector3f& at = Mother::position();
    const Quaternion& turn = Mother::spot().mTurn;
    Spot spot{at, turn, Vector3f::ConstantOne};
    Birth<62> birth(0x1f9, mNumber);
    birth.mSpot = spot;
    birth.mOptions.mAt[0].set(Option::cFloat, bitsOf(0.0f));
    birth.mOptions.mAt[1].set(Option::cFloat, bitsOf(0.6f));
    birth.mOptions.mAt[2].set(Option::cFloat, bitsOf(0.45f));
    birth.mOptions.mAt[3] = 0x1801u;
    birth.mOptions.mAt[4] = 0x810634dau;
    birth.mOptions.mAt[5] = 0x24u;
    birth.mOptions.mAt[6].set(Option::cFloat, bitsOf(2.0f));
    birth.mOptions.mAt[7].set(Option::cFloat, bitsOf(0.15f));
    mChild = childOf<Child62>(bear(mLevel.lock(), birth));
    if (isAlive62(mChild)) {
        mChild->mText->mName = "";
        mChild->mTime = 20.0f;
        mChild->mEffect->disable(1);
        mChild->setBoth(true, true);
    }
    mChild->follow(mTarget);
    mChild->setOffset(Body::sNowhere);
}
}
namespace birth {
struct Room61 { int mNumber; };
struct Map61 : Object { char _44[0x1ec]; const Room61* mRoom; };                                     // 0x230
struct Stage61 : Object { std::shared_ptr<Map61> map() const { return mMap; } char _44[0x5d4]; std::shared_ptr<Map61> mMap; };         // 0x618
struct Level61;
void stageInto61(NOESCAPE std::shared_ptr<Stage61>* out, Level61* level);
MAKER std::shared_ptr<Stage61> stageOf61(Level61* level) { std::shared_ptr<Stage61> made; stageInto61(&made, level); return made; }      // 0x0011b70
struct Living61 : Mother<61> {};
struct Child61 : Living61 {
    bool isOn() const { return (mFlags & 0x40000017) == 0x17; }
    void setOn() noexcept { const bool was = isOn(); mFlags |= 1; if (was != isOn()) v10(); }
    void moveTo(const Spot& spot);                                  // 0x0cfb470
    char _290[0x146e]; bool mIsKept;                                // 0x16fe
};
struct Keeper61 {
    Keeper61();                                                     // 0x0cdf1c0
    ~Keeper61();                                                    // 0x0cdf010
    void keep(const std::shared_ptr<Child61>& child);               // 0x0ce91b0
    static Keeper61& instance() { if (!sInstance) sInstance.reset(new Keeper61); return *sInstance; }
    char _0[0x18ae]; bool mIsKept;                                  // 0x18ae
    char _18af[0x19]; std::weak_ptr<Child61> mChild;                // 0x18c8
    char _18d8[0x48];
    static std::unique_ptr<Keeper61> sInstance;                     // 0x1cb9fb8
};
inline bool isAlive61(std::shared_ptr<Living61> child) { return child && (child->mFlags & Object::cDead) == 0; }
struct Mother61 : Mother<61> {
    void take(Child61& found) { found.setOn(); found.mNumber = mNumber; found.moveTo(spot()); }
    USED void callChild(const void* always);
    V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32)
};
// family 0x0cffd80 _ZN5birth8Mother619callChildEPKv
void Mother61::callChild(const void* always) {
    Keeper61& keeper = Keeper61::instance();
    std::shared_ptr<Child61> child = keeper.mChild.lock();
    const Room61* room = stageOf61(*(Level61**)((char*)&Players::instance() + 0x4a8))->map()->mRoom;
    if (always || (room && room->mNumber == mNumber)) {
        if (!isAlive61(child) && (mOptions[0].asInt() || keeper.mIsKept)) {
            Birth<61> birth(0x21d, mNumber);
            birth.mSpot = spot();
            child = childOf<Child61>(bear(Players::instance().level<61>(), birth));
            keeper.keep(child);
            if (keeper.mIsKept) child->mIsKept = true;
        }
        if (isAlive61(child)) {
            take(*child);
        }
    }
    v32();
}
}
namespace birth {
struct Room64 { int mNumber; };
struct Map64 : Object { char _44[0x1ec]; const Room64* mRoom; };                                     // 0x230
struct Stage64 : Object { std::shared_ptr<Map64> map() const { return mMap; } char _44[0x5d4]; std::shared_ptr<Map64> mMap; };         // 0x618
struct Level64;
void stageInto64(NOESCAPE std::shared_ptr<Stage64>* out, Level64* level);
MAKER std::shared_ptr<Stage64> stageOf64(Level64* level) { std::shared_ptr<Stage64> made; stageInto64(&made, level); return made; }      // 0x0011b70
struct Living64 : Mother<64> {};
struct Leader64;
struct Child64 : Living64 {
    bool isBusy() const { return mState == 15 || mState == 19; }
    void follow(const Vector3f& to, const std::shared_ptr<Leader64>& leader);                                                       // 0x0d1d160
    char _290[0xd6d]; unsigned char mState;                         // 0xffd
    char _ffe[0x705]; bool mIsKept;                                 // 0x1703
};
void selfInto64(NOESCAPE std::shared_ptr<Leader64>* out, Object* self, void* count);
MAKER std::shared_ptr<Leader64> selfOf64(Object* self, void* count) { std::shared_ptr<Leader64> made; selfInto64(&made, self, count); return made; }      // 0x0e2d250
struct Keeper64 {
    Keeper64();                                                     // 0x0cdf1c0
    ~Keeper64();                                                    // 0x0cdf010
    void keepFriend(const std::shared_ptr<Child64>& child);         // 0x0ce8b40
    static Keeper64& instance() { if (!sInstance) sInstance.reset(new Keeper64); return *sInstance; }
    char _0[0x18ab]; bool mIsAway; char _18ac; bool mIsKept;     // 0x18ab, 0x18ad
    char _18ae[0xa]; std::weak_ptr<Child64> mFriend;                // 0x18b8
    char _18c8[0x58];
    static std::unique_ptr<Keeper64> sInstance;                     // 0x1cb9fb8
};
struct Part64b { void change(unsigned char state) noexcept; };               // 0x0e2d380
inline bool isAlive64(std::shared_ptr<Living64> child) { return child && (child->mFlags & Object::cDead) == 0; }
struct Mother64 : Mother<64> {
    USED void callFriend(const void* always);
    V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32)
    char _290[0x20]; Part64b mPart; char _2b1[0x16f]; float mTime;  // 0x2b0, 0x420
};
// family 0x0e2c9f0 _ZN5birth8Mother6410callFriendEPKv
void Mother64::callFriend(const void* always) {
    Keeper64& keeper = Keeper64::instance();
    std::shared_ptr<Child64> child = keeper.mFriend.lock();
    const Room64* room = stageOf64(*(Level64**)((char*)&Players::instance() + 0x4a8))->map()->mRoom;
    if (always || (room && room->mNumber == mNumber)) {
        if (!isAlive64(child) && !keeper.mIsAway && (mOptions[0].asInt() || keeper.mIsKept)) {
            Birth<64> birth(0x21e, mNumber);
            birth.mSpot = spot();
            child = childOf<Child64>(bear(Players::instance().level<64>(), birth));
            keeper.keepFriend(child);
            if (keeper.mIsKept) child->mIsKept = true;
        }
        if (isAlive64(child) && !child->isBusy()) {
            Child64& found = *child;
            found.mNumber = mNumber;
            found.follow(position(), selfOf64(((Object* const*)this)[1], ((void* const*)this)[2]));
            mTime = 1.5f;
            mPart.change(1);
        }
    }
    v32();
}
}
