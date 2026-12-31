// The set-up of the reaction parts from the parameter file (actor/EnemyParams.h, families/actor/enemy_load.cpp) once more, for the enemies that have it
// written out in their own set-up: Monea; Peese calls the same functions. Link the enemy's file with its file in families/mid/parts: the game has the functions of
// actor/EnemyLoadParts.h in another source file. Everything belongs to the enemy, so that it can have its own counts. Names are guesses.
#pragma once
#include "actor/EnemySetUp.h"

namespace per {
namespace ENEMY {
struct Buffer; struct Row { char _0[0x108]; };
struct ParamFile {
    const Row* find(const Name& name, size_t rowSize) const;        // 0x0fa6440
    std::shared_ptr<Buffer> getBuffer() const { return mBuffer; }
    char _0[0x60];
    std::shared_ptr<Buffer> mBuffer;                                // 0x60: keeps the rows alive
};
struct RowRef {                                                     // a row together with the buffer it is in
    RowRef() : row(nullptr) {}
    RowRef(const std::shared_ptr<Buffer>& b, const Row* r) : buffer(b), row(r) {}
    std::shared_ptr<Buffer> buffer;
    const Row* row;
};
struct EnemyParams {
    static EnemyParams& instance() { if (!sInstance) sInstance = new EnemyParams(); return *sInstance; }
    RowRef find(const Name& name) const;
    std::shared_ptr<ParamFile> file;
    static EnemyParams* sInstance;                                  // 0x1cad0a0
};
struct LinkShape; struct LinkResource; struct ThrowShape; struct ThrowResource; struct ThrowEffect; struct ThrowSound;

struct ModelBase {}; struct ModelHere : ModelBase {};
struct LinkSetup { std::shared_ptr<LinkShape> a; std::shared_ptr<LinkResource> b; };
struct ThrowSetup { std::shared_ptr<ThrowShape> a; std::shared_ptr<ThrowResource> b; std::shared_ptr<ThrowEffect> c; void* d; std::shared_ptr<ThrowSound> e; };
struct ModelSetup { std::shared_ptr<ModelBase> model; std::shared_ptr<LinkResource> b; };
struct TouchState : BodyState { void setUp(const BodySetup& s) { BodyState::setUp(s); at<unsigned char>(this, 0x120) = 20; } };
struct HitState : BodyState { void setUp(const BodySetup& s) { BodyState::setUp(s); at<bool>(this, 0x134) = false; at<unsigned char>(this, 0x124) &= ~2; } };
struct LinksState { std::shared_ptr<LinkShape> mA; std::shared_ptr<LinkResource> mB; void setUp(const LinkSetup& s) { mA = s.a; mB = s.b; } };
struct ModelState { std::shared_ptr<ModelBase> mA; std::shared_ptr<LinkResource> mB; void setUp(const ModelSetup& s) { mA = s.model; mB = s.b; } };
struct ThrowState { void setUp(NOESCAPE const ThrowSetup& setup) noexcept; };                               // 0x07cac10
struct CarryState { void setUp(NOESCAPE const LinkSetup& setup); };                                         // 0x07d1130

// Each reads the settings of one part.
template <int N> __attribute__((noinline)) BodySetup bodySetup(const void* enemy, RowRef row, const std::shared_ptr<Clips>& clips);
template <int N> __attribute__((noinline)) LinkSetup linkSetup(const void* enemy, RowRef row, const std::shared_ptr<Clips>& clips);
__attribute__((noinline)) ThrowSetup throwSetup(const void* enemy, RowRef row, const std::shared_ptr<Clips>& clips);
ModelSetup modelSetup(const void* enemy, RowRef row, const std::shared_ptr<Clips>& clips);

struct PartsState {                                                 // the parts inside an enemy
    char _0[0x2c0];
    BodyState mBody;            char _3f8[0x410 - 0x2c0 - sizeof(BodyState)];
    BodyState mBody2;           char _548[0x5b0 - 0x410 - sizeof(BodyState)];
    BodyState mBody3;           char _6e8[0x700 - 0x5b0 - sizeof(BodyState)];
    TouchState mBody4;          char _838[0x8b0 - 0x700 - sizeof(BodyState)];
    HitState mBody5;            char _9e8[0x9f8 - 0x8b0 - sizeof(BodyState)];
    LinksState mLinks;          char _a18[0xa30 - 0xa18];
    LinksState mLinks2;         char _a50[0xb28 - 0xa50];
    ThrowState mThrow;          char _b29[0xbd0 - 0xb29];
    CarryState mCarry;          char _bd1[0xf90 - 0xbd1];
    ModelState mModel;
};
static_assert(__builtin_offsetof(PartsState, mBody5) == 0x8b0 && __builtin_offsetof(PartsState, mCarry) == 0xbd0 && __builtin_offsetof(PartsState, mModel) == 0xf90, "");
inline void setUpParts(PartsState* parts, const RowRef& row, const std::shared_ptr<Clips>& clips) {
    parts->mBody.setUp(bodySetup<1>(parts, row, clips));            // 0x0026000
    parts->mBody2.setUp(bodySetup<2>(parts, row, clips));           // 0x00268f0
    parts->mBody3.setUp(bodySetup<3>(parts, row, clips));           // 0x0026ff0
    parts->mBody4.setUp(bodySetup<4>(parts, row, clips));           // 0x00276f0
    parts->mBody5.setUp(bodySetup<5>(parts, row, clips));           // 0x0027df0
    parts->mLinks.setUp(linkSetup<6>(parts, row, clips));           // 0x00282c0
    parts->mLinks2.setUp(linkSetup<7>(parts, row, clips));          // 0x0028760
    parts->mThrow.setUp(throwSetup(parts, row, clips));             // 0x0028bc0
    parts->mCarry.setUp(linkSetup<8>(parts, row, clips));           // 0x00290c0
    parts->mModel.setUp(modelSetup(parts, row, clips));
}
#ifndef LOAD_NOEXCEPT
#define LOAD_NOEXCEPT
#endif
inline void loadHere(void* enemy, const Name& name, const std::shared_ptr<Clips>& clips) LOAD_NOEXCEPT {
    RowRef row = EnemyParams::instance().find(name);
    if (row.row) setUpParts((PartsState*)enemy, row, clips);
}
}
}
