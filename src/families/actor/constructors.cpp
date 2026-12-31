// Constructors of things in a level that are functions of their own; their creators call them. The classes are known only by what is set here:
// members are named after their offsets, and names, types and gaps are guesses.
// build: lto
#include "engine/FixedString.h"
#include "actor/EnemyCreator.h"

namespace per {
// A time limit with an id: both off.
struct Countdown { Countdown() { mId = -1; mTime = -1.0f; _4 = 0; } float mTime; short _4, mId; };
static const Countdown cOff;
struct Cell { Cell(); ~Cell(); char _0[0x60]; };                  // guess; its constructor is 0x13e220
struct Held { std::shared_ptr<Thing> mThing; long mBits = 0; };   // guess

struct C_4f790 : Resident<0x2a8> {
    C_4f790(const LevelArg& arg); ~C_4f790() override;
    char _2a8[8]; StepsPart<4> m2b0; long m3f0 = 0; long m3f8 = 0; long m400 = 0; long m408 = 0; long m410 = 0; long m418 = 0; long m420 = 0; long m428 = 0;
    long m430 = 0; long m438 = 0; long m440 = 0; long m448 = 0; long m450 = 0; long m458 = 0; long m460 = 0; long m468 = 0; long m470 = 0; long m478 = 0; long m480 = 0;
    long m488 = 0; long m490 = 0; char m498[0xd] = {};
};
__attribute__((used)) C_4f790::C_4f790(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x81; }

struct C_13f9d0 : Resident<0x2a8> {
    C_13f9d0(const LevelArg& arg); ~C_13f9d0() override;
    Held m2a8; Cell m2c0; long m320[13] = {}; bool m388 = false;
};
__attribute__((used)) C_13f9d0::C_13f9d0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x200; }

struct C_9fee10 : Resident<0x2a8> {
    C_9fee10(const LevelArg& arg, const TextPart& text); ~C_9fee10() override;
    engine::FixedString<32> m2a8; std::shared_ptr<Thing> m2d0;
};
__attribute__((used)) C_9fee10::C_9fee10(const LevelArg& arg, const TextPart& text) : Resident<0x2a8>(arg), m2a8(text) { mTraits |= 0x801; }

struct C_a60cd0 : Resident<0x2a8> {
    C_a60cd0(const LevelArg& arg); ~C_a60cd0() override;
    char _2a8[8]; StepsPart<3> m2b0; long m3b0 = 0; long m3b8 = 0; long m3c0 = 0; long m3c8 = 0; long m3d0 = 0; long m3d8 = 0; long m3e0 = 0; long m3e8 = 0;
    char m3f0 = 0; char _3f1[3]; int m3f4[5] = {}; char _408[8]; nn::util::Vector3f m410 = nn::util::Vector3f::ConstantZero; int m420 = 0; char m424 = 0;
};
__attribute__((used)) C_a60cd0::C_a60cd0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_a63eb0 : Resident<0x2a8> {
    C_a63eb0(const LevelArg& arg); ~C_a63eb0() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; char m2e8 = 3; char _2e9[7]; long m2f0 = 0;
    long m2f8 = 0; long m300 = 0; long m308 = 0; long m310 = 0; long m318 = 0; long m320 = 0; long m328 = 0; StepsPart<2> m330; char m400 = 2; char _401[3];
    int m404 = (int)0xbf800000; short m408 = 0; short m40a = -1; int m40c = 0; char m410 = 0;
};
__attribute__((used)) C_a63eb0::C_a63eb0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_a6f2d0 : Resident<0x2a8> {
    C_a6f2d0(const LevelArg& arg); ~C_a6f2d0() override;
    char _2a8[8]; StepsPart<3> m2b0; std::shared_ptr<Thing> m3b0; std::shared_ptr<Thing> m3c0; std::shared_ptr<Thing> m3d0; std::shared_ptr<Thing> m3e0;
    nn::util::Vector3f m3f0 = nn::util::Vector3f::ConstantZero; nn::util::Vector3f m400 = nn::util::Vector3f::ConstantZero;
    nn::util::Vector3f m410 = nn::util::Vector3f::ConstantZero; nn::util::Vector3f m420 = nn::util::Vector3f::ConstantZero; char m430 = 0; char _431[15];
    nn::util::Vector3f m440 = nn::util::Vector3f::ConstantZero; std::shared_ptr<Thing> m450; long m460 = 0; int m468 = -1; char _46c[4]; long m470 = 0; int m478 = -1;
};
__attribute__((used)) C_a6f2d0::C_a6f2d0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_a7ab60 : Resident<0x2a8> {
    C_a7ab60(const LevelArg& arg); ~C_a7ab60() override;
    char _2a8[8]; StepsPart<3> m2b0; long m3b0 = 0; long m3b8 = 0; long m3c0 = 0; long m3c8 = 0; long m3d0 = 0; long m3d8 = 0; long m3e0 = 0; long m3e8 = 0;
    long m3f0 = 0; long m3f8 = 0; long m400 = 0; long m408 = 0; long m410 = 0; long m418 = 0; long m420 = 0; long m428 = 0; long m430 = 0; long m438 = 0; int m440 = 0;
    char _444[12]; nn::util::Vector3f m450 = nn::util::Vector3f::ConstantZero; long m460 = 0; char m468 = -1; char _469[3]; int m46c = (int)0x41300000;
};
__attribute__((used)) C_a7ab60::C_a7ab60(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_a82fa0 : Resident<0x2a8> {
    C_a82fa0(const LevelArg& arg); ~C_a82fa0() override;
    char _2a8[0x18]; StepsPart<3> m2c0; long m3c0 = 0; long m3c8 = 0; long m3d0 = 0; long m3d8 = 0; long m3e0 = 0; long m3e8 = 0; long m3f0 = 0; long m3f8 = 0;
    long m400 = 0; long m408 = 0; long m410 = 0; long m418 = 0; long m420 = 0; long m428 = 0; long m430 = 0; long m438 = 0; long m440 = 0; long m448 = 0; long m450 = 0;
    long m458 = 0; long m460 = 0; long m468 = 0; char m470 = 4; char _471[3]; int m474 = 0; char _478[8]; nn::util::Vector3f m480 = nn::util::Vector3f::ConstantZero;
    short m490 = 0; char _492[6]; long m498 = 0; long m4a0 = 0; long m4a8 = 0; int m4b0 = -1; char _4b4[4]; long m4b8 = 0; int m4c0 = -1; char _4c4[4]; long m4c8 = 0;
    int m4d0 = -1; char _4d4[4]; int m4d8 = (int)0x3f800000;
};
__attribute__((used)) C_a82fa0::C_a82fa0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_aa28e0 : Resident<0x2a8> {
    C_aa28e0(const LevelArg& arg); ~C_aa28e0() override;
    char _2a8[8]; StepsPart<4> m2b0; long m3f0[8] = {}; char m430 = 2;
};
__attribute__((used)) C_aa28e0::C_aa28e0(const LevelArg& arg) : Resident<0x2a8>(arg) { if (mKind == 0xee) mTraits |= 0x1000; else if (mKind == 0x255) mTraits |= 0x1008; }

struct C_ab4df0 : Resident<0x2a8> {
    C_ab4df0(const LevelArg& arg); ~C_ab4df0() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; int m2c8 = 0; char _2cc[4]; StepsPart<10> m2d0; char m560 = 10; char _561[7]; long m568 = 0;
    long m570 = 0; long m578 = 0; long m580 = 0; int m588 = (int)0xbf800000; short m58c = 0; short m58e = -1; int m590 = 0; char _594[4]; long m598 = 0; int m5a0 = -1;
    char _5a4[4]; LimitPart m5a8; short m5b0 = 0; char m5b2 = 0;
};
__attribute__((used)) C_ab4df0::C_ab4df0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_abea90 : Resident<0x2a8> {
    C_abea90(const LevelArg& arg); ~C_abea90() override;
    char _2a8[8]; StepsPart<5> m2b0; long m420 = 0; long m428 = 0; long m430 = 0; long m438 = 0; long m440 = 0; long m448 = 0; long m450 = 0; long m458 = 0;
    long m460 = 0; long m468 = 0; long m470 = 0; long m478 = 0; long m480 = 0; long m488 = 0; long m490 = 0; long m498 = 0; char m4a0 = 6; char m4a1[0xf] = {};
};
__attribute__((used)) C_abea90::C_abea90(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= mKind == 0x24f ? 0x1008 : 0x1000; }

struct C_ac9570 : Resident<0x2a4> {
    C_ac9570(const LevelArg& arg); ~C_ac9570() override;
    char m2a4 = 1; char m2a5 = 1; char _2a6[10]; StepsPart<2> m2b0; long m380 = 0; long m388 = 0; long m390 = 0; long m398 = 0; long m3a0 = 0; long m3a8 = 0;
    long m3b0 = 0; long m3b8 = 0; long m3c0 = 0; long m3c8 = 0; long m3d0 = 0; long m3d8 = 0; long m3e0 = 0; long m3e8 = 0; long m3f0 = 0; long m3f8 = 0; long m400 = 0;
    long m408 = 0; long m410 = 0; long m418 = 0; long m420 = 0; int m428 = 0;
};
__attribute__((used)) C_ac9570::C_ac9570(const LevelArg& arg) : Resident<0x2a4>(arg) { mTraits |= 0x1001; }

struct C_ad20f0 : Resident<0x2a4> {
    C_ad20f0(const LevelArg& arg); ~C_ad20f0() override;
    char m2a4 = 0; char _2a5[11]; StepsPart<7> m2b0; long m490 = 0; long m498 = 0; long m4a0 = 0; long m4a8 = 0; long m4b0 = 0; long m4b8 = 0; long m4c0 = 0;
    long m4c8 = 0; long m4d0 = 0; long m4d8 = 0; long m4e0 = 0; long m4e8 = 0; long m4f0 = 0; long m4f8 = 0; char m500 = 0; char _501[3]; int m504[2] = {};
    int m50c[2] = {}; int m514[2] = {}; int m51c[2] = {}; int m524[2] = {}; int m52c[2] = {}; int m534[2] = {}; int m53c[2] = {}; int m544[2] = {}; int m54c[2] = {};
    int m554[2] = {}; int m55c[2] = {}; int m564 = 0;
};
__attribute__((used)) C_ad20f0::C_ad20f0(const LevelArg& arg) : Resident<0x2a4>(arg) { mTraits |= 0x1001; }

struct C_aebfd0 : Resident<0x2a8> {
    C_aebfd0(const LevelArg& arg); ~C_aebfd0() override;
    char _2a8[8]; StepsPart<2> m2b0; long m380 = 0; long m388 = 0; long m390 = 0; long m398 = 0; long m3a0 = 0; long m3a8 = 0; long m3b0 = 0; long m3b8 = 0;
    long m3c0 = 0; long m3c8 = 0; long m3d0 = 0; long m3d8 = 0; long m3e0 = 0; long m3e8 = 0; short m3f0 = 0; char m3f2 = 1; char _3f3[1]; int m3f4 = 0; int m3f8 = 0;
    char m3fc = 0;
};
__attribute__((used)) C_aebfd0::C_aebfd0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct L_af3b70 : Resident<0x2a4> {
    L_af3b70(const LevelArg& arg) : Resident<0x2a4>(arg) { mTraits |= 0x1001; } ~L_af3b70() override;
    int m2a4[8] = {};
};
struct C_af3b70 : L_af3b70 {
    C_af3b70(const LevelArg& arg); ~C_af3b70() override;
    char _2c4[4]; StepsPart<4> m2d0; long m410 = 0; long m418[0x19] = {}; int m4e0 = 0;
};
__attribute__((used)) C_af3b70::C_af3b70(const LevelArg& arg) : L_af3b70(arg) {}

struct L_af7090 : Resident<0x2a4> {
    L_af7090(const LevelArg& arg) : Resident<0x2a4>(arg) { mTraits |= 0x1001; } ~L_af7090() override;
    int m2a4[8] = {};
};
struct C_af7090 : L_af7090 {
    C_af7090(const LevelArg& arg); ~C_af7090() override;
    StepsPart<5> m2d0; long m440 = 0; long m448 = 0; long m450 = 0; long m458 = 0; long m460 = 0; long m468 = 0; long m470 = 0; long m478 = 0; int m480 = (int)0x802;
    char _484[4]; long m488 = 0; long m490 = 0; long m498 = 0; long m4a0 = 0; long m4a8 = 0; long m4b0 = 0; long m4b8 = 0; long m4c0 = 0; long m4c8 = 0; long m4d0 = 0;
    long m4d8 = 0; long m4e0 = 0; long m4e8 = 0; long m4f0 = 0; long m4f8 = 0; long m500 = 0; long m508 = 0; char m510 = 0; char _511[3]; int m514 = 0; int m518 = 0;
    int m51c = 0; int m520 = 0;
};
__attribute__((used)) C_af7090::C_af7090(const LevelArg& arg) : L_af7090(arg) { mTraits |= 0x1001; }

struct C_afea70 : Resident<0x2a8> {
    C_afea70(const LevelArg& arg); ~C_afea70() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; long m2e8 = 0; long m2f0 = 0; char m2f8 = 0;
    char _2f9[3]; int m2fc = (int)0xbf800000; short m300 = 0; short m302 = -1; char _304[0x1c]; int m320 = 0; char _324[12]; StepsPart<5> m330; char m4a0 = 0;
};
__attribute__((used)) C_afea70::C_afea70(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_b1cd20 : Resident<0x2a8> {
    C_b1cd20(const LevelArg& arg); ~C_b1cd20() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; char _2d8[8]; StepsPart<4> m2e0; long m420 = 0; long m428 = 0;
    Countdown m430; int m438 = 0; Countdown m43c = cOff; short m444 = 0; char _446[2]; long m448 = 0; long m450 = 0; long m458 = 0; int m460 = -1; char _464[4];
    int m468 = 0;
};
__attribute__((used)) C_b1cd20::C_b1cd20(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_b34d20 : Resident<0x2a8> {
    C_b34d20(const LevelArg& arg); ~C_b34d20() override;
    char _2a8[8]; StepsPart<8> m2b0; int m4d0 = (int)0xbf800000; short m4d4 = 0; short m4d6 = -1; char m4d8 = 0; char _4d9[7]; long m4e0 = 0; long m4e8 = 0;
    long m4f0 = 0; long m4f8 = 0; long m500 = 0; long m508 = 0; long m510 = 0; long m518 = 0; long m520 = 0; long m528 = 0; long m530 = 0; long m538 = 0; long m540 = 0;
};
__attribute__((used)) C_b34d20::C_b34d20(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_b69430 : Resident<0x2a8> {
    C_b69430(const LevelArg& arg); ~C_b69430() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; int m2c8 = 0; char _2cc[4]; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; long m2e8 = 0; StepsPart<4> m2f0;
    char m430 = 4; char _431[7]; long m438 = 0; long m440 = 0; long m448 = 0; long m450 = 0; long m458 = 0; long m460 = 0; LimitPart m468; int m470 = 0; short m474 = 0;
};
__attribute__((used)) C_b69430::C_b69430(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct L_b6dc30 : Resident<0x2a8> {
    L_b6dc30(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; } ~L_b6dc30() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0;
};
struct C_b6dc30 : L_b6dc30 {
    C_b6dc30(const LevelArg& arg); ~C_b6dc30() override;
    long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; long m2e8 = 0; long m2f0 = 0; long m2f8 = 0; long m300 = 0; char _308[8]; StepsPart<4> m310; int m450 = 4;
    char _454[12]; nn::util::Vector3f m460 = nn::util::Vector3f::ConstantZero; nn::util::Vector3f m470 = nn::util::Vector3f::ConstantZero; long m480[3] = {};
};
__attribute__((used)) C_b6dc30::C_b6dc30(const LevelArg& arg) : L_b6dc30(arg) {}

struct C_b7cd60 : Resident<0x2a8> {
    C_b7cd60(const LevelArg& arg); ~C_b7cd60() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; long m2e8 = 0; long m2f0 = 0; long m2f8 = 0;
    long m300 = 0; long m308 = 0; long m310 = 0; long m318 = 0; long m320 = 0; long m328 = 0; long m330 = 0; long m338 = 0; long m340 = 0; long m348 = 0; long m350 = 0;
    long m358 = 0; long m360 = 0; long m368 = 0; long m370 = 0; long m378 = 0; long m380 = 0; long m388 = 0; long m390 = 0; long m398 = 0; long m3a0 = 0; long m3a8 = 0;
    long m3b0 = 0; long m3b8 = 0; long m3c0 = 0; long m3c8 = 0; long m3d0 = 0; long m3d8 = 0; long m3e0 = 0; char _3e8[8]; StepsPart<15> m3f0; int m790 = 15;
    char _794[12]; nn::util::Vector3f m7a0 = nn::util::Vector3f::ConstantZero; int m7b0 = -1;
};
__attribute__((used)) C_b7cd60::C_b7cd60(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_bb1110 : Resident<0x2a8> {
    C_bb1110(const LevelArg& arg); ~C_bb1110() override;
    char _2a8[8]; StepsPart<3> m2b0; long m3b0 = 0; long m3b8 = 0; long m3c0 = 0; long m3c8 = 0; long m3d0 = 0; long m3d8 = 0; long m3e0 = 0; long m3e8 = 0;
    long m3f0 = 0; long m3f8 = 0; long m400 = 0; long m408 = 0; long m410 = 0; long m418 = 0; long m420 = 0; long m428 = 0; long m430 = 0; long m438 = 0; long m440 = 0;
    long m448 = 0; long m450 = 0; long m458 = 0; long m460 = 0; long m468 = 0; char m470 = 3; char _471[3]; int m474 = 0;
};
__attribute__((used)) C_bb1110::C_bb1110(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_bc8dc0 : Resident<0x2a8> {
    C_bc8dc0(const LevelArg& arg); ~C_bc8dc0() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; long m2e8 = 0; long m2f0 = 0; long m2f8 = 0;
    long m300 = 0; long m308 = 0; long m310 = 0; char _318[8]; StepsPart<4> m320; Countdown m460; Countdown m468; Countdown m470; char _478[8]; long m480 = 0;
    long m488 = 0; short m490 = 0; char _492[2]; Countdown m494; char m49c = 0; char _49d[3]; char m4a0[0xf] = {}; char m4af = 1; int m4b0 = 0; char m4b4 = 0;
    char _4b5[11]; long m4c0 = 0; long m4c8 = 0; long m4d0 = 0; char m4d8 = 0; char _4d9[3]; int m4dc = 0;
};
__attribute__((used)) C_bc8dc0::C_bc8dc0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1000; }

struct C_bd17e0 : Resident<0x2a8> {
    C_bd17e0(const LevelArg& arg); ~C_bd17e0() override;
    long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; long m2e8 = 0; long m2f0 = 0; long m2f8 = 0;
    long m300 = 0; long m308 = 0; long m310 = 0; long m318 = 0; long m320 = 0; char _328[8]; StepsPart<6> m330; int m4e0 = (int)0xbf800000; short m4e4 = 0;
    short m4e6 = -1; int m4e8 = (int)0xbf800000; short m4ec = 0; short m4ee = -1; long m4f0 = 0; long m4f8 = 0; long m500 = 0; long m508 = 0; short m510 = 0;
    char m512 = 0; char m513 = 2; int m514 = (int)0xbf800000; short m518 = 0; short m51a = -1; int m51c = 0; int m520 = (int)0xbf800000; short m524 = 0; short m526 = -1;
    long m528 = 0; long m530 = 0; int m538 = 0;
};
__attribute__((used)) C_bd17e0::C_bd17e0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_bf7550 : Resident<0x2a8> {
    C_bf7550(const LevelArg& arg); ~C_bf7550() override;
    char _2a8[8]; StepsPart<3> m2b0; std::shared_ptr<Thing> m3b0; std::shared_ptr<Thing> m3c0; nn::util::Vector3f m3d0 = nn::util::Vector3f::ConstantZero;
    nn::util::Vector3f m3e0 = nn::util::Vector3f::ConstantZero; char m3f0 = 0; char _3f1[15]; nn::util::Vector3f m400 = nn::util::Vector3f::ConstantZero;
    std::shared_ptr<Thing> m410; long m420 = 0; int m428 = -1; char _42c[4]; long m430 = 0; int m438 = -1;
};
__attribute__((used)) C_bf7550::C_bf7550(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_c25dd0 : Resident<0x2a8> {
    C_c25dd0(const LevelArg& arg); ~C_c25dd0() override;
    char _2a8[8]; StepsPart<4> m2b0; long m3f0 = 0; long m3f8 = 0; long m400 = 0; long m408 = 0; long m410 = 0; long m418 = 0; long m420 = 0; long m428 = 0;
    long m430 = 0; char m438[0xe] = {}; char _446[2]; int m448 = 0; char m44c = 0; char _44d[3]; long m450 = 0; long m458 = 0; long m460 = 0; int m468 = -1;
};
__attribute__((used)) C_c25dd0::C_c25dd0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_c4bc40 : Resident<0x2a8> {
    C_c4bc40(const LevelArg& arg); ~C_c4bc40() override;
    char _2a8[8]; StepsPart<3> m2b0; long m3b0 = 0; long m3b8 = 0; long m3c0 = 0; long m3c8 = 0; long m3d0 = 0; long m3d8 = 0; long m3e0 = 0; long m3e8 = 0;
    long m3f0 = 0; long m3f8 = 0; long m400 = 0; long m408 = 0; long m410 = 0; long m418 = 0; long m420 = 0; long m428 = 0; long m430 = 0; long m438 = 0; char m440 = 1;
    char _441[0x1f]; nn::util::Vector3f m460 = nn::util::Vector3f::ConstantZero; short m470 = 0; char _472[2]; int m474 = 0; int m478 = 0; char _47c[0x24];
    nn::util::Quaternion m4a0 = nn::util::Quaternion::ConstantIdentity; short m4b0 = 0; char _4b2[6]; long m4b8 = 0; long m4c0 = 0; long m4c8 = 0; int m4d0 = -1;
    char _4d4[4]; int m4d8 = 0; char m4dc = 0;
};
__attribute__((used)) C_c4bc40::C_c4bc40(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_c58ad0 : Resident<0x2a8> {
    C_c58ad0(const LevelArg& arg); ~C_c58ad0() override;
    char _2a8[8]; StepsPart<8> m2b0; int m4d0 = (int)0xbf800000; short m4d4 = 0; short m4d6 = -1; long m4d8 = 0; long m4e0 = 0; long m4e8 = 0; long m4f0 = 0;
    long m4f8 = 0; char m500[0xd] = {}; char _50d[3]; int m510 = (int)0xbf800000; short m514 = 0; short m516 = -1; int m518 = 0; char _51c[4]; long m520 = 0;
    long m528 = 0; long m530 = 0; long m538 = 0; long m540 = 0; long m548 = 0; long m550 = 0; long m558 = 0; long m560 = 0; long m568 = 0; long m570 = 0; short m578 = 0;
};
__attribute__((used)) C_c58ad0::C_c58ad0(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

struct C_c8bd90 : Resident<0x2a8> {
    C_c8bd90(const LevelArg& arg); ~C_c8bd90() override;
    char _2a8[8]; StepsPart<4> m2b0; long m3f0[14] = {}; nn::util::Vector3f m460 = nn::util::Vector3f::ConstantZero;
    nn::util::Vector3f m470 = nn::util::Vector3f::ConstantZero; long m480 = 0; char _488[8]; nn::util::Quaternion m490 = nn::util::Quaternion::ConstantIdentity;
    nn::util::Quaternion m4a0 = nn::util::Quaternion::ConstantIdentity; short m4b0 = 0; char _4b2[14]; nn::util::Vector3f m4c0 = nn::util::Vector3f::ConstantZero;
    struct F { F() { c = 0; d = 0; b = 0; a = 0; } long a; char b; int c; char d; } m4d0;
};
__attribute__((used)) C_c8bd90::C_c8bd90(const LevelArg& arg) : Resident<0x2a8>(arg) { mTraits |= 0x1001; }

// How a flat thing is shown; the game has one record for each, some two in a row. Only the number of frames is known (guess).
struct Look { float _0, _4; short mFrames; float _c, _10, _14; unsigned char _18[12]; float _24, _28; short _2c[2]; float _30; };
struct Shown : Resident<0x2a8> {
    Shown(const LevelArg& arg, const Look& look) : Resident<0x2a8>(arg), mLook(&look), m2b0(arg.settings._10) {
        mTraits |= 0x1001;
        mFrames = look.mFrames;
        mStep = mFrames ? 1.0f / mFrames : 0;
        m300 = 0;
    }
    ~Shown() override;
    const Look* mLook; int m2b0; long m2b8 = 0, m2c0 = 0, m2c8 = 0, m2d0 = 0; nn::util::Vector3f m2e0 = nn::util::Vector3f::ConstantZero;
    float m2f0 = 1.0f, m2f4 = 1.0f, m2f8 = 1.0f, mStep = -1.0f; short m300 = 0, mFrames = -1, m304 = 0;     // 0x2f0
};
static const Look cLook_a5e510 = { 0.158333f, 0.158333f, 300, 0.1f, 1.0f, 1.0f, { 2, 0, 255, 255, 15, 0, 1, 0, 0, 2, 0, 0 }, 1.0f, 1.0f, { 1, 7 }, 1.0f };
static const Look cLook_be9c30 = { 0.166667f, 0.033333f, 60, 0.459f, 1.0f, 1.0f, { 2, 0, 1, 1, 0, 0, 1, 0, 0, 2, 0, 0 }, 1.0f, 0.3f, { 1, 7 }, 1.0f };
static const Look cLook_b976c0 = { 0.166667f, 0.0f, 240, 0.25f, 1.0f, 1.0f, { 4, 0, 1, 1, 0, 0, 1, 1, 1, 2, 0, 0 }, 1.0f, 1.0f, { 1, 7 }, 1.653039e-38f };
static const Look cLook_c30e20[2] = {
    { 0.216667f, 0.0f, 240, 0.3f, 1.0f, 1.0f, { 2, 0, 1, 1, 0, 0, 1, 0, 1, 2, 0, 0 }, 1.0f, 1.0f, { 1, 7 }, 2.8e-44f },
    { 0.058333f, 0.0f, 240, 0.6f, 1.0f, 1.0f, { 2, 0, 1, 1, 0, 0, 1, 0, 1, 2, 0, 0 }, 2.0f, 1.0f, { 1, 7 }, 119304640.0f } };

struct C_a5e510 : Shown {
    C_a5e510(const LevelArg& arg); ~C_a5e510() override;
    long m308 = 0; long m310 = 0; long m318 = 0; long m320 = 0; short m328 = 0; bool m32a; float m32c;
};
__attribute__((used)) C_a5e510::C_a5e510(const LevelArg& arg) : Shown(arg, cLook_a5e510) { m32a = arg.settings.mValues[0].mInt == 1; m32c = m32a ? arg.settings.mValues[1].mFloat : 0; }

struct C_be9c30 : Shown {
    C_be9c30(const LevelArg& arg); ~C_be9c30() override;
    long m308 = 0; long m310 = 0; long m318 = 0; long m320 = 0; char m328 = 0; float m32c[5] = {}; StepsPart<5> m340; Countdown m4b0; char _4b8[0x28]; Countdown m4e0;
    short m4e8 = 0;
};
__attribute__((used)) C_be9c30::C_be9c30(const LevelArg& arg) : Shown(arg, cLook_be9c30) { mTraits |= 0x1001; }

struct C_b976c0 : Shown {
    C_b976c0(const LevelArg& arg); ~C_b976c0() override;
    StepsPart<4> m310; Countdown m450; long m458 = 0; long m460 = 0; long m468 = 0; long m470 = 0; long m478 = 0; long m480 = 0; long m488 = 0; long m490 = 0;
};
__attribute__((used)) C_b976c0::C_b976c0(const LevelArg& arg) : Shown(arg, cLook_b976c0) {}

struct C_c30e20 : Shown {
    C_c30e20(const LevelArg& arg); ~C_c30e20() override;
    long m308 = 0; long m310 = 0; char m318 = 2; StepsPart<3> m320; char m420 = 3; Countdown m424; short m42c = 0;
};
__attribute__((used)) C_c30e20::C_c30e20(const LevelArg& arg) : Shown(arg, arg.settings.mValues[0].mBool ? cLook_c30e20[1] : cLook_c30e20[0]) {}
}
// family 0x004f790 _ZN3per7C_4f790C2ERKNS_8LevelArgE
// family 0x013f9d0 _ZN3per8C_13f9d0C2ERKNS_8LevelArgE
// family 0x09fee10 _ZN3per8C_9fee10C2ERKNS_8LevelArgERK8TextPart
// family 0x0a60cd0 _ZN3per8C_a60cd0C2ERKNS_8LevelArgE
// family 0x0a63eb0 _ZN3per8C_a63eb0C2ERKNS_8LevelArgE
// family 0x0a6f2d0 _ZN3per8C_a6f2d0C2ERKNS_8LevelArgE
// family 0x0a7ab60 _ZN3per8C_a7ab60C2ERKNS_8LevelArgE
// family 0x0a82fa0 _ZN3per8C_a82fa0C2ERKNS_8LevelArgE
// family 0x0aa28e0 _ZN3per8C_aa28e0C2ERKNS_8LevelArgE
// family 0x0ab4df0 _ZN3per8C_ab4df0C2ERKNS_8LevelArgE
// family 0x0abea90 _ZN3per8C_abea90C2ERKNS_8LevelArgE
// family 0x0ac9570 _ZN3per8C_ac9570C2ERKNS_8LevelArgE
// family 0x0ad20f0 _ZN3per8C_ad20f0C2ERKNS_8LevelArgE
// family 0x0aebfd0 _ZN3per8C_aebfd0C2ERKNS_8LevelArgE
// family 0x0af3b70 _ZN3per8C_af3b70C2ERKNS_8LevelArgE
// family 0x0af7090 _ZN3per8C_af7090C2ERKNS_8LevelArgE
// family 0x0afea70 _ZN3per8C_afea70C2ERKNS_8LevelArgE
// family 0x0b1cd20 _ZN3per8C_b1cd20C2ERKNS_8LevelArgE
// family 0x0b34d20 _ZN3per8C_b34d20C2ERKNS_8LevelArgE
// family 0x0b69430 _ZN3per8C_b69430C2ERKNS_8LevelArgE
// family 0x0b6dc30 _ZN3per8C_b6dc30C2ERKNS_8LevelArgE
// family 0x0b7cd60 _ZN3per8C_b7cd60C2ERKNS_8LevelArgE
// family 0x0bb1110 _ZN3per8C_bb1110C2ERKNS_8LevelArgE
// family 0x0bc8dc0 _ZN3per8C_bc8dc0C2ERKNS_8LevelArgE
// family 0x0bd17e0 _ZN3per8C_bd17e0C2ERKNS_8LevelArgE
// family 0x0bf7550 _ZN3per8C_bf7550C2ERKNS_8LevelArgE
// family 0x0c25dd0 _ZN3per8C_c25dd0C2ERKNS_8LevelArgE
// family 0x0c4bc40 _ZN3per8C_c4bc40C2ERKNS_8LevelArgE
// family 0x0c58ad0 _ZN3per8C_c58ad0C2ERKNS_8LevelArgE
// family 0x0c8bd90 _ZN3per8C_c8bd90C2ERKNS_8LevelArgE
// family 0x0a5e510 _ZN3per8C_a5e510C2ERKNS_8LevelArgE
// family 0x0be9c30 _ZN3per8C_be9c30C2ERKNS_8LevelArgE
// family 0x0b976c0 _ZN3per8C_b976c0C2ERKNS_8LevelArgE
// family 0x0c30e20 _ZN3per8C_c30e20C2ERKNS_8LevelArgE
