// Actors that ask for another object while the game runs, see actor/Birth.h. One number for each function; names are guesses.
// build: lto ../lib/types.cpp spots.cpp
#include "actor/Birth.h"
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
struct Mother1 : Mother<1> { USED void bearAbove(); };
// family 0x01862d0 _ZN5birth7Mother19bearAboveEv
void Mother1::bearAbove() {
    Birth<1> birth(0x1d7, mNumber);
    Vector3f at = position();
    at.mValue[1] += 2;
    birth.mSpot = Spot{at, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    auto born = bear(mLevel.lock(), birth);
}
struct Mother2 : Mother<2> { MAKER std::shared_ptr<Born<2>> bearNear(); };
// family 0x0ca9290 _ZN5birth7Mother28bearNearEv
std::shared_ptr<Born<2>> Mother2::bearNear() {
    Vector3f at = position() + Vector3f(0, 0.7f, 0.1f);
    Birth<2> birth(0x1b, mNumber);
    birth.mSpot = Spot{at, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    birth.mOptions.mAt[0] = 3;
    auto born = bear(mLevel.lock(), birth);
    if (born) return born;
    return {};
}
struct Child3 : Object {};
struct Mother3 : Mother<3> { MAKER std::shared_ptr<Child3> bearHere() noexcept; };
// family 0x05df200 _ZN5birth7Mother38bearHereEv
std::shared_ptr<Child3> Mother3::bearHere() noexcept {
    Birth<3> birth(0xb9, mNumber);
    birth.mOptions.mAt[0] = mId;
    birth.mSpot = mSpot;
    return childOf<Child3>(bear(mLevel.lock(), birth));
}
struct Child4 : Object {};
struct Mother4 : Mother<4> { MAKER std::shared_ptr<Child4> bearWith(bool a, bool b) noexcept; };
// family 0x05e9450 _ZN5birth7Mother48bearWithEbb
std::shared_ptr<Child4> Mother4::bearWith(bool a, bool b) noexcept {
    Birth<4> birth(0x1e8, mNumber);
    birth.mOptions.mAt[0] = mId;
    birth.mOptions.mAt[1] = a;
    birth.mOptions.mAt[2] = b;
    return childOf<Child4>(bear(mLevel.lock(), birth));
}
struct Child5 : Object {};
struct Mother5 : Mother<5> { USED void bearMine(); char _290[0x88]; std::shared_ptr<Child5> mChild; };
// family 0x0861720 _ZN5birth7Mother58bearMineEv
void Mother5::bearMine() {
    const auto& level = Players::instance().level<5>();
    Birth<5> birth(0x1b4, -1);
    mChild = childOf<Child5>(bear(level, birth));
}
struct Child6 : Object {};
struct Mother6 : Mother<6> { USED void bearMine(); char _290[0x98]; std::shared_ptr<Child6> mChild; };
// family 0x085edc0 _ZN5birth7Mother68bearMineEv
void Mother6::bearMine() {
    const auto& level = Players::instance().level<6>();
    Birth<6> birth(0x249, -1);
    mChild = childOf<Child6>(bear(level, birth));
}
struct Mother8 : Mother<8> { USED void bearWithGiven(); };
// family 0x0b8ef50 _ZN5birth7Mother813bearWithGivenEv
void Mother8::bearWithGiven() {
    Birth<8> birth(0x259, mNumber);
    birth.mLinks.at<8>(0) = mGiven[1];
    birth.mSpot = mSpot;
    auto born = bear(mLevel.lock(), birth);
    auto same = born;
}
struct Child9 : Object {
    V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38)
    virtual void start(const void* a, const void* b); };
struct Mother9 : Mother<9> { USED void bearAndStart(const void* a, const void* b, bool isLow) noexcept; };
// family 0x01736b0 _ZN5birth7Mother912bearAndStartEPKvS2_b
void Mother9::bearAndStart(const void* a, const void* b, bool isLow) noexcept {
    Birth<9> birth(0x1ef, mNumber);
    birth.mOptions.mAt[0] = mId;
    if (isLow) {
        birth.mOptions.mAt[1] = 1;
        birth.mOptions.mAt[2] = mSpot.mAt.mValue[1] - 0.75f;
    } else birth.mOptions.mAt[1] = 0;
    auto child = childOf<Child9>(bear(mLevel.lock(), birth));
    child->start(a, b);
}
struct Child10 : Object {};
struct Mother10 : Mother<10> { USED void bearAtBody(); char _290[0x11d8]; std::shared_ptr<Child10> mChild; };
// family 0x037e0e0 _ZN5birth8Mother1010bearAtBodyEv
void Mother10::bearAtBody() {
    Birth<10> birth(0x3a, mNumber);
    birth.mSpot = spot();
    birth.mOptions.mAt[0] = mOptions[0].asInt();
    birth.mOptions.mAt[1] = 1;
    mChild = childOf<Child10>(bear(mLevel.lock(), birth));
}
struct Child12 : Object {};
struct Mother12 : Mother<12> { USED void bearFixed(); char _290[0x118]; std::shared_ptr<Child12> mChild; };
// family 0x085e4a0 _ZN5birth8Mother129bearFixedEv
void Mother12::bearFixed() {
    Spot spot{Vector3f::ConstantZero, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    spot.mAt = Vector3f(37.5f, 3.75f, 186);
    auto level = Players::instance().level<12>();
    Birth<12> birth(0x24b, 0);
    birth.mSpot = spot;
    mChild = childOf<Child12>(bear(level, birth));
}
bool isDone(struct Done* what, long index) noexcept;                // 0x0023490
void setDone(struct Done* what, long index);                        // 0x0022df0
struct Mother13 : Mother<13> {
    USED void bearSelf(bool isQuiet, bool isSecond);
    char _290[0x2bc]; unsigned char mStep; char _54d[0x80]; bool mIsAgain; char _5ce[7]; bool mIsOnce;
};
// family 0x0ba2a70 _ZN5birth8Mother138bearSelfEbb
void Mother13::bearSelf(bool isQuiet, bool isSecond) {
    bool isMoving = mStep == 1 || mStep == 2;
    bool wasDone = isDone(mDone, 0);
    bool isAgain = (mDone && ((unsigned char*)mDone)[0x78] == 2) || mIsAgain;
    if (!isMoving && !isQuiet && isAgain) {
        Birth<13> birth(mKind, mNumber);
        birth.mOptions.mAt[0] = isSecond ? 2 : 1;
        birth.mLinks.at<13>(0) = mGiven[0];
        birth.mSpot = mSpot;
        bear(mLevel.lock(), birth);
    }
    if (!wasDone && !isAgain && mIsOnce) setDone(mDone, 0);
}
struct Living15 : Object {}; struct Child15 : Living15 {};
typedef std::shared_ptr<Child15> Child15Ptr;
void remember(std::weak_ptr<Child15>&& child);                      // 0x0d22cb0
void forgetOld() noexcept;                                            // 0x0d22d10
inline bool isAlive15(std::shared_ptr<Living15> child) { return child && (child->mFlags & Object::cDead) == 0; }
// family 0x0d228d0 _ZN5birth12bearAndCountERKNS_4SpotEiRKNSt3__110shared_ptrINS_5LevelILi15EEEEEbf
MAKER Child15Ptr bearAndCount(const Spot& spot, int number, const std::shared_ptr<Level<15>>& level, bool flag, float value) noexcept {
    Birth<15> birth(0x1cd, number);
    birth.mSpot = spot;
    birth.mOptions.mAt[0] = int(flag);
    birth.mOptions.mAt[1] = value;
    auto child = childOf<Child15>(bear(level, birth));
    if (isAlive15(child)) remember(std::weak_ptr<Child15>(child));
    forgetOld();
    return child;
}
struct Child16 : Object {};
struct Mother16 : Mother<16> { USED void bearFixed(); char _290[0x128]; std::shared_ptr<Child16> mChild; };
// family 0x085e930 _ZN5birth8Mother169bearFixedEv
void Mother16::bearFixed() {
    Spot spot{Vector3f::ConstantZero, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    spot.mAt = Vector3f(37.5f, 12.75f, 102);
    auto level = Players::instance().level<16>();
    Birth<16> birth(0x26f, 0);
    birth.mSpot = spot;
    mChild = childOf<Child16>(bear(level, birth));
}
struct Child17 : Object {};
struct Mother17 : Mother<17> { USED std::shared_ptr<Object> bearSomewhere(); bool findPlace(Vector3f* at) noexcept; };     // 0x0091470
// family 0x0090fe0 _ZN5birth8Mother1713bearSomewhereEv
std::shared_ptr<Object> Mother17::bearSomewhere() {
    Vector3f at = Vector3f::ConstantZero;
    if (!findPlace(&at)) return {};
    Spot spot{at, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    Birth<17> birth(0x12, mNumber);
    birth.mLinks.at<17>(0) = mGiven[0];
    birth.mSpot = spot;
    auto child = childOf<Child17>(bear(mLevel.lock(), birth));
    return child;
}
struct Child18 : Object {};
struct Mother18 : Mother<18> { USED std::shared_ptr<Child18> bearUpright(); };
// family 0x00938d0 _ZN5birth8Mother1811bearUprightEv
std::shared_ptr<Child18> Mother18::bearUpright() {
    Spot spot{mSpot.mAt, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    Birth<18> birth(0x19, mNumber);
    birth.mLinks.at<18>(0) = mGiven[0];
    birth.mSpot = spot;
    return childOf<Child18>(bear(mLevel.lock(), birth));
}
struct Body19 : Object {};
struct Child19 : Object { char _44[0x3c]; std::shared_ptr<Body19> mBody; };
void setShown19(Child19* child, bool isShown) noexcept;             // 0x0207dc0
void letFollow(const Child19* child, const void* owner);              // in a file of its own, see spots.cpp
struct Step19 {
    USED void start(Mother<19>* const& mother);
    char _0[0x10];
    std::shared_ptr<Child19> mChild;                                // 0x10
};
// family 0x0207940 _ZN5birth6Step195startERKPNS_6MotherILi19EEE
void Step19::start(Mother<19>* const& owner) {
    if (mChild) return;
    Mother<19>& mother = *owner;
    Birth<19> birth(0x1d6, mother.mNumber);
    birth.mOptions.mAt[0] = mother.mId;
    mChild = childOf<Child19>(bear(mother.mLevel.lock(), birth));
    if (mChild) letFollow(mChild.get(), this);
    setShown19(mChild.get(), false);
}
struct Child20 : Object {}; struct Grass20 : Owner<20> {};
struct Mother20 : Mother<20> { MAKER std::shared_ptr<Child20> makeBlade(const Spot& place, int number, const Vector3f& offset, const std::shared_ptr<Level<20>>& level, int isFront, int isRight) noexcept; };
// family 0x0ba89c0 _ZN5birth8Mother209makeBladeERKNS_4SpotEiRKN2nn4util8Vector3fERKNSt3__110shared_ptrINS_5LevelILi20EEEEEii
std::shared_ptr<Child20> Mother20::makeBlade(const Spot& place, int number, const Vector3f& offset, const std::shared_ptr<Level<20>>& level, int isFront, int isRight) noexcept {
    Birth<20> birth(0xb6, number);
    Spot spot = place;
    spot.move(offset);
    birth.mOptions.mAt[3] = isRight + isFront * 2;
    birth.setSpot(spot);
    birth.setParent(sharedFrom<Grass20>(weak_from()));
    return childOf<Child20>(bear(level, birth));
}
struct Text21 { char _0[0x2b8]; const char* mName; };
struct Child21 : Object {
    V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) virtual void start() noexcept;
    char _44[0x49c]; Text21* mText; char _4e8[0x28]; Effect<21>* mEffect; char _518[0x134]; float mTime; char _650[7]; bool mIsA; bool mIsB; };
struct Hand21 { V(00) V(01) virtual const Vector3f& place(); };
struct Mother21 : Mother<21> { MAKER std::shared_ptr<Child21> bearInHand() noexcept; char _290[0x1278]; Hand21* mHand; };
// family 0x0246d70 _ZN5birth8Mother2110bearInHandEv
std::shared_ptr<Child21> Mother21::bearInHand() noexcept {
    const Vector3f& at = mHand->place();
    const Quaternion& turn = Mother::spot().mTurn;
    Spot spot{at, turn, Vector3f::ConstantOne};
    Birth<21> birth(0x1f9, mNumber);
    birth.mSpot = spot;
    birth.mOptions.mAt[0].set(Option::cFloat, bitsOf(0.0f));
    birth.mOptions.mAt[1].set(Option::cFloat, bitsOf(0.3f));
    birth.mOptions.mAt[2].set(Option::cFloat, bitsOf(0.45f));
    birth.mOptions.mAt[3] = 0x8706389au;
    birth.mOptions.mAt[4] = 0x810634dau;
    birth.mOptions.mAt[5] = 0x24u;
    birth.mOptions.mAt[6].set(Option::cFloat, bitsOf(2.0f));
    birth.mOptions.mAt[7].set(Option::cFloat, bitsOf(0.15f));
    auto child = childOf<Child21>(bear(mLevel.lock(), birth));
    child->mText->mName = "";
    child->mTime = 5;
    child->mEffect->disable(1);
    child->mIsA = true;
    child->mIsB = true;
    child->start();
    return child;
}
struct Living22 : Object {}; struct Child22 : Living22 {};
inline bool isAlive22(std::shared_ptr<Living22> child) { return child && (child->mFlags & Object::cDead) == 0; }
struct Mother22 : Mother<22> { USED void bearHere(); char _290[0x1e0]; std::list<std::weak_ptr<Child22>> mChildren; };
// family 0x0bdf710 _ZN5birth8Mother228bearHereEv
void Mother22::bearHere() {
    Birth<22> birth(0x235, mNumber);
    Spot spot{Vector3f::ConstantZero, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    spot.mAt = position();
    birth.mSpot = spot;
    birth.mOptions.mAt[0] = int(mKind == 0x234);
    auto child = childOf<Child22>(bear(mLevel.lock(), birth));
    if (isAlive22(child)) mChildren.push_back(std::weak_ptr<Child22>(child));
}
struct Living23 : Object {}; struct Child23 : Living23 {};
inline bool isAlive23(std::shared_ptr<Living23> child) { return child && (child->mFlags & Object::cDead) == 0; }
Vector3f placeOf23(signed char index, bool isMoving, Vector3f from) noexcept;                                      // 0x0591340
struct Mother23 : Mother<23> { USED void bearSix(); char _290[0x1078]; std::shared_ptr<Child23> mChildren[6]; };
// family 0x0590cc0 _ZN5birth8Mother237bearSixEv
void Mother23::bearSix() {
    Birth<23> birth(0x18, mNumber);
    Spot spot = mSpot;
    for (int i = 0; i < 6; ++i) {
        if (isAlive23(mChildren[i])) continue;
        mChildren[i].reset();
        birth.mSpot = Spot{placeOf23(i, false, spot.mAt), spot.mTurn, spot.mSize};
        mChildren[i] = childOf<Child23>(bear(mLevel.lock(), birth));
    }
}
struct Mother24;
struct Child24 : Object { char _44[0x464]; std::weak_ptr<Mother24> mMother; void setMother(const std::weak_ptr<Mother24>& mother) noexcept; };       // in a file of its own, see spots.cpp
void prepareA(Mother24* m); void prepareB(Mother24* m);             // 0x007a290, 0x007a2c0
struct Mother24 : Mother<24> { USED void bearTwenty(); char _290[0x80]; std::vector<std::shared_ptr<Child24>> mChildren; };
// family 0x0079dc0 _ZN5birth8Mother2410bearTwentyEv
void Mother24::bearTwenty() {
    prepareA(this);
    prepareB(this);
    mChildren.reserve(20);
    Birth<24> birth(0x208, mNumber);
    for (int i = 0; i < 20; ++i) {
        auto child = childOf<Child24>(bear(mLevel.lock(), birth));
        if (child) {
            child->setMother(sharedFrom<Mother24>(weak_from()));
            mChildren.push_back(child);
        }
    }
}
struct Mother28;
struct Step28 { void go(int step) noexcept; };                      // 0x0b532d0
struct Child28 : Mother<28> {};
struct Mother28 : Mother<28> { USED void bearOnTop(); char _290[0x18]; Effect<28>* mEffect; char _2b0[0x38]; std::shared_ptr<Child28> mChild; bool mHasChild; char _2f9[7]; Step28 mStep; };
// family 0x0b53ed0 _ZN5birth8Mother289bearOnTopEv
void Mother28::bearOnTop() {
    Spot spot{mSpot.mAt + Vector3f(0, 0.125f, 0.23f), Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    Birth<28> birth(0x35, mNumber);
    birth.mLinks.at<28>(0) = mGiven[0];
    birth.mSpot = spot;
    mChild = childOf<Child28>(bear(mLevel.lock(), birth));
    mHasChild = true;
    if (mOptions[0].mKind == Option::cInt) mChild->mOptions[1] = 1;
    mChild->mOptions[2] = 0.5f;
    mEffect->disable(1);
    mStep.go(2);
}
struct Line31 { unsigned short kind() const { return mKind < 1 ? -1 : mKind; } char _0[0x14]; int mKind; };
struct Table31 : Object {};
struct Row31 { std::shared_ptr<Table31> mOwner; const Line31* mLine; };
struct Rows31 {
    static Rows31& instance() { if (!sInstance) sInstance = new Rows31(); return *sInstance; }
    void* _0[4];
    __attribute__((visibility("hidden"))) static Rows31* sInstance;             // 0x1cb2990
};
void rowInto(NOESCAPE Row31* out, Rows31* rows, unsigned char what) noexcept;
MAKER Row31 rowOf(Rows31* rows, unsigned char what) noexcept { Row31 row; rowInto(&row, rows, what); return row; }          // 0x0899bc0
inline unsigned short kindOf31(unsigned char what) { Row31 row = rowOf(&Rows31::instance(), what); return row.mLine ? row.mLine->kind() : 0xffff; }
// family 0x089d050 _ZN5birth8bearGiftERKNS_6MotherILi31EEERKN2nn4util8Vector3fES8_hi
MAKER std::shared_ptr<Born<31>> bearGift(const Mother<31>& mother, const Vector3f& at, const Vector3f& speed, unsigned char what, int count) {
    unsigned short kind = kindOf31(what);
    if (kind == 0xffff) return {};
    Birth<31> birth(kind, mother.mNumber);
    birth.mSpot = Spot{at, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    birth.mOptions.mAt[0] = count;
    birth.mOptions.mAt[1] = 0xd602;
    birth.mOptions.mAt[2] = speed.mValue[0];
    birth.mOptions.mAt[3] = speed.mValue[1];
    birth.mOptions.mAt[4] = speed.mValue[2];
    auto born = bear(mother.mLevel.lock(), birth);
    if (born) return born;
    return {};
}
struct Living32 : Object {}; struct Child32 : Living32 {};
inline bool isAlive32(std::shared_ptr<Living32> child) { return child && (child->mFlags & Object::cDead) == 0; }
struct Mother32 : Mother<32> { USED void bearHere(); char _290[0x17b8]; std::weak_ptr<Child32> mChild; };
// family 0x0734a40 _ZN5birth8Mother328bearHereEv
void Mother32::bearHere() {
    Birth<32> birth(0x25a, mNumber);
    birth.mLinks.at<32>(0) = mGiven[1];
    birth.mSpot = mSpot;
    auto child = childOf<Child32>(bear(mLevel.lock(), birth));
    if (!isAlive32(child)) return;
    mChild = child;
}
struct NameBuffer { char mText[0x18] = {}; size_t mLength = 0; };
void printInto(NameBuffer* out, NOESCAPE const Words& pattern, NOESCAPE const size_t& number);     // 0x0823800
struct Camera33 : Object {};
struct Factory33 {                                                  // ThingFactory of actor/Thing.h
    static void destroy(Factory33* f);                              // 0x0030bc0
    static Factory33& instance() {
        if (!sInstance) {
            sInstance.reset(new Factory33);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    int mCount = 0;
    static std::unique_ptr<Factory33, void (*)(Factory33*)> sInstance;            // 0x1cc6d88
};
void createInto(NOESCAPE std::shared_ptr<Camera33>* out, Factory33* f, NOESCAPE const Birth<33>* const& birth, NOESCAPE const std::shared_ptr<Level<33>>& level, NOESCAPE const Words& name, NOESCAPE const size_t& index);
MAKER std::shared_ptr<Camera33> create33(Factory33* f, NOESCAPE const Birth<33>* const& birth, NOESCAPE const std::shared_ptr<Level<33>>& level, NOESCAPE const Words& name, NOESCAPE const size_t& index) { std::shared_ptr<Camera33> made; createInto(&made, f, birth, level, name, index); return made; }       // 0x08238b0
struct Mother33;
void forgetCameras(Mother33* m);                                    // 0x081c6c0
struct Mother33 { USED void createCameras(); char _0[0x188]; std::shared_ptr<Camera33> mCameras[2]; };
// family 0x0823340 _ZN5birth8Mother3313createCamerasEv
void Mother33::createCameras() {
    auto level = Players::instance().level<33>();
    forgetCameras(this);
    for (size_t i = 0; i < 2; ++i) {
        NameBuffer name;
        printInto(&name, Words("EventCameraLocator_{0}P", 23), i + 1);
        Birth<33> birth(0xffff, -1);
        const Birth<33>* given = &birth;
        const size_t place = i;
        mCameras[place] = create33(&Factory33::instance(), given, level, Words(name.mText, name.mLength), i);
    }
}
struct Mover34 { char _0[0x58]; struct States34* mStates; };
struct States34;
void setA(States34* s, const Words& group, const Words& name);      // 0x10d4ee0
void setB(States34* s, const Words& group, const Words& name);      // 0x10d4410
inline void play34(Mover34* m, const Words& name) { if (m->mStates) { setA(m->mStates, Words("Other", 5), name); setB(m->mStates, Words("Other", 5), name); } }
struct Child34 : Object {
    V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38)
    virtual void start(const Vector3f& at, const Vector3f& way); };
const Vector3f& wayOf(const Vector3f* ways, size_t index);          // 0x03fd770
struct Mother34 : Mother<34> { USED void hit(); char _290[0x20]; unsigned mOwnId; char _2b4[0x51]; bool mIsHit; char _306[2]; Mover34* mSecond; char _310[8]; Mover34* mFirst; char _320[0x18]; bool mIsWhole; };
// family 0x0a5b350 _ZN5birth8Mother343hitEv
void Mother34::hit() {
    if (mIsWhole) play34(mFirst, Words("Hit", 3));
    else {
        Birth<34> birth(0x24a, mNumber);
        birth.mOptions.mAt[0] = mOwnId;
        static const Vector3f cWays[4] = {{0.70710677f, 0, 0.70710677f}, {0.70710677f, 0, -0.70710677f}, {-0.70710677f, 0, 0.70710677f}, {-0.70710677f, 0, -0.70710677f}};
        for (size_t i = 0; i < 4; ++i) {
            auto child = childOf<Child34>(bear(mLevel.lock(), birth));
            child->start(position(), wayOf(cWays, i));
        }
        play34(mSecond, Words("Hit", 3));
    }
    mIsHit = true;
}
struct Hub39 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual int listen(const std::function<void()>& call); };
struct Director39 {
    int listen(const std::function<void()>& call) { return mHub->listen(call); }
    Director39(); ~Director39();                                    // 0x0dee290, 0x0dee060
    static Director39& instance() { if (!sInstance) sInstance.reset(new Director39); return *sInstance; }
    unsigned char mFirst; char _1[0x17]; unsigned char mSecond; char _19[0xbf]; Hub39* mHub; char _e0[0xf0];
    static std::unique_ptr<Director39> sInstance;                   // 0x1cbb110
};
struct Model39 : Object {};
void place39(Body* body, const Spot& spot);                         // 0x0fb68e0
struct Base39 : Mother<39> {
    void placeBody(const Spot& spot) { if (mBody) place39(mBody, spot); }
    void begin() { load(); refresh(); }
    V(16) V(17) virtual void refresh(); V(19) V(20) virtual std::shared_ptr<Model39> load();
};
struct Mother39 : Base39 {
    int part() const { return mOptions[0].mKind == Option::cInt ? mOptions[0].mInt : 0; }        // which part of the pair this one is
    USED void begin(); void changed(); char _290[0x30]; int mListener; };
void open39(Mother39* m);                                           // 0x0e2a380
// family 0x0e29a60 _ZN5birth8Mother395beginEv
void Mother39::begin() {
    Base39::begin();
    placeBody(mSpot);
    auto& director = Director39::instance();
    switch (part()) {
    case 1:
        if (director.mSecond == 2) {
            Birth<39> birth(0x17c, mNumber);
            birth.mSpot = mSpot;
            bear(mLevel.lock(), birth);
        }
        break;
    case 0:
        if (director.mFirst != 2) open39(this);
        break;
    }
    mListener = director.listen([this] { changed(); });
}
struct Me42 : Mother<42> {};
struct Giver42; struct Item42;
void ownerInto42(NOESCAPE std::shared_ptr<Me42>* out, Giver42* giver);
MAKER std::shared_ptr<Me42> ownerOf42(Giver42* giver) { std::shared_ptr<Me42> made; ownerInto42(&made, giver); return made; }      // 0x0a35510
Vector3f pointOf42(Giver42* giver, size_t index);                   // 0x0a35620
unsigned char kindOf42(Item42* item);                               // 0x0a36370
struct Line42 { char _0[0x10]; int mValue; char _14[4]; };
struct File42 : Object {};
struct LineRef42 {                                                  // a line of a table and what keeps the table there
    LineRef42() : mLine(nullptr) {}
    LineRef42(std::shared_ptr<File42> file, const Line42* line) : mFile(file), mLine(line) {}
    std::shared_ptr<File42> mFile; const Line42* mLine; };
struct Reader42 {
    const void* find(Item42* id, size_t size) const;                // 0x0fa6440
    LineRef42 line(Item42* id) const { auto* line = (const Line42*)find(id, sizeof(Line42)); if (!line) return {}; return LineRef42(mFile, line); }
    char _0[0x60]; std::shared_ptr<File42> mFile; };
struct Tables42 {
    static Tables42& instance() { if (!sInstance) sInstance = new Tables42(); return *sInstance; }
    const Reader42* mFirst; void* _8[0x801];
    __attribute__((visibility("hidden"))) static Tables42* sInstance;            // 0x1cb24f0
};
struct Child42 : Mother<42> { char _290[0x28]; std::weak_ptr<Me42> mOwner; };
// family 0x0a35d30 _ZN5birth9bearFor42EPNS_7Giver42EiPNS_6Item42EiS3_
MAKER std::shared_ptr<Child42> bearFor42(Giver42* giver, int index, Item42* item, int value, Item42* id) {
    auto owner = ownerOf42(giver);
    auto line = Tables42::instance().mFirst->line(id);
    if (!line.mLine) return {};
    Vector3f at = pointOf42(giver, index);
    Birth<42> birth(0x1ce, owner->mNumber);
    birth.mSpot = Spot{at, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    birth.mOptions.mAt[0] = int(kindOf42(item));
    birth.mOptions.mAt[1] = value;
    birth.mOptions.mAt[2] = line.mLine->mValue;
    auto child = childOf<Child42>(bear(owner->mLevel.lock(), birth));
    if (!child) return {};
    child->mOwner = owner;
    return child;
}
// Not in the game: keeps the functions above from being taken into their only caller.
USED void otherUses(Mother2& m2, std::shared_ptr<Born<2>>* born, Mother3& m3, std::shared_ptr<Child3>* c3, const std::shared_ptr<Born<3>>& b3, Mother4& m4, std::shared_ptr<Child4>* c4, const std::shared_ptr<Born<4>>& b4, bool a, bool b) {
    born[0] = m2.bearNear(); born[1] = m2.bearNear();
    c3[0] = m3.bearHere(); c3[1] = m3.bearHere(); c3[2] = childOf<Child3>(b3);
    c4[0] = m4.bearWith(a, b); c4[1] = m4.bearWith(b, a); c4[2] = childOf<Child4>(b4);
}
USED void otherUses15(const Spot& s, const std::shared_ptr<Level<15>>& l, Child15Ptr* c, const std::shared_ptr<Born<15>>& b, float f) {
    c[0] = bearAndCount(s, 1, l, true, f); c[1] = bearAndCount(s, 2, l, false, f); c[2] = childOf<Child15>(b);
}
USED void otherUses20(Mother20& m, const Spot& s, const std::shared_ptr<Level<20>>& l, std::shared_ptr<Child20>* c, const Vector3f& o) {
    c[0] = m.makeBlade(s, 1, o, l, 1, 0); c[1] = m.makeBlade(s, 2, o, l, 0, 1);
}
USED void otherUses21(Mother21& m, std::shared_ptr<Child21>* c) { c[0] = m.bearInHand(); c[1] = m.bearInHand(); }
USED void otherUses24(std::shared_ptr<Mother24>* m) { m[0].reset(); m[1].reset(); m[2].reset(); }
USED void otherUses31(const Mother<31>& m, std::shared_ptr<Born<31>>* b, const Vector3f* v, unsigned char w, int c, Row31* r) { b[0] = bearGift(m, v[0], v[1], w, c); b[1] = bearGift(m, v[1], v[0], 1, 2); r[0] = rowOf(&Rows31::instance(), 3); }
USED void otherUses42(Giver42* g, Item42* t, std::shared_ptr<Child42>* c, std::shared_ptr<Me42>* m, Vector3f* v) { c[0] = bearFor42(g, 1, t, 2, t); c[1] = bearFor42(g, 3, t, 4, nullptr); m[0] = ownerOf42(g); v[0] = pointOf42(g, 5); }
struct Level43;
struct Row43 { char _0[0x10]; Vector3f mFrom; Vector3f mTo; };
struct Rows43 { V(00) V(01) V(02) V(03) V(04) virtual const Row43* find(const void* name); };
struct Stage43 : Object { char _44[0x1c4]; Rows43* mRows; };       // 0x208
void stageInto43(NOESCAPE std::shared_ptr<Stage43>* out, Level43* level);
MAKER std::shared_ptr<Stage43> stageOf43(Level43* level) { std::shared_ptr<Stage43> made; stageInto43(&made, level); return made; }      // 0x001b730
struct Line43 { float mX, mY, mZ; char _c[0x20]; unsigned short mCount; char _2e[2]; unsigned short mPlaces[1]; };
struct Place43 { float mX, mY, mZ; };
struct Tables43 { V(00) V(01) V(02) V(03) V(04) V(05) V(06) virtual const Line43* line(int index); V(08) virtual const Place43* place(int index); };
struct Way43 { const Line43* line() const { return mTables->line(mIndex); }
    const Place43* place(int i) const noexcept { int number = line()->mPlaces[i]; return mTables->place(number); }
    Vector3f at(int i) const noexcept { const Line43* first = line(); const Place43* from = place(i); return Vector3f(first->mX + from->mX, first->mY + from->mY, first->mZ + from->mZ); }
    char _0[0x18]; int mIndex; Tables43* mTables; };
inline Vector3f firstThree(const Vector3f& v) { return Vector3f(v.GetX(), v.GetY(), v.GetZ()); }
struct Child43 : Object {};
struct Mother43 : Mother<43> { USED void begin() noexcept; Way43* way(size_t i) const noexcept { return (*(const std::vector<Way43*>*)((const char*)this + 0x118)).at(i); } char _290[0x12b0]; Vector3f mFrom, mTo; char _1560[0xa0]; std::shared_ptr<Child43> mChild; Vector3f mPlace; };
// family 0x01681b0 _ZN5birth8Mother435beginEv
void Mother43::begin() noexcept {
    if (auto stage = stageOf43(*(Level43**)((char*)&Players::instance() + 0x4a8))) {
        if (stage->mRows) {
            if (const Row43* row = stage->mRows->find((char*)this + 0x260)) { mFrom = firstThree(row->mFrom); mTo = firstThree(row->mTo); }
        }
    }
    mPlace = way(1)->at(0);
    Birth<43> birth(0x1ee, mNumber);
    birth.mOptions.mAt[0] = mId;
    Spot spot{mPlace, Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    birth.mSpot = spot;
    mChild = childOf<Child43>(bear(mLevel.lock(), birth));
}
}
