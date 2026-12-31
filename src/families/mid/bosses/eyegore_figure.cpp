// The figure of the boss "Eyegore": its model, and where the eye of it looks. Names are guesses; the texts are from the game.
// build: lto ../movers_inserted.cpp ../mouth_bones.cpp ../parts/eyegore_figure.cpp
#include "actor/MouthBones.h"
#include "actor/EyegoreFigure.h"
#define HAS_QUATERNION                                              // model parts have it too
#include "actor/Placement.h"
#include "actor/Matrix.h"

namespace per { namespace eyegore {
using nn::util::Vector3f;
struct Spot { Vector3f mAt; nn::util::Quaternion mTurn; Vector3f mSize; };
// Matrix4x3::make with the three parts of the size read first, as in families/actor/births_thrown.cpp.
inline Matrix4x3 makeFrom(const Lanes& scale, const Lanes& q, const Lanes& position) {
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
// Only the third row of such a matrix is used in one place; there the parts are made in another order.
inline Matrix4x3 makeLater(const Lanes& scale, const Lanes& q, const Lanes& position) {
    typedef unsigned Mask __attribute__((neon_vector_type(4)));
    const float sx = scale[0], sy = scale[1], sz = scale[2];
    const Lanes one = {1, 1, 1, 0};
    const Mask xyz = {~0u, ~0u, ~0u, 0};
    Lanes v = Lanes(Mask(q) & xyz);
    Lanes yxx = pick<1, 0, 0, 3>(v), a = yxx * yxx, zzy = pick<2, 2, 1, 3>(v), b = zzy * zzy;
    a = a + a; b = b + b;
    Lanes diagonal = one - (b + a);
    Lanes c = pick<1, 2, 0, 3>(v) * v;
    c = c + c;
    Lanes d = pick<2, 0, 1, 3>(v) * q[3];
    d = d + d;
    Lanes sum = c + d, difference = c - d;
    Lanes f = pick<0, 6, 4, 1>(sum, difference), x = pick<0, 4, 5, 3>(diagonal, f) * sx;
    Lanes e = pick<2, 5, 7, 7>(sum, difference), z = pick<4, 5, 2, 3>(diagonal, e), y = pick<6, 1, 7, 3>(diagonal, f) * sy;
    Matrix4x3 m;
    m.mRows[0] = x; m.mRows[1] = y; m.mRows[2] = z * sz; m.mRows[3] = position;
    return m;
}
struct Bones { void* _0; const MouthBones* mNames; };
struct Pose { const Bones* mFile; char _8[0x18]; Matrix4x3* mBones; char _28[0x28]; unsigned short mCount; };        // 0x20, 0x50
struct Skeleton { void place(NOESCAPE const Matrix4x3& at) noexcept; char _0[0x38]; Pose* mPose; };                 // 0x112a580
struct Shape { char _0[0x10]; Skeleton* mSkeleton; };
struct Figure {                                                     // what is drawn of a model, as in families/actor/births_thrown.cpp
    void moved() noexcept;                                          // 0x10392e0
    void setSpot(const Spot& spot) { mSpot = spot; mIsPlaced = true; }
    void update() {
        mShape->mSkeleton->place(Matrix4x3::make(mSpot.mSize.mValue, mSpot.mTurn.mValue, mSpot.mAt.mValue));
        if (mIsNew || isFarFromLast()) { mLastAt = mSpot.mAt; mIsNew = false; moved(); }
        mIsTurned = false; mIsPlaced = false;
    }
    void updateLater() {
        mShape->mSkeleton->place(makeFrom(mSpot.mSize.mValue, mSpot.mTurn.mValue, mSpot.mAt.mValue));
        if (mIsNew || isFarFromLast()) { mLastAt = mSpot.mAt; mIsNew = false; moved(); }
        mIsTurned = false; mIsPlaced = false;
    }
    bool isFarFromLast() const { const Lanes way = mLastAt.mValue - mSpot.mAt.mValue; return dot(way, way) > 0.01f; }
    Matrix4x3 bone(int number) const {
        const Pose* pose;
        if (number != -1 && number < (pose = mShape->mSkeleton->mPose)->mCount) return pose->mBones[number];
        return makeLater(mSpot.mSize.mValue, mSpot.mTurn.mValue, mSpot.mAt.mValue);
    }
    char _0[0x60];
    Shape* mShape;                                                  // 0x060
    char _68[0x18];
    Spot mSpot;                                                     // 0x080
    Vector3f mLastAt;                                               // 0x0b0
    char _c0[0x26d - 0xc0];
    bool mIsTurned, mIsPlaced;                                      // 0x26d
    char _26f[9];
    bool mIsNew;                                                    // 0x278
};
struct Model : Figured {
    void refresh();                                                 // 0x0fb63e0
    const Spot& spot() noexcept { if (mIsMoved) refresh(); return mSpot; }
    void refreshFigure() {
        if (mHasMoved) { mFigure->setSpot(spot()); mFigure->update(); mHasMoved = false; }
        else if (mFigure->mIsTurned) mFigure->updateLater();
    }
    Matrix4x3 bone(int number) { refreshFigure(); return mFigure->bone(number); }
    char _44[0xb0 - 0x44];
    Spot mSpot;                                                     // 0x0b0
    bool mIsMoved;                                                  // 0x0e0
    char _e1[0x148 - 0xe1];
    Figure* mFigure;                                                // 0x148
    char _150[0x2ec - 0x150];
    bool mHasMoved;                                                 // 0x2ec
};
float turnOf(Vector3f way) noexcept;                                         // 0x107b920
float tiltOf(Vector3f way) noexcept;                                         // 0x107bd10
inline int angleOf(float radians) { return int((long long)(radians * 2147483648.0f / 3.1415927410125732f)); }
inline Vector3f direction(const Lanes& way) {
    Vector3f unit;
    const Lanes one = normalized(way);
    unit.mValue = dot(way, way) != 0 ? one : Vector3f::ConstantUnitZ.mValue;
    return unit;
}
inline int findName(const MouthBones* names, const char* name) { return names ? names->find(name) : -1; }

struct Self : Node {
    typedef std::shared_ptr<BeforeOf<122>> First;
    void setUp() noexcept;
    char _88[0x130 - 0x88];
    std::shared_ptr<Archive> mFile;                                 // 0x130
    char _140[0x2a8 - 0x140];
    std::shared_ptr<Mover<122>> mModel;                             // 0x2a8
    int mEye;                                                       // 0x2b8
    struct Angle { int mValue; } mTurn, mTurnBefore, mTilt, mTiltBefore;                     // 0x2bc
};
__attribute__((used)) inline void otherModel(ModelSource* out, const Archive* archive, const char* name) { *out = findModel(archive, name); }        // a second caller
// family 0x0b418d0 _ZN3per7eyegore4Self5setUpEv
__attribute__((used)) void Self::setUp() noexcept {
    ModelSource source = findModel(mFile.get(), "EyegoreFigure");
    mModel = insertPart<Mover<122>>(this, NAME("EyegoreFig:SklMdlComp"), First(), source, Manager::instance().mWorld);
    showWhenSet((const std::shared_ptr<Model>&)mModel);
    Model* model = (Model*)mModel.get();
    mEye = findName(model->mFigure->mShape->mSkeleton->mPose->mFile->mNames, "eye");
    const Vector3f way = direction(model->bone(mEye).mRows[2]);
    mTurn.mValue = angleOf(turnOf(way));
    mTilt.mValue = angleOf(tiltOf(way));
    mTurnBefore = mTurn;
    mTiltBefore = mTilt;
}
}}
