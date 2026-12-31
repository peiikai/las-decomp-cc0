// Shots that start at a living object (0x0a76280 and similar functions). Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "lib/actor.h"

namespace per {
struct Made;
struct Bone;
struct Extra;
struct Shape { float mSize[3]; int mCount; float _10[4]; };            // the fields are not known
struct ShapeData { Shape mShape; char mRest[0x20]; };
void build(std::shared_ptr<Made>& made, std::shared_ptr<Living>& from, const Shape* shape, int kind, const void* rest, const Extra* extra);
void attach(std::shared_ptr<Made>& made, Bone* bone);
// 0x0826ea0 and 0x0828590. Only the call is compared; the body stands in for the real one.
__attribute__((noinline)) std::shared_ptr<Made> makeShot(std::shared_ptr<Living> from, std::shared_ptr<Bone> bone, const Shape* shape, int kind, const void* rest, const Extra* extra) {
    std::shared_ptr<Made> made;
    build(made, from, shape, kind, rest, extra);
    attach(made, bone.get());
    return made;
}
__attribute__((noinline)) std::shared_ptr<Made> makeAim(std::shared_ptr<Living> from, std::shared_ptr<Bone> bone, const Shape* shape, const void* rest, const Extra* extra) {
    std::shared_ptr<Made> made;
    build(made, from, shape, 2, rest, extra);
    attach(made, bone.get());
    return made;
}
__attribute__((used)) void useShot(std::shared_ptr<Living>& from, std::shared_ptr<Bone>& bone, const Shape* shape, int kind, const void* rest, const Extra* extra) { makeShot(from, bone, shape, kind, rest, extra); makeShot(from, bone, shape + 1, kind, rest, extra); makeAim(from, bone, shape, rest, extra); makeAim(from, bone, shape + 1, rest, extra); }
extern const ShapeData cShotA;
extern const ShapeData cShotB;
extern const ShapeData cShotC;
extern const ShapeData cShotD;
extern const ShapeData cShotE;
extern const ShapeData cShotF;

// family 0x0a76280 _ZN3per5ShotA4makeERKNSt3__110shared_ptrI6ObjectEERKNS2_INS_4BoneEEEPKNS_5ExtraE
struct ShotA { static std::shared_ptr<Made> make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Extra* extra); };
__attribute__((noinline)) std::shared_ptr<Made> ShotA::make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Extra* extra) {
    std::shared_ptr<Living> living = dynamicPointerCast<Living>(from);
    return makeShot(living, bone, &cShotA.mShape, 0, cShotA.mRest, extra);
}

// family 0x0bfe2f0 _ZN3per5ShotB4makeERKNSt3__110shared_ptrI6ObjectEERKNS2_INS_4BoneEEEPKNS_5ExtraE
struct ShotB { static std::shared_ptr<Made> make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Extra* extra); };
__attribute__((noinline)) std::shared_ptr<Made> ShotB::make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Extra* extra) {
    std::shared_ptr<Living> living = dynamicPointerCast<Living>(from);
    return makeShot(living, bone, &cShotB.mShape, 0, cShotB.mRest, extra);
}

// family 0x0c43b20 _ZN3per5ShotC4makeERKNSt3__110shared_ptrI6ObjectEERKNS2_INS_4BoneEEEPKNS_5ExtraE
struct ShotC { static std::shared_ptr<Made> make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Extra* extra); };
__attribute__((noinline)) std::shared_ptr<Made> ShotC::make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Extra* extra) {
    std::shared_ptr<Living> living = dynamicPointerCast<Living>(from);
    return makeShot(living, bone, &cShotC.mShape, 1, cShotC.mRest, extra);
}

// family 0x0c9e1d0 _ZN3per5ShotD4makeERKNSt3__110shared_ptrI6ObjectEERKNS2_INS_4BoneEEEPKNS_5ExtraE
struct ShotD { static std::shared_ptr<Made> make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Extra* extra); };
__attribute__((noinline)) std::shared_ptr<Made> ShotD::make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Extra* extra) {
    std::shared_ptr<Living> living = dynamicPointerCast<Living>(from);
    return makeShot(living, bone, &cShotD.mShape, 1, cShotD.mRest, extra);
}

// family 0x0cb4e20 _ZN3per5ShotE4makeERKNSt3__110shared_ptrI6ObjectEERKNS2_INS_4BoneEEEPKNS_5ExtraE
struct ShotE { static std::shared_ptr<Made> make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Extra* extra); };
__attribute__((noinline)) std::shared_ptr<Made> ShotE::make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Extra* extra) {
    std::shared_ptr<Living> living = dynamicPointerCast<Living>(from);
    return makeShot(living, bone, &cShotE.mShape, 1, cShotE.mRest, extra);
}

// family 0x0aedf80 _ZN3per5ShotF4makeERKNSt3__110shared_ptrI6ObjectEERKNS2_INS_4BoneEEE
struct ShotF { static std::shared_ptr<Made> make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone); };
__attribute__((noinline)) std::shared_ptr<Made> ShotF::make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone) {
    std::shared_ptr<Living> living = dynamicPointerCast<Living>(from);
    return makeShot(living, bone, &cShotF.mShape, 1, cShotF.mRest, nullptr);
}

// family 0x0b8da40 _ZN3per5ShotG4makeERKNSt3__110shared_ptrI6ObjectEERKNS2_INS_4BoneEEEPKNS_5ShapeE
struct ShotG { static std::shared_ptr<Made> make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Shape* shape); };
__attribute__((noinline)) std::shared_ptr<Made> ShotG::make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Shape* shape) {
    std::shared_ptr<Living> living = dynamicPointerCast<Living>(from);
    return makeShot(living, bone, shape, 0, nullptr, nullptr);
}

// family 0x0b29450 _ZN3per5ShotH4makeERKNSt3__110shared_ptrI6ObjectEERKNS2_INS_4BoneEEEPKNS_5ShapeEPKv
struct ShotH { static std::shared_ptr<Made> make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Shape* shape, const void* rest); };
__attribute__((noinline)) std::shared_ptr<Made> ShotH::make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Shape* shape, const void* rest) {
    std::shared_ptr<Living> living = dynamicPointerCast<Living>(from);
    return makeShot(living, bone, shape, 0, rest, nullptr);
}

// family 0x0b29700 _ZN3per4AimA4makeERKNSt3__110shared_ptrI6ObjectEERKNS2_INS_4BoneEEEPKNS_5ShapeEPKv
struct AimA { static std::shared_ptr<Made> make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Shape* shape, const void* rest); };
__attribute__((noinline)) std::shared_ptr<Made> AimA::make(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Shape* shape, const void* rest) {
    std::shared_ptr<Living> living = dynamicPointerCast<Living>(from);
    return makeAim(living, bone, shape, rest, nullptr);
}

__attribute__((used)) void use(const std::shared_ptr<Object>& from, const std::shared_ptr<Bone>& bone, const Extra* extra, const Shape* shape, const void* rest) {
    ShotA::make(from, bone, extra); ShotA::make(from, bone, extra);
    ShotB::make(from, bone, extra); ShotB::make(from, bone, extra);
    ShotC::make(from, bone, extra); ShotC::make(from, bone, extra);
    ShotD::make(from, bone, extra); ShotD::make(from, bone, extra);
    ShotE::make(from, bone, extra); ShotE::make(from, bone, extra);
    ShotF::make(from, bone); ShotF::make(from, bone);
    ShotG::make(from, bone, shape); ShotG::make(from, bone, shape);
    ShotH::make(from, bone, shape, rest); ShotH::make(from, bone, shape, rest);
    AimA::make(from, bone, shape, rest); AimA::make(from, bone, shape, rest);
}
}
