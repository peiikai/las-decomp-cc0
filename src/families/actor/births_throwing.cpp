// An object that throws another one from its hand, see births.cpp. Names are guesses.
// build: lto ../lib/types.cpp spots.cpp
#include "actor/Birth.h"
#include "actor/Angles.h"
#define USED __attribute__((used))
#define V(n) virtual void v##n();
namespace birth {
// Matrix4x3::make with the three parts of the size read first: so in the second of the two places below.
inline Matrix4x3 make76(const Lanes& scale, const Lanes& q, const Lanes& position) {
    typedef unsigned Mask __attribute__((neon_vector_type(4)));
    const float sx = scale[0], sy = scale[1], sz = scale[2];
    const Lanes one = {1, 1, 1, 0};
    const Mask xyz = {~0u, ~0u, ~0u, 0};
    Lanes v = Lanes(Mask(q) & xyz);
    Lanes yxx = pick<1, 0, 0, 3>(v), a = yxx * yxx, zzy = pick<2, 2, 1, 3>(v), b = zzy * zzy;
    a = a + a; b = b + b;
    Lanes c = pick<1, 2, 0, 3>(v) * v;
    c = c + c;
    Lanes diagonal = one - (b + a);
    Lanes d = pick<2, 0, 1, 3>(v) * q[3];
    d = d + d;
    Lanes sum = c + d, difference = c - d;
    Lanes f = pick<0, 6, 4, 1>(sum, difference), x = pick<0, 4, 5, 3>(diagonal, f) * sx;
    Lanes e = pick<2, 5, 7, 7>(sum, difference), z = pick<4, 5, 2, 3>(diagonal, e), y = pick<6, 1, 7, 3>(diagonal, f) * sy;
    Matrix4x3 m;
    m.mRows[0] = x; m.mRows[1] = y; m.mRows[2] = z * sz; m.mRows[3] = position;
    return m;
}
struct Bone76 { Lanes mRows[3]; Vector3f mPosition; };
struct Pose76 { char _0[0x20]; Bone76* mBones; char _28[0x28]; unsigned short mCount; }; // 0x020, 0x050
struct Skeleton76 { void place(NOESCAPE const Matrix4x3& at) noexcept; char _0[0x38]; Pose76* mPose; }; // 0x112a580
struct Shape76 { char _0[0x10]; Skeleton76* mSkeleton; };
template <int N> struct Figure76 {                                    // what is drawn of a model
    void moved() noexcept;                                          // 0x10392e0
    void setSpot(const Spot& spot) { mSpot = spot; mIsPlaced = true; }
    void update() {
        mShape->mSkeleton->place(Matrix4x3::make(mSpot.mSize.mValue, mSpot.mTurn.mValue, mSpot.mAt.mValue));
        if (mIsNew || isFarFromLast()) { mLastAt = mSpot.mAt; mIsNew = false; moved(); }
        mIsTurned = false; mIsPlaced = false;
    }
    void updateLater() {                                            // the same as update() but for the maker of the matrix
        mShape->mSkeleton->place(make76(mSpot.mSize.mValue, mSpot.mTurn.mValue, mSpot.mAt.mValue));
        if (mIsNew || isFarFromLast()) { mLastAt = mSpot.mAt; mIsNew = false; moved(); }
        mIsTurned = false; mIsPlaced = false;
    }
    bool isFarFromLast() const { const Lanes way = mLastAt.mValue - mSpot.mAt.mValue; return dot(way, way) > 0.01f; }
    const Vector3f& bone(int number) const {
        const Pose76* pose;
        if (number != -1 && number < (pose = mShape->mSkeleton->mPose)->mCount) return pose->mBones[number].mPosition;
        return mSpot.mAt;
    }
    char _0[0x60];
    Shape76* mShape;                                                // 0x060
    char _68[0x18];
    Spot mSpot;                                                     // 0x080
    Vector3f mLastAt;                                               // 0x0b0
    char _c0[0x26d - 0xc0];
    bool mIsTurned, mIsPlaced;                                      // 0x26d
    char _26f[9];
    bool mIsNew;                                                    // 0x278
};
template <int N> struct Model76 : Body {
    const Vector3f& bone(int number) { refreshFigure(); return mFigure->bone(number); }
    void refreshFigure() {
        if (mHasMoved) { mFigure->setSpot(spot()); mFigure->update(); mHasMoved = false; }
        else if (mFigure->mIsTurned) mFigure->updateLater();
    }
    char _e1[0x148 - 0xe1];
    Figure76<N>* mFigure;                                              // 0x148
    char _150[0x2ec - 0x150];
    bool mHasMoved;                                                 // 0x2ec
};
struct Child76 : Object { void launch(const Vector3f& at, const Quaternion& turn); };     // 0x0cc40d0
struct Motion76 { V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22)
    virtual bool isOver(int layer); V(24) virtual float frame(); };
struct States76 { void change(int state); };                        // 0x06c74f0
struct Place76 : Object { const Vector3f& position() const noexcept { return reinterpret_cast<const Body*>(this)->position(); } };
struct Actor76 : Object { std::shared_ptr<Place76> place() const { return mPlace; } char _44[0x80 - 0x44]; std::shared_ptr<Place76> mPlace; }; // 0x080
struct Players76 { std::shared_ptr<Actor76> first() const { return mFirst; } char _0[0x4b8]; std::shared_ptr<Actor76> mFirst; };
inline bool isAlive76(std::shared_ptr<Object> p) { return p && (p->mFlags & Object::cDead) == 0; }
struct Mother76 : Mother<76> {
    USED void throwing();
    std::shared_ptr<Place76> place() const { return reinterpret_cast<const Actor76*>(this)->place(); }
    char _290[0xff0 - 0x290];
    States76 mStates;                                               // 0x0ff0
    char _ff1[0x14c0 - 0xff1];
    Model76<76>* mModel;                                            // 0x14c0
    char _14c8[8];
    Motion76* mMotion;                                              // 0x14d0
    char _14d8[0x1654 - 0x14d8];
    bool mHasThrown;                                                // 0x1654
    int mHand;                                                      // 0x1658: the bone
};
// family 0x06c92b0 _ZN5birth8Mother768throwingEv
void Mother76::throwing() {
    if (!mHasThrown && mMotion->frame() >= 12.0f) {
        Birth<76> birth(0x137, mNumber);
        birth.mOptions.mAt[0] = mId;
        auto child = childOf<Child76>(bear(mLevel.lock(), birth));
        if (isAlive76(child)) {
            const Vector3f& hand = mModel->bone(mHand);
            Vector3f at;
            at.mValue = hand.mValue;
            float height = at.GetY() + 0.0f;
            auto target = reinterpret_cast<const Players76&>(Players::instance()).first()->place();
            if (isAlive76(target)) {
                const Vector3f& his = target->position();
                const Vector3f& own = place()->position();
                if (his.GetY() - own.GetY() > 0.37f) height += 0.25f;
            }
            at.mValue[1] = height;
            child->launch(at, spot().mTurn);
        }
        mHasThrown = true;
    }
    if (mMotion->isOver(0)) mStates.change(0);
}
}
