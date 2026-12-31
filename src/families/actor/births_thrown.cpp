// Two objects that throw another one from a bone of their model, see births.cpp. Names are guesses.
// build: lto ../lib/types.cpp spots.cpp
#include "actor/Birth.h"
#include "actor/Angles.h"
#define USED __attribute__((used))
#define V(n) virtual void v##n();
namespace birth {
// A plain pointer in a class of its own (guess): as a bare pointer the two halves of the shared_ptr are set to zero in the other order.
template <class T> struct Ref74 { Ref74(T* p) : mP(p) {} explicit operator bool() const { return mP; } T* operator->() const { return mP; } T* mP; };
// Matrix4x3::make with the three parts of the size read first: so in the second of the two places below.
inline Matrix4x3 make74(const Lanes& scale, const Lanes& q, const Lanes& position) {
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
struct Bone74 { Lanes mRows[3]; Vector3f mPosition; };
struct Pose74 { char _0[0x20]; Bone74* mBones; char _28[0x28]; unsigned short mCount; }; // 0x020, 0x050
struct Skeleton74 { void place(NOESCAPE const Matrix4x3& at) noexcept; char _0[0x38]; Pose74* mPose; }; // 0x112a580
struct Shape74 { char _0[0x10]; Skeleton74* mSkeleton; };
template <int N> struct Figure74 {                                    // what is drawn of a model
    void moved() noexcept;                                          // 0x10392e0
    void setSpot(const Spot& spot) { mSpot = spot; mIsPlaced = true; }
    void update() {
        mShape->mSkeleton->place(Matrix4x3::make(mSpot.mSize.mValue, mSpot.mTurn.mValue, mSpot.mAt.mValue));
        if (mIsNew || isFarFromLast()) { mLastAt = mSpot.mAt; mIsNew = false; moved(); }
        mIsTurned = false; mIsPlaced = false;
    }
    void updateLater() {                                            // the same as update() but for the maker of the matrix
        mShape->mSkeleton->place(make74(mSpot.mSize.mValue, mSpot.mTurn.mValue, mSpot.mAt.mValue));
        if (mIsNew || isFarFromLast()) { mLastAt = mSpot.mAt; mIsNew = false; moved(); }
        mIsTurned = false; mIsPlaced = false;
    }
    bool isFarFromLast() const { const Lanes way = mLastAt.mValue - mSpot.mAt.mValue; return dot(way, way) > 0.01f; }
    const Vector3f& bone(int number) const {
        const Pose74* pose;
        if (number != -1 && number < (pose = mShape->mSkeleton->mPose)->mCount) return pose->mBones[number].mPosition;
        return mSpot.mAt;
    }
    char _0[0x60];
    Shape74* mShape;                                                // 0x060
    char _68[0x18];
    Spot mSpot;                                                     // 0x080
    Vector3f mLastAt;                                               // 0x0b0
    char _c0[0x26d - 0xc0];
    bool mIsTurned, mIsPlaced;                                      // 0x26d
    char _26f[9];
    bool mIsNew;                                                    // 0x278
};
template <int N> struct Model74 : Body {
    const Vector3f& bone(int number) { refreshFigure(); return mFigure->bone(number); }
    void refreshFigure() {
        if (mHasMoved) { mFigure->setSpot(spot()); mFigure->update(); mHasMoved = false; }
        else if (mFigure->mIsTurned) mFigure->updateLater();
    }
    char _e1[0x148 - 0xe1];
    Figure74<N>* mFigure;                                              // 0x148
    char _150[0x2ec - 0x150];
    bool mHasMoved;                                                 // 0x2ec
};
inline Vector3f turned74(const Quaternion& turn, const Vector3f& v) { Vector3f r; r.mValue = rotate(turn.mValue, v.mValue); return r; }
template <int N> struct Clip74 : Object {};
template <int N> struct Child74 : Object { V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38)
    virtual void launch(const Vector3f& at, const Vector3f& way); };  // 0x138
template <int N> struct Motion74 { V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16)
    virtual void play(std::shared_ptr<Clip74<N>> clip, float blend, float start); V(18) V(19) V(20) V(21) V(22) virtual bool isOver(int layer); };
template <int N> struct States74 { void change(int state); void* _0; unsigned mTime; unsigned char mStep; };
template <int N, int BONE> struct Mother74 : Mother<N> {
    USED void spitting();
    char _290[0xff0 - 0x290];
    States74<N> mStates;                                            // 0x0ff0
    char _1000[0x458];
    Model74<N>* mModel;                                                // 0x1458
    char _1460[8];
    Motion74<N>* mMotion;                                              // 0x1468
    char _1470[0x18];
    std::shared_ptr<Clip74<N>> mSpitting, mResting;                    // 0x1488
    char _14a8[BONE - 0x14a8];
    int mMouth;                                                     // the bone
};
// family 0x0556070 _ZN5birth8Mother74ILi74ELi5488EE8spittingEv
// family 0x0352b00 _ZN5birth8Mother74ILi75ELi5520EE8spittingEv
template <int N, int BONE> void Mother74<N, BONE>::spitting() {
    switch (mStates.mStep) {
    case 0:
        if (!mMotion->isOver(0)) return;
        mMotion->play(mSpitting, 0.1f, 0);
        {
            Birth<N> birth(0x1d2, this->mNumber);
            birth.mOptions.mAt[0] = this->mId;
            auto child = childOf<Child74<N>>(bear(this->mLevel.lock(), birth));
            const Ref74<Child74<N>> thrown = child.get();
            if (thrown) {
                Vector3f at;
                at.mValue = mModel->bone(mMouth).mValue;
                Vector3f way = turned74(this->spot().mTurn, Vector3f::ConstantUnitZ);
                way.mValue[1] = 0;
                way.mValue = normalized(way.mValue);
                thrown->launch(at, way);
            }
            mStates.mStep = 1;
        }
        return;
    case 1:
        if (!mMotion->isOver(0)) return;
        mMotion->play(mResting, 0.1f, 0);
        mStates.mStep = 2;
        mStates.mTime = 0;
        return;
    default:
        if (mStates.mTime >= 60) mStates.change(0);
    }
}
template struct Mother74<74, 0x1570>;
template struct Mother74<75, 0x1590>;
}
