// Destructors: plain. Written by tools/gen_dtors.py.
// What a class holds is read from what its destructor destroys; members are named after their offsets, and names and gaps are not known.
#include <functional>
#include <memory>
#include <vector>
namespace per {
#define ALWAYS __attribute__((always_inline))
template <int Rare> struct Own { virtual ~Own(); };             // Rare: such pointers were usually not set (config/profile.csv)
template <int Rare> struct Raw { char _0; };
template <int Use> struct Call;             // the argument of a function object; says how often it was set and how it was stored
void drop(void* first) noexcept;
inline void ended() {}               // an empty body would let the compiler leave out the table
template <int Level> struct Set;         // what a pointer points to; the level says how often it was set (config/profile.csv)
struct D1_7880 { ~D1_7880(); std::unique_ptr<Own<1>> m0; std::unique_ptr<Own<1>> m8; std::unique_ptr<Own<1>> m10; std::unique_ptr<Own<1>> m18; std::unique_ptr<Own<1>> m20; std::unique_ptr<Own<1>> m28; std::unique_ptr<Own<1>> m30; std::unique_ptr<Own<1>> m38; std::unique_ptr<Own<1>> m40; std::unique_ptr<Own<1>> m48; std::unique_ptr<Own<1>> m50; std::unique_ptr<Own<1>> m58; std::unique_ptr<Own<1>> m60; std::unique_ptr<Own<1>> m68; std::unique_ptr<Own<1>> m70; };
struct P1_7ab0 { ~P1_7ab0(); long _0; };
struct P2_7ab0 { ~P2_7ab0(); long _0; };
struct P3_7ab0 { ~P3_7ab0(); long _0; };
struct L4_7ab0 { void* _0; ~L4_7ab0() { drop(_0); } };
struct D5_7ab0 { ~D5_7ab0(); char _0[0x10]; L4_7ab0 m10; char _18[0x8]; P3_7ab0 m20; char _28[0x20]; P2_7ab0 m48; char _50[0x28]; P1_7ab0 m78; };
struct L1_7d20 { void* _0; ~L1_7d20() { drop(_0); } };
struct D2_7d20 { ~D2_7d20(); std::unique_ptr<Raw<0>> m0; char _8[0x8]; L1_7d20 m10; };
struct D1_1cf70 { ~D1_1cf70(); std::shared_ptr<Set<10>> m0; std::shared_ptr<Set<10>> m10; std::shared_ptr<Set<10>> m20; std::shared_ptr<Set<10>> m30; std::shared_ptr<Set<10>> m40; std::shared_ptr<Set<10>> m50; std::shared_ptr<Set<10>> m60; std::shared_ptr<Set<10>> m70; };
struct D1_25f90 { ~D1_25f90(); char _0[0x30]; std::shared_ptr<int> m30; };
struct D1_266e0 { virtual ~D1_266e0(); std::shared_ptr<Set<10>> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<10>> m28; std::shared_ptr<Set<0>> m38; char _48[0x8]; std::shared_ptr<Set<10>> m50; std::shared_ptr<Set<10>> m60; };
struct P1_319f0 { ~P1_319f0(); long _0; };
struct P2_319f0 { ~P2_319f0(); long _0; };
struct P3_319f0 { ~P3_319f0(); long _0; };
struct D4_319f0 { ~D4_319f0(); char _0[0x18]; std::shared_ptr<Set<0>> m18; char _28[0x18]; P3_319f0 m40; char _48[0x38]; P2_319f0 m80; char _88[0x78]; P1_319f0 m100; char _108[0x78]; std::shared_ptr<Set<10>> m180; std::shared_ptr<Set<1>> m190; char _1a0[0x40]; std::weak_ptr<int> m1e0; };
struct D1_3d2d0 { virtual ~D1_3d2d0(); std::weak_ptr<int> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<20>> m28; std::shared_ptr<Set<0>> m38; };
struct D1_3d670 { ~D1_3d670(); char _0[0x8]; std::weak_ptr<int> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<10>> m28; std::shared_ptr<Set<10>> m38; };
struct B1_41300 { virtual ~B1_41300(); char _[0x2a0]; };
struct D2_41300 : B1_41300 { ~D2_41300() override; std::shared_ptr<Set<10>> m2a8; };
struct P1_4f9f0 { ~P1_4f9f0(); long _0; };
struct P2_4f9f0 { ~P2_4f9f0(); long _0; };
struct P3_4f9f0 { ~P3_4f9f0(); long _0; };
struct P4_4f9f0 { ~P4_4f9f0(); long _0; };
struct L5_4f9f0 { void* _0; ~L5_4f9f0() { drop(_0); } };
struct P6_4f9f0 { virtual ~P6_4f9f0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B7_4f9f0 { virtual ~B7_4f9f0(); char _[0x2a8]; };
struct D8_4f9f0 : B7_4f9f0 { ~D8_4f9f0() override; P6_4f9f0 m2b0; char _2f0[0x100]; std::shared_ptr<Set<10>> m3f0; char _400[0x8]; L5_4f9f0 m408; std::shared_ptr<Set<11>> m410; std::weak_ptr<int> m420; std::weak_ptr<int> m430; P4_4f9f0 m440; char _448[0x10]; P3_4f9f0 m458; char _460[0x10]; P2_4f9f0 m470; char _478[0x10]; P1_4f9f0 m488; };
struct D1_55fa0 { virtual ~D1_55fa0(); char _8[0x8]; std::weak_ptr<int> m10; std::weak_ptr<int> m20; };
struct D1_56140 { ~D1_56140(); char _0[0x10]; std::weak_ptr<int> m10; std::weak_ptr<int> m20; };
struct D1_576a0 { virtual ~D1_576a0(); char _8[0x8]; std::weak_ptr<int> m10; std::shared_ptr<Set<10>> m20; std::shared_ptr<Set<20>> m30; std::shared_ptr<Set<0>> m40; };
struct D1_57a40 { ~D1_57a40(); char _0[0x10]; std::weak_ptr<int> m10; std::shared_ptr<Set<10>> m20; std::shared_ptr<Set<10>> m30; std::shared_ptr<Set<10>> m40; };
struct P1_5e410 { virtual ~P1_5e410() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B2_5e410 { virtual ~B2_5e410(); char _[0x2a0]; };
struct D3_5e410 : B2_5e410 { ~D3_5e410() override; std::shared_ptr<Set<16>> m2a8; std::shared_ptr<Set<16>> m2b8; std::shared_ptr<Set<0>> m2c8; char _2d8[0x8]; P1_5e410 m2e0; char _320[0xd0]; std::weak_ptr<Set<13>> m3f0; };
struct B1_62e50 { virtual ~B1_62e50(); char _[0x2a0]; };
struct D2_62e50 : B1_62e50 { ~D2_62e50() override; std::shared_ptr<Set<10>> m2a8; std::weak_ptr<int> m2b8; };
struct P1_64800 { virtual ~P1_64800() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B2_64800 { virtual ~B2_64800(); char _[0x2a8]; };
struct D3_64800 : B2_64800 { ~D3_64800() override; P1_64800 m2b0; char _2f0[0xa0]; std::shared_ptr<Set<10>> m390; };
struct B1_6fd00 { virtual ~B1_6fd00(); char _[0x2a0]; };
struct D2_6fd00 : B1_6fd00 { ~D2_6fd00() override; std::shared_ptr<Set<10>> m2a8; std::shared_ptr<Set<10>> m2b8; std::shared_ptr<Set<0>> m2c8; };
struct P1_78400 { ~P1_78400(); long _0; };
struct P2_78400 { ~P2_78400(); long _0; };
struct P3_78400 { ~P3_78400(); long _0; };
struct P4_78400 { ~P4_78400(); long _0; };
struct B5_78400 { virtual ~B5_78400(); char _[0x2b8]; };
struct D6_78400 : B5_78400 { ~D6_78400() override; P4_78400 m2c0; char _2c8[0x18]; P3_78400 m2e0; char _2e8[0x10]; P2_78400 m2f8; char _300[0x10]; P1_78400 m310; };
struct D1_79ac0 { virtual ~D1_79ac0(); std::weak_ptr<int> m8; std::shared_ptr<Set<10>> m18; };
struct B1_80920 { virtual ~B1_80920(); char _[0x2a0]; };
struct D2_80920 : B1_80920 { ~D2_80920() override; std::shared_ptr<Set<10>> m2a8; std::shared_ptr<Set<10>> m2b8; std::shared_ptr<Set<10>> m2c8; };
struct B1_84880 { virtual ~B1_84880(); char _[0x2a0]; };
struct D2_84880 : B1_84880 { ~D2_84880() override; std::shared_ptr<Set<0>> m2a8; std::shared_ptr<Set<10>> m2b8; };
struct P1_88650 { virtual ~P1_88650() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B2_88650 { virtual ~B2_88650(); char _[0x2a0]; };
struct D3_88650 : B2_88650 { ~D3_88650() override; std::shared_ptr<Set<11>> m2a8; std::shared_ptr<Set<12>> m2b8; std::shared_ptr<Set<16>> m2c8; std::shared_ptr<Set<1>> m2d8; std::shared_ptr<Set<2>> m2e8; char _2f8[0x8]; P1_88650 m300; char _340[0x148]; std::shared_ptr<Set<15>> m488; };
struct B1_9a400 { virtual ~B1_9a400(); char _[0x58]; };
struct D2_9a400 : B1_9a400 { ~D2_9a400() override; std::function<void(Call<1>)> m60; std::function<void(Call<1>)> m90; std::function<void(Call<1>)> mc0; };
struct P1_9c5c0 { ~P1_9c5c0(); long _0; };
struct P2_9c5c0 { ~P2_9c5c0(); long _0; };
struct B3_9c5c0 { ~B3_9c5c0(); char _[0x98]; };
struct D4_9c5c0 : B3_9c5c0 { ~D4_9c5c0(); P2_9c5c0 m98; char _a0[0xa0]; P1_9c5c0 m140; };
struct P1_aa030 { ~P1_aa030(); long _0; };
struct B2_aa030 { virtual ~B2_aa030(); char _[0x148]; };
struct D3_aa030 : B2_aa030 { ~D3_aa030() override; P1_aa030 m150; };
struct P1_b9f00 { ~P1_b9f00(); long _0; };
struct B2_b9f00 { virtual ~B2_b9f00(); char _[0x148]; };
struct A3_b9f00 : B2_b9f00 { ~A3_b9f00() { ended(); }; P1_b9f00 m150; };
struct P4_b9f00 { virtual ~P4_b9f00() { ended(); }; char _8[0x58]; std::weak_ptr<int> m60; std::weak_ptr<int> m70; };
struct P5_b9f00 { ~P5_b9f00(); long _0; };
struct D6_b9f00 : A3_b9f00 { ~D6_b9f00(); char _158[0x1f8]; P5_b9f00 m350; char _358[0x58]; P4_b9f00 m3b0; };
struct P1_bd6c0 { ~P1_bd6c0(); long _0; };
struct B2_bd6c0 { ~B2_bd6c0(); char _[0x50]; };
struct D3_bd6c0 : B2_bd6c0 { ~D3_bd6c0(); P1_bd6c0 m50; };
struct D1_bd6f0 { ~D1_bd6f0(); std::shared_ptr<int> m0; std::shared_ptr<int> m10; std::shared_ptr<int> m20; std::shared_ptr<int> m30; std::shared_ptr<int> m40; };
struct D1_c7f00 { virtual ~D1_c7f00(); char _8[0x58]; std::weak_ptr<Set<10>> m60; std::weak_ptr<int> m70; };
struct B1_c91e0 { virtual ~B1_c91e0(); char _[0x50]; };
struct D2_c91e0 : B1_c91e0 { ~D2_c91e0() override; std::weak_ptr<int> m58; };
struct D1_cd3e0 { virtual ~D1_cd3e0(); char _8[0x8]; std::weak_ptr<int> m10; std::weak_ptr<int> m20; std::vector<Raw<0>> m30; };
struct D1_cec90 { ~D1_cec90(); std::shared_ptr<Set<10>> m0; };
struct P1_d2980 { ~P1_d2980(); long _0; };
struct P2_d2980 { ~P2_d2980(); long _0; };
struct P3_d2980 { ~P3_d2980(); long _0; };
struct P4_d2980 { ~P4_d2980(); long _0; };
struct P5_d2980 { ~P5_d2980(); long _0; };
struct P6_d2980 { ~P6_d2980(); long _0; };
struct P7_d2980 { ~P7_d2980(); long _0; };
struct P8_d2980 { ~P8_d2980(); long _0; };
struct D9_d2980 { ~D9_d2980(); std::weak_ptr<Set<10>> m0; std::weak_ptr<Set<10>> m10; P8_d2980 m20; char _28[0x1d88]; std::weak_ptr<Set<10>> m1db0; std::weak_ptr<Set<10>> m1dc0; P7_d2980 m1dd0; char _1dd8[0x1d88]; std::weak_ptr<Set<10>> m3b60; std::weak_ptr<Set<10>> m3b70; P6_d2980 m3b80; char _3b88[0x1d88]; std::weak_ptr<Set<10>> m5910; std::weak_ptr<Set<10>> m5920; P5_d2980 m5930; char _5938[0x1d88]; std::weak_ptr<Set<10>> m76c0; std::weak_ptr<Set<10>> m76d0; P4_d2980 m76e0; char _76e8[0x1d88]; std::weak_ptr<int> m9470; std::weak_ptr<int> m9480; P3_d2980 m9490; char _9498[0x1d88]; std::weak_ptr<int> mb220; std::weak_ptr<int> mb230; P2_d2980 mb240; char _b248[0x1d88]; std::weak_ptr<int> mcfd0; std::weak_ptr<int> mcfe0; P1_d2980 mcff0; };
struct D1_d2c90 { ~D1_d2c90(); std::weak_ptr<Set<10>> m0; std::weak_ptr<Set<10>> m10; char _20[0x390]; std::weak_ptr<Set<10>> m3b0; std::weak_ptr<Set<10>> m3c0; char _3d0[0x390]; std::weak_ptr<Set<10>> m760; std::weak_ptr<Set<10>> m770; char _780[0x390]; std::weak_ptr<Set<10>> mb10; std::weak_ptr<Set<10>> mb20; char _b30[0x390]; std::weak_ptr<Set<10>> mec0; std::weak_ptr<Set<10>> med0; char _ee0[0x390]; std::weak_ptr<Set<10>> m1270; std::weak_ptr<Set<10>> m1280; char _1290[0x390]; std::weak_ptr<Set<10>> m1620; std::weak_ptr<Set<10>> m1630; char _1640[0x390]; std::weak_ptr<Set<10>> m19d0; std::weak_ptr<Set<10>> m19e0; };
struct B1_d94d0 { virtual ~B1_d94d0(); char _[0x140]; };
struct D2_d94d0 : B1_d94d0 { ~D2_d94d0() override; std::shared_ptr<Set<10>> m148; std::shared_ptr<Set<10>> m158; std::shared_ptr<Set<10>> m168; std::shared_ptr<Set<10>> m178; std::shared_ptr<Set<10>> m188; std::shared_ptr<Set<10>> m198; };
struct D1_f6810 { virtual ~D1_f6810(); std::weak_ptr<Set<10>> m8; };
struct B1_121780 { virtual ~B1_121780(); char _[0x148]; };
struct D2_121780 : B1_121780 { ~D2_121780() override; std::function<void(Call<18>)> m150; };
struct B1_1236a0 { virtual ~B1_1236a0(); char _[0x50]; };
struct D2_1236a0 : B1_1236a0 { ~D2_1236a0() override; std::shared_ptr<Set<0>> m58; char _68[0x8]; std::function<void(Call<18>)> m70; };
struct P1_12d690 { ~P1_12d690(); long _0; };
struct P2_12d690 { ~P2_12d690(); long _0; };
struct B3_12d690 { virtual ~B3_12d690(); char _[0x50]; };
struct D4_12d690 : B3_12d690 { ~D4_12d690() override; std::weak_ptr<int> m58; char _68[0x8]; P2_12d690 m70; char _78[0x50]; P1_12d690 mc8; char _d0[0x50]; std::function<void(Call<9>)> m120; };
struct B1_135f20 { virtual ~B1_135f20(); char _[0x140]; };
struct D2_135f20 : B1_135f20 { ~D2_135f20() override; std::weak_ptr<int> m148; };
struct P1_13fab0 { ~P1_13fab0(); long _0; };
struct B2_13fab0 { virtual ~B2_13fab0(); char _[0x2a0]; };
struct D3_13fab0 : B2_13fab0 { ~D3_13fab0() override; std::shared_ptr<Set<0>> m2a8; char _2b8[0x8]; P1_13fab0 m2c0; char _2c8[0x58]; std::shared_ptr<Set<1>> m320; std::shared_ptr<Set<1>> m330; std::shared_ptr<Set<2>> m340; std::shared_ptr<Set<3>> m350; std::shared_ptr<Set<10>> m360; std::shared_ptr<Set<10>> m370; };
struct D1_144720 { ~D1_144720(); char _0[0x8]; std::weak_ptr<int> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<20>> m28; std::shared_ptr<Set<10>> m38; std::shared_ptr<Set<20>> m48; std::shared_ptr<Set<0>> m58; };
struct D1_14a410 { ~D1_14a410(); std::shared_ptr<Set<0>> m0; std::shared_ptr<Set<0>> m10; char _20[0x10]; std::shared_ptr<Set<1>> m30; std::shared_ptr<Set<10>> m40; std::shared_ptr<Set<2>> m50; };
struct D1_158860 { ~D1_158860(); std::function<void(Call<9>)> m0; std::function<void(Call<9>)> m30; std::function<void(Call<9>)> m60; std::function<void(Call<9>)> m90; std::function<void(Call<9>)> mc0; std::function<void(Call<9>)> mf0; std::function<void(Call<9>)> m120; };
struct D1_159eb0 { ~D1_159eb0(); std::shared_ptr<Set<20>> m0; std::shared_ptr<Set<20>> m10; std::shared_ptr<Set<20>> m20; std::shared_ptr<Set<20>> m30; std::shared_ptr<Set<20>> m40; std::shared_ptr<Set<20>> m50; std::shared_ptr<Set<20>> m60; std::shared_ptr<Set<20>> m70; std::shared_ptr<Set<20>> m80; std::shared_ptr<Set<20>> m90; std::shared_ptr<Set<20>> ma0; std::shared_ptr<Set<20>> mb0; std::shared_ptr<Set<20>> mc0; std::shared_ptr<Set<20>> md0; std::shared_ptr<Set<20>> me0; std::shared_ptr<Set<0>> mf0; };
struct L1_15f300 { void* _0; ~L1_15f300() { drop(_0); } };
struct P2_15f300 { ~P2_15f300(); long _0; };
struct P3_15f300 { ~P3_15f300(); long _0; };
struct L4_15f300 { void* _0; ~L4_15f300() { drop(_0); } };
struct P5_15f300 { virtual ~P5_15f300() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct P6_15f300 { ~P6_15f300(); long _0; };
struct L7_15f300 { void* _0; ~L7_15f300() { drop(_0); } };
struct B8_15f300 { virtual ~B8_15f300(); char _[0xff0]; };
struct D9_15f300 : B8_15f300 { ~D9_15f300() override; L7_15f300 mff8; std::shared_ptr<Set<0>> m1000; char _1010[0x20]; std::shared_ptr<Set<10>> m1030; P6_15f300 m1040; char _1048[0xf8]; std::shared_ptr<Set<11>> m1140; std::shared_ptr<Set<15>> m1150; std::shared_ptr<Set<11>> m1160; std::shared_ptr<Set<11>> m1170; std::shared_ptr<Set<11>> m1180; std::shared_ptr<Set<1>> m1190; P5_15f300 m11a0; char _11e0[0x2d8]; std::shared_ptr<Set<1>> m14b8; std::shared_ptr<Set<13>> m14c8; char _14d8[0x8]; L4_15f300 m14e0; P3_15f300 m14e8; char _14f0[0xc8]; P2_15f300 m15b8; char _15c0[0x48]; L1_15f300 m1608; };
struct P1_17cb80 { virtual ~P1_17cb80() { ended(); }; char _8[0x8]; std::function<void(Call<28>)> m10; };
struct D2_17cb80 { ~D2_17cb80(); char _0[0x10]; P1_17cb80 m10; char _50[0x100]; std::shared_ptr<Set<25>> m150; std::shared_ptr<Set<6>> m160; std::shared_ptr<Set<20>> m170; std::shared_ptr<Set<3>> m180; };
struct D1_17ccf0 { ~D1_17ccf0(); std::shared_ptr<Set<20>> m0; std::shared_ptr<Set<20>> m10; std::shared_ptr<Set<20>> m20; std::shared_ptr<Set<20>> m30; std::shared_ptr<Set<20>> m40; std::shared_ptr<Set<20>> m50; std::shared_ptr<Set<20>> m60; std::shared_ptr<Set<20>> m70; std::shared_ptr<Set<20>> m80; std::shared_ptr<Set<0>> m90; };
struct D1_188c60 { ~D1_188c60(); std::shared_ptr<Set<20>> m0; std::shared_ptr<Set<20>> m10; std::shared_ptr<Set<20>> m20; std::shared_ptr<Set<20>> m30; std::shared_ptr<Set<20>> m40; std::shared_ptr<Set<20>> m50; std::shared_ptr<Set<20>> m60; std::shared_ptr<Set<20>> m70; std::shared_ptr<Set<20>> m80; std::shared_ptr<Set<20>> m90; std::shared_ptr<Set<0>> ma0; };
struct P1_18c370 { ~P1_18c370(); long _0; };
struct P2_18c370 { ~P2_18c370(); long _0; };
struct P3_18c370 { ~P3_18c370(); long _0; };
struct P4_18c370 { ~P4_18c370(); long _0; };
struct P5_18c370 { ~P5_18c370(); long _0; };
struct L6_18c370 { void* _0; ~L6_18c370() { drop(_0); } };
struct P7_18c370 { virtual ~P7_18c370() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct P8_18c370 { ~P8_18c370(); long _0; };
struct L9_18c370 { void* _0; ~L9_18c370() { drop(_0); } };
struct B10_18c370 { virtual ~B10_18c370(); char _[0xff0]; };
struct D11_18c370 : B10_18c370 { ~D11_18c370() override; L9_18c370 mff8; std::shared_ptr<Set<0>> m1000; std::shared_ptr<Set<1>> m1010; std::shared_ptr<Set<10>> m1020; P8_18c370 m1030; char _1038[0xa8]; std::shared_ptr<Set<11>> m10e0; std::shared_ptr<Set<11>> m10f0; std::shared_ptr<Set<11>> m1100; std::shared_ptr<Set<2>> m1110; std::shared_ptr<Set<2>> m1120; char _1130[0x20]; P7_18c370 m1150; char _1190[0x3b0]; std::shared_ptr<Set<2>> m1540; std::shared_ptr<Set<11>> m1550; char _1560[0x8]; L6_18c370 m1568; P5_18c370 m1570; char _1578[0xf0]; P4_18c370 m1668; char _1670[0x40]; P3_18c370 m16b0; char _16b8[0x10]; P2_18c370 m16c8; char _16d0[0x18]; std::vector<Raw<0>> m16e8; P1_18c370 m1700; char _1708[0x10]; std::vector<Raw<0>> m1718; };
struct P1_1a5400 { ~P1_1a5400(); long _0; };
struct P2_1a5400 { ~P2_1a5400(); long _0; };
struct P3_1a5400 { virtual ~P3_1a5400() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B4_1a5400 { virtual ~B4_1a5400(); char _[0xfe8]; };
struct D5_1a5400 : B4_1a5400 { ~D5_1a5400() override; P3_1a5400 mff0; char _1030[0x4c0]; std::shared_ptr<Set<11>> m14f0; std::shared_ptr<Set<0>> m1500; std::shared_ptr<Set<10>> m1510; P2_1a5400 m1520; char _1528[0x68]; std::shared_ptr<Set<12>> m1590; std::shared_ptr<Set<12>> m15a0; std::shared_ptr<Set<12>> m15b0; std::shared_ptr<Set<12>> m15c0; std::shared_ptr<Set<1>> m15d0; std::shared_ptr<Set<12>> m15e0; std::shared_ptr<Set<1>> m15f0; std::shared_ptr<Set<11>> m1600; std::shared_ptr<Set<11>> m1610; char _1620[0x8]; P1_1a5400 m1628; };
struct D1_1aecb0 { ~D1_1aecb0(); std::shared_ptr<Set<20>> m0; std::shared_ptr<Set<20>> m10; std::shared_ptr<Set<20>> m20; std::shared_ptr<Set<20>> m30; std::shared_ptr<Set<20>> m40; std::shared_ptr<Set<20>> m50; std::shared_ptr<Set<0>> m60; };
struct L1_1b1800 { void* _0; ~L1_1b1800() { drop(_0); } };
struct P2_1b1800 { virtual ~P2_1b1800() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B3_1b1800 { virtual ~B3_1b1800(); char _[0xfe8]; };
struct D4_1b1800 : B3_1b1800 { ~D4_1b1800() override; P2_1b1800 mff0; char _1030[0x2c0]; std::shared_ptr<Set<0>> m12f0; std::shared_ptr<Set<10>> m1300; char _1310[0x8]; L1_1b1800 m1318; std::shared_ptr<Set<11>> m1320; std::shared_ptr<Set<1>> m1330; std::shared_ptr<Set<11>> m1340; std::shared_ptr<Set<1>> m1350; std::shared_ptr<Set<10>> m1360; std::shared_ptr<Set<10>> m1370; std::shared_ptr<Set<10>> m1380; std::shared_ptr<Set<10>> m1390; };
struct P1_1bb040 { ~P1_1bb040(); long _0; };
struct L2_1bb040 { void* _0; ~L2_1bb040() { drop(_0); } };
struct P3_1bb040 { virtual ~P3_1bb040() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B4_1bb040 { virtual ~B4_1bb040(); char _[0xfe8]; };
struct D5_1bb040 : B4_1bb040 { ~D5_1bb040() override; P3_1bb040 mff0; char _1030[0x3a8]; std::shared_ptr<Set<0>> m13d8; std::shared_ptr<Set<10>> m13e8; char _13f8[0x8]; L2_1bb040 m1400; std::shared_ptr<Set<11>> m1408; std::shared_ptr<Set<1>> m1418; std::shared_ptr<Set<11>> m1428; std::shared_ptr<Set<1>> m1438; std::shared_ptr<Set<1>> m1448; std::shared_ptr<Set<10>> m1458; std::shared_ptr<Set<10>> m1468; P1_1bb040 m1478; char _1480[0xa8]; std::shared_ptr<Set<11>> m1528; std::shared_ptr<Set<11>> m1538; std::shared_ptr<Set<11>> m1548; };
struct D1_1d2690 { ~D1_1d2690(); std::shared_ptr<Set<20>> m0; std::shared_ptr<Set<20>> m10; std::shared_ptr<Set<20>> m20; std::shared_ptr<Set<20>> m30; std::shared_ptr<Set<20>> m40; std::shared_ptr<Set<20>> m50; std::shared_ptr<Set<20>> m60; std::shared_ptr<Set<20>> m70; std::shared_ptr<Set<20>> m80; std::shared_ptr<Set<20>> m90; std::shared_ptr<Set<20>> ma0; std::shared_ptr<Set<0>> mb0; };
struct L1_1dd8a0 { void* _0; ~L1_1dd8a0() { drop(_0); } };
struct P2_1dd8a0 { virtual ~P2_1dd8a0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B3_1dd8a0 { virtual ~B3_1dd8a0(); char _[0xfe8]; };
struct D4_1dd8a0 : B3_1dd8a0 { ~D4_1dd8a0() override; std::shared_ptr<Set<10>> mff0; std::shared_ptr<Set<10>> m1000; P2_1dd8a0 m1010; char _1050[0x370]; std::shared_ptr<Set<0>> m13c0; std::shared_ptr<Set<10>> m13d0; char _13e0[0x8]; L1_1dd8a0 m13e8; std::shared_ptr<Set<11>> m13f0; std::shared_ptr<Set<1>> m1400; std::shared_ptr<Set<11>> m1410; std::shared_ptr<Set<1>> m1420; std::shared_ptr<Set<11>> m1430; std::shared_ptr<Set<11>> m1440; std::shared_ptr<Set<1>> m1450; };
struct L1_1e9be0 { void* _0; ~L1_1e9be0() { drop(_0); } };
struct P2_1e9be0 { virtual ~P2_1e9be0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B3_1e9be0 { virtual ~B3_1e9be0(); char _[0xfe8]; };
struct D4_1e9be0 : B3_1e9be0 { ~D4_1e9be0() override; std::shared_ptr<Set<10>> mff0; std::shared_ptr<Set<10>> m1000; std::shared_ptr<Set<10>> m1010; std::shared_ptr<Set<10>> m1020; P2_1e9be0 m1030; char _1070[0x3b8]; std::shared_ptr<Set<0>> m1428; std::shared_ptr<Set<10>> m1438; char _1448[0x8]; L1_1e9be0 m1450; std::shared_ptr<Set<11>> m1458; std::shared_ptr<Set<1>> m1468; std::shared_ptr<Set<11>> m1478; std::shared_ptr<Set<1>> m1488; std::shared_ptr<Set<10>> m1498; std::shared_ptr<Set<10>> m14a8; };
struct L1_229210 { void* _0; ~L1_229210() { drop(_0); } };
struct P2_229210 { virtual ~P2_229210() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B3_229210 { virtual ~B3_229210(); char _[0xfe8]; };
struct D4_229210 : B3_229210 { ~D4_229210() override; P2_229210 mff0; char _1030[0x2c8]; std::shared_ptr<Set<0>> m12f8; std::shared_ptr<Set<10>> m1308; char _1318[0x8]; L1_229210 m1320; std::shared_ptr<Set<11>> m1328; std::shared_ptr<Set<1>> m1338; std::shared_ptr<Set<11>> m1348; std::shared_ptr<Set<1>> m1358; std::shared_ptr<Set<10>> m1368; std::shared_ptr<Set<10>> m1378; std::shared_ptr<Set<10>> m1388; std::shared_ptr<Set<10>> m1398; };
struct D1_23be40 { ~D1_23be40(); std::shared_ptr<Set<20>> m0; std::shared_ptr<Set<20>> m10; std::shared_ptr<Set<20>> m20; std::shared_ptr<Set<20>> m30; std::shared_ptr<Set<20>> m40; std::shared_ptr<Set<20>> m50; std::shared_ptr<Set<20>> m60; std::shared_ptr<Set<20>> m70; std::shared_ptr<Set<0>> m80; };
struct P1_23f960 { ~P1_23f960(); long _0; };
struct P2_23f960 { ~P2_23f960(); long _0; };
struct P3_23f960 { virtual ~P3_23f960() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B4_23f960 { virtual ~B4_23f960(); char _[0xfe8]; };
struct D5_23f960 : B4_23f960 { ~D5_23f960() override; std::shared_ptr<Set<12>> mff0; std::shared_ptr<Set<0>> m1000; std::shared_ptr<Set<11>> m1010; std::shared_ptr<Set<11>> m1020; std::shared_ptr<Set<11>> m1030; std::shared_ptr<Set<11>> m1040; std::shared_ptr<Set<10>> m1050; std::shared_ptr<Set<12>> m1060; std::shared_ptr<Set<15>> m1070; std::shared_ptr<Set<1>> m1080; P3_23f960 m1090; char _10d0[0x3d0]; std::shared_ptr<Set<1>> m14a0; std::shared_ptr<Set<12>> m14b0; char _14c0[0x48]; std::shared_ptr<Set<1>> m1508; P2_23f960 m1518; char _1520[0x40]; P1_23f960 m1560; };
struct P1_24cde0 { virtual ~P1_24cde0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B2_24cde0 { virtual ~B2_24cde0(); char _[0xfe8]; };
struct D3_24cde0 : B2_24cde0 { ~D3_24cde0() override; P1_24cde0 mff0; char _1030[0x4a8]; std::shared_ptr<Set<0>> m14d8; std::shared_ptr<Set<10>> m14e8; std::shared_ptr<Set<1>> m14f8; std::shared_ptr<Set<10>> m1508; std::shared_ptr<Set<1>> m1518; std::shared_ptr<Set<10>> m1528; std::shared_ptr<Set<1>> m1538; std::shared_ptr<Set<10>> m1548; std::shared_ptr<Set<10>> m1558; std::shared_ptr<Set<10>> m1568; std::shared_ptr<Set<10>> m1578; std::shared_ptr<Set<10>> m1588; std::shared_ptr<Set<10>> m1598; };
struct P1_257f20 { virtual ~P1_257f20() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B2_257f20 { virtual ~B2_257f20(); char _[0xfe8]; };
struct D3_257f20 : B2_257f20 { ~D3_257f20() override; P1_257f20 mff0; char _1030[0x130]; std::shared_ptr<Set<0>> m1160; std::shared_ptr<Set<0>> m1170; std::shared_ptr<Set<10>> m1180; std::shared_ptr<Set<0>> m1190; char _11a0[0x38]; std::shared_ptr<Set<10>> m11d8; std::shared_ptr<Set<0>> m11e8; };
struct L1_2614b0 { void* _0; ~L1_2614b0() { drop(_0); } };
struct D2_2614b0 { virtual ~D2_2614b0(); char _8[0x8]; L1_2614b0 m10; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<20>> m28; std::shared_ptr<Set<0>> m38; };
struct L1_261840 { void* _0; ~L1_261840() { drop(_0); } };
struct D2_261840 { ~D2_261840(); char _0[0x10]; L1_261840 m10; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<10>> m28; std::shared_ptr<Set<10>> m38; };
struct P1_267ee0 { ~P1_267ee0(); long _0; };
struct L2_267ee0 { void* _0; ~L2_267ee0() { drop(_0); } };
struct P3_267ee0 { ~P3_267ee0(); long _0; };
struct L4_267ee0 { void* _0; ~L4_267ee0() { drop(_0); } };
struct P5_267ee0 { ~P5_267ee0(); long _0; };
struct P6_267ee0 { virtual ~P6_267ee0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B7_267ee0 { virtual ~B7_267ee0(); char _[0xfe8]; };
struct D8_267ee0 : B7_267ee0 { ~D8_267ee0() override; P6_267ee0 mff0; char _1030[0x2f0]; P5_267ee0 m1320; char _1328[0xf8]; std::shared_ptr<Set<0>> m1420; std::shared_ptr<Set<10>> m1430; char _1440[0x8]; L4_267ee0 m1448; std::shared_ptr<Set<11>> m1450; std::shared_ptr<Set<11>> m1460; std::shared_ptr<Set<1>> m1470; std::shared_ptr<Set<11>> m1480; std::shared_ptr<Set<1>> m1490; std::shared_ptr<Set<10>> m14a0; std::shared_ptr<Set<10>> m14b0; char _14c0[0x60]; P3_267ee0 m1520; char _1528[0x198]; std::shared_ptr<Set<10>> m16c0; std::shared_ptr<Set<10>> m16d0; std::shared_ptr<Set<10>> m16e0; std::shared_ptr<Set<10>> m16f0; std::shared_ptr<Set<10>> m1700; std::shared_ptr<Set<10>> m1710; char _1720[0x50]; L2_267ee0 m1770; P1_267ee0 m1778; };
struct D1_27a450 { ~D1_27a450(); std::shared_ptr<Set<20>> m0; std::shared_ptr<Set<20>> m10; std::shared_ptr<Set<20>> m20; std::shared_ptr<Set<20>> m30; std::shared_ptr<Set<0>> m40; };
struct P1_27da50 { ~P1_27da50(); long _0; };
struct L2_27da50 { void* _0; ~L2_27da50() { drop(_0); } };
struct P3_27da50 { ~P3_27da50(); long _0; };
struct P4_27da50 { ~P4_27da50(); long _0; };
struct L5_27da50 { void* _0; ~L5_27da50() { drop(_0); } };
struct P6_27da50 { virtual ~P6_27da50() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B7_27da50 { virtual ~B7_27da50(); char _[0xfe8]; };
struct D8_27da50 : B7_27da50 { ~D8_27da50() override; P6_27da50 mff0; char _1030[0x448]; L5_27da50 m1478; std::shared_ptr<Set<0>> m1480; std::shared_ptr<Set<0>> m1490; std::shared_ptr<Set<0>> m14a0; std::shared_ptr<Set<11>> m14b0; std::shared_ptr<Set<11>> m14c0; std::shared_ptr<Set<11>> m14d0; std::shared_ptr<Set<11>> m14e0; std::shared_ptr<Set<11>> m14f0; std::shared_ptr<Set<11>> m1500; std::shared_ptr<Set<11>> m1510; std::shared_ptr<Set<11>> m1520; std::shared_ptr<Set<11>> m1530; std::shared_ptr<Set<11>> m1540; std::shared_ptr<Set<11>> m1550; std::shared_ptr<Set<11>> m1560; std::shared_ptr<Set<1>> m1570; std::shared_ptr<Set<1>> m1580; std::shared_ptr<Set<1>> m1590; std::shared_ptr<Set<10>> m15a0; std::shared_ptr<Set<10>> m15b0; std::shared_ptr<Set<10>> m15c0; P4_27da50 m15d0; char _15d8[0x48]; P3_27da50 m1620; char _1628[0x68]; std::shared_ptr<Set<11>> m1690; char _16a0[0x90]; L2_27da50 m1730; P1_27da50 m1738; };
struct D1_28ef10 { virtual ~D1_28ef10(); char _8[0x28]; std::shared_ptr<Set<10>> m30; };
struct D1_2b5000 { ~D1_2b5000(); std::shared_ptr<Set<20>> m0; std::shared_ptr<Set<20>> m10; std::shared_ptr<Set<20>> m20; std::shared_ptr<Set<20>> m30; std::shared_ptr<Set<20>> m40; std::shared_ptr<Set<20>> m50; std::shared_ptr<Set<20>> m60; std::shared_ptr<Set<0>> m70; };
struct L1_2b8200 { void* _0; ~L1_2b8200() { drop(_0); } };
struct L2_2b8200 { void* _0; ~L2_2b8200() { drop(_0); } };
struct L3_2b8200 { void* _0; ~L3_2b8200() { drop(_0); } };
struct L4_2b8200 { void* _0; ~L4_2b8200() { drop(_0); } };
struct L5_2b8200 { void* _0; ~L5_2b8200() { drop(_0); } };
struct P6_2b8200 { ~P6_2b8200(); long _0; };
struct L7_2b8200 { void* _0; ~L7_2b8200() { drop(_0); } };
struct P8_2b8200 { virtual ~P8_2b8200() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B9_2b8200 { virtual ~B9_2b8200(); char _[0xfe8]; };
struct D10_2b8200 : B9_2b8200 { ~D10_2b8200() override; P8_2b8200 mff0; char _1030[0x280]; std::shared_ptr<Set<10>> m12b0; std::shared_ptr<Set<10>> m12c0; std::shared_ptr<Set<0>> m12d0; std::shared_ptr<Set<0>> m12e0; char _12f0[0x8]; L7_2b8200 m12f8; std::shared_ptr<Set<0>> m1300; P6_2b8200 m1310; char _1318[0x18]; L5_2b8200 m1330; char _1338[0x8]; L4_2b8200 m1340; char _1348[0x8]; L3_2b8200 m1350; char _1358[0x8]; L2_2b8200 m1360; char _1368[0x8]; L1_2b8200 m1370; };
struct D1_2e4730 { virtual ~D1_2e4730(); char _8[0x10]; std::weak_ptr<int> m18; char _28[0x8]; std::function<void(Call<18>)> m30; };
struct D1_2e49a0 { ~D1_2e49a0(); char _0[0x18]; std::weak_ptr<int> m18; char _28[0x8]; std::function<void(Call<18>)> m30; };
struct D1_331300 { ~D1_331300(); std::shared_ptr<Set<20>> m0; std::shared_ptr<Set<20>> m10; std::shared_ptr<Set<20>> m20; std::shared_ptr<Set<20>> m30; std::shared_ptr<Set<20>> m40; std::shared_ptr<Set<20>> m50; std::shared_ptr<Set<20>> m60; std::shared_ptr<Set<20>> m70; std::shared_ptr<Set<20>> m80; std::shared_ptr<Set<20>> m90; std::shared_ptr<Set<20>> ma0; std::shared_ptr<Set<20>> mb0; std::shared_ptr<Set<20>> mc0; std::shared_ptr<Set<0>> md0; };
struct P1_334b70 { ~P1_334b70(); long _0; };
struct P2_334b70 { ~P2_334b70(); long _0; };
struct P3_334b70 { ~P3_334b70(); long _0; };
struct L4_334b70 { void* _0; ~L4_334b70() { drop(_0); } };
struct P5_334b70 { ~P5_334b70(); long _0; };
struct L6_334b70 { void* _0; ~L6_334b70() { drop(_0); } };
struct P7_334b70 { virtual ~P7_334b70() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B8_334b70 { virtual ~B8_334b70(); char _[0xfe8]; };
struct D9_334b70 : B8_334b70 { ~D9_334b70() override; P7_334b70 mff0; char _1030[0x3a8]; L6_334b70 m13d8; std::shared_ptr<Set<0>> m13e0; std::shared_ptr<Set<10>> m13f0; P5_334b70 m1400; char _1408[0xd8]; std::shared_ptr<Set<1>> m14e0; std::shared_ptr<Set<11>> m14f0; std::shared_ptr<Set<11>> m1500; std::shared_ptr<Set<2>> m1510; std::shared_ptr<Set<11>> m1520; std::shared_ptr<Set<1>> m1530; std::shared_ptr<Set<11>> m1540; char _1550[0x48]; L4_334b70 m1598; P3_334b70 m15a0; char _15a8[0x48]; std::shared_ptr<Set<1>> m15f0; P2_334b70 m1600; char _1608[0x10]; P1_334b70 m1618; };
struct D1_34b5b0 { ~D1_34b5b0(); std::shared_ptr<Set<20>> m0; std::shared_ptr<Set<20>> m10; std::shared_ptr<Set<20>> m20; std::shared_ptr<Set<20>> m30; std::shared_ptr<Set<20>> m40; std::shared_ptr<Set<0>> m50; };
struct P1_34cb20 { ~P1_34cb20(); long _0; };
struct P2_34cb20 { virtual ~P2_34cb20() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct P3_34cb20 { ~P3_34cb20(); long _0; };
struct B4_34cb20 { virtual ~B4_34cb20(); char _[0xfe8]; };
struct D5_34cb20 : B4_34cb20 { ~D5_34cb20() override; P2_34cb20 mff0; char _1030[0x418]; std::shared_ptr<Set<11>> m1448; std::shared_ptr<Set<0>> m1458; std::shared_ptr<Set<10>> m1468; P3_34cb20 m1478; char _1480[0x58]; std::shared_ptr<Set<12>> m14d8; std::shared_ptr<Set<12>> m14e8; std::shared_ptr<Set<1>> m14f8; std::shared_ptr<Set<1>> m1508; std::shared_ptr<Set<11>> m1518; std::shared_ptr<Set<11>> m1528; char _1538[0x78]; P2_34cb20 m15b0; char _15f0[0x130]; P1_34cb20 m1720; char _1728[0x48]; std::shared_ptr<Set<10>> m1770; };
struct P1_363da0 { virtual ~P1_363da0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B2_363da0 { virtual ~B2_363da0(); char _[0xfe8]; };
struct D3_363da0 : B2_363da0 { ~D3_363da0() override; P1_363da0 mff0; char _1030[0x360]; std::shared_ptr<Set<10>> m1390; std::shared_ptr<Set<10>> m13a0; std::shared_ptr<Set<10>> m13b0; std::shared_ptr<Set<0>> m13c0; std::shared_ptr<Set<11>> m13d0; std::shared_ptr<Set<11>> m13e0; std::shared_ptr<Set<11>> m13f0; std::shared_ptr<Set<1>> m1400; std::shared_ptr<Set<11>> m1410; std::shared_ptr<Set<1>> m1420; std::shared_ptr<Set<10>> m1430; std::shared_ptr<Set<10>> m1440; char _1450[0xa0]; std::shared_ptr<Set<10>> m14f0; };
struct P1_3700d0 { virtual ~P1_3700d0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct L2_3700d0 { void* _0; ~L2_3700d0() { drop(_0); } };
struct B3_3700d0 { virtual ~B3_3700d0(); char _[0xff0]; };
struct D4_3700d0 : B3_3700d0 { ~D4_3700d0() override; L2_3700d0 mff8; std::shared_ptr<Set<0>> m1000; std::shared_ptr<Set<13>> m1010; std::shared_ptr<Set<11>> m1020; std::shared_ptr<Set<10>> m1030; std::shared_ptr<Set<3>> m1040; P1_3700d0 m1050; char _1090[0x98]; std::shared_ptr<Set<1>> m1128; std::shared_ptr<Set<15>> m1138; };
struct L1_378d90 { void* _0; ~L1_378d90() { drop(_0); } };
struct L2_378d90 { void* _0; ~L2_378d90() { drop(_0); } };
struct P3_378d90 { virtual ~P3_378d90() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B4_378d90 { virtual ~B4_378d90(); char _[0xfe8]; };
struct D5_378d90 : B4_378d90 { ~D5_378d90() override; P3_378d90 mff0; char _1030[0x3a8]; std::shared_ptr<Set<0>> m13d8; std::shared_ptr<Set<10>> m13e8; char _13f8[0x8]; L2_378d90 m1400; std::shared_ptr<Set<11>> m1408; std::shared_ptr<Set<1>> m1418; std::shared_ptr<Set<11>> m1428; std::shared_ptr<Set<1>> m1438; std::shared_ptr<Set<10>> m1448; std::shared_ptr<Set<10>> m1458; char _1468[0x8]; L1_378d90 m1470; std::shared_ptr<Set<10>> m1478; std::shared_ptr<Set<10>> m1488; std::shared_ptr<Set<10>> m1498; std::shared_ptr<Set<10>> m14a8; };
struct D1_3829d0 { ~D1_3829d0(); std::shared_ptr<Set<20>> m0; std::shared_ptr<Set<20>> m10; std::shared_ptr<Set<20>> m20; std::shared_ptr<Set<20>> m30; std::shared_ptr<Set<20>> m40; std::shared_ptr<Set<20>> m50; std::shared_ptr<Set<20>> m60; std::shared_ptr<Set<20>> m70; std::shared_ptr<Set<20>> m80; std::shared_ptr<Set<20>> m90; std::shared_ptr<Set<20>> ma0; std::shared_ptr<Set<20>> mb0; std::shared_ptr<Set<20>> mc0; std::shared_ptr<Set<20>> md0; std::shared_ptr<Set<20>> me0; std::shared_ptr<Set<20>> mf0; std::shared_ptr<Set<20>> m100; std::shared_ptr<Set<20>> m110; std::shared_ptr<Set<0>> m120; };
struct L1_39f750 { void* _0; ~L1_39f750() { drop(_0); } };
struct P2_39f750 { virtual ~P2_39f750() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B3_39f750 { virtual ~B3_39f750(); char _[0xfe8]; };
struct D4_39f750 : B3_39f750 { ~D4_39f750() override; P2_39f750 mff0; char _1030[0x2f0]; std::shared_ptr<Set<10>> m1320; std::shared_ptr<Set<10>> m1330; std::shared_ptr<Set<0>> m1340; std::shared_ptr<Set<10>> m1350; char _1360[0x8]; L1_39f750 m1368; std::shared_ptr<Set<11>> m1370; std::shared_ptr<Set<1>> m1380; std::shared_ptr<Set<11>> m1390; std::shared_ptr<Set<1>> m13a0; std::shared_ptr<Set<10>> m13b0; std::shared_ptr<Set<10>> m13c0; std::shared_ptr<Set<10>> m13d0; };
struct P1_3a9df0 { virtual ~P1_3a9df0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct P2_3a9df0 { ~P2_3a9df0(); long _0; };
struct B3_3a9df0 { virtual ~B3_3a9df0(); char _[0xfe8]; };
struct D4_3a9df0 : B3_3a9df0 { ~D4_3a9df0() override; P2_3a9df0 mff0; char _ff8[0x48]; P1_3a9df0 m1040; char _1080[0x440]; std::shared_ptr<Set<1>> m14c0; std::shared_ptr<Set<0>> m14d0; std::shared_ptr<Set<10>> m14e0; std::shared_ptr<Set<10>> m14f0; std::shared_ptr<Set<10>> m1500; std::shared_ptr<Set<10>> m1510; std::shared_ptr<Set<1>> m1520; std::shared_ptr<Set<10>> m1530; std::shared_ptr<Set<1>> m1540; std::shared_ptr<Set<1>> m1550; std::shared_ptr<Set<10>> m1560; std::weak_ptr<Set<10>> m1570; };
struct L1_3d2fc0 { void* _0; ~L1_3d2fc0() { drop(_0); } };
struct P2_3d2fc0 { virtual ~P2_3d2fc0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct L3_3d2fc0 { void* _0; ~L3_3d2fc0() { drop(_0); } };
struct B4_3d2fc0 { virtual ~B4_3d2fc0(); char _[0xff0]; };
struct D5_3d2fc0 : B4_3d2fc0 { ~D5_3d2fc0() override; L3_3d2fc0 mff8; std::shared_ptr<Set<0>> m1000; std::shared_ptr<Set<11>> m1010; std::shared_ptr<Set<11>> m1020; std::shared_ptr<Set<11>> m1030; std::shared_ptr<Set<11>> m1040; std::shared_ptr<Set<11>> m1050; std::shared_ptr<Set<11>> m1060; std::shared_ptr<Set<11>> m1070; std::shared_ptr<Set<11>> m1080; std::shared_ptr<Set<1>> m1090; std::shared_ptr<Set<1>> m10a0; std::shared_ptr<Set<10>> m10b0; P2_3d2fc0 m10c0; char _1100[0x370]; std::shared_ptr<Set<11>> m1470; std::shared_ptr<Set<1>> m1480; char _1490[0x40]; std::shared_ptr<Set<1>> m14d0; char _14e0[0x8]; L1_3d2fc0 m14e8; };
struct L1_3e19b0 { void* _0; ~L1_3e19b0() { drop(_0); } };
struct P2_3e19b0 { ~P2_3e19b0(); long _0; };
struct L3_3e19b0 { void* _0; ~L3_3e19b0() { drop(_0); } };
struct P4_3e19b0 { ~P4_3e19b0(); long _0; };
struct L5_3e19b0 { void* _0; ~L5_3e19b0() { drop(_0); } };
struct P6_3e19b0 { ~P6_3e19b0(); long _0; };
struct P7_3e19b0 { virtual ~P7_3e19b0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B8_3e19b0 { virtual ~B8_3e19b0(); char _[0xfe8]; };
struct D9_3e19b0 : B8_3e19b0 { ~D9_3e19b0() override; P7_3e19b0 mff0; char _1030[0x330]; P6_3e19b0 m1360; char _1368[0xe8]; std::shared_ptr<Set<0>> m1450; std::shared_ptr<Set<10>> m1460; char _1470[0x8]; L5_3e19b0 m1478; std::shared_ptr<Set<11>> m1480; std::shared_ptr<Set<11>> m1490; std::shared_ptr<Set<11>> m14a0; std::shared_ptr<Set<1>> m14b0; std::shared_ptr<Set<1>> m14c0; std::shared_ptr<Set<10>> m14d0; std::shared_ptr<Set<1>> m14e0; std::shared_ptr<Set<10>> m14f0; std::shared_ptr<Set<10>> m1500; char _1510[0x50]; P4_3e19b0 m1560; char _1568[0x198]; std::shared_ptr<Set<10>> m1700; std::shared_ptr<Set<10>> m1710; std::shared_ptr<Set<10>> m1720; char _1730[0x50]; L3_3e19b0 m1780; P2_3e19b0 m1788; char _1790[0x60]; L1_3e19b0 m17f0; };
struct D1_4053d0 { ~D1_4053d0(); char _0[0x10]; std::weak_ptr<int> m10; std::function<void(Call<18>)> m20; };
struct B1_40fe20 { virtual ~B1_40fe20(); char _[0xf8]; };
struct D2_40fe20 : B1_40fe20 { ~D2_40fe20() override; std::shared_ptr<Set<10>> m100; };
struct P1_40fe90 { ~P1_40fe90(); long _0; };
struct D2_40fe90 { virtual ~D2_40fe90(); std::shared_ptr<Set<10>> m8; std::shared_ptr<Set<0>> m18; P1_40fe90 m28; char _30[0x10]; std::shared_ptr<Set<11>> m40; std::shared_ptr<Set<1>> m50; std::shared_ptr<Set<10>> m60; std::shared_ptr<Set<10>> m70; std::shared_ptr<Set<10>> m80; };
struct B1_413bc0 { virtual ~B1_413bc0(); char _[0xb0]; };
struct D2_413bc0 : B1_413bc0 { ~D2_413bc0() override; std::shared_ptr<Set<10>> mb8; char _c8[0x48]; std::shared_ptr<Set<10>> m110; };
struct B1_416360 { virtual ~B1_416360(); char _[0xb0]; };
struct D2_416360 : B1_416360 { ~D2_416360() override; std::shared_ptr<Set<10>> mb8; };
struct P1_42c720 { ~P1_42c720(); long _0; };
struct L2_42c720 { void* _0; ~L2_42c720() { drop(_0); } };
struct L3_42c720 { void* _0; ~L3_42c720() { drop(_0); } };
struct P4_42c720 { virtual ~P4_42c720() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct L5_42c720 { void* _0; ~L5_42c720() { drop(_0); } };
struct P6_42c720 { ~P6_42c720(); long _0; };
struct B7_42c720 { virtual ~B7_42c720(); char _[0xfe8]; };
struct D8_42c720 : B7_42c720 { ~D8_42c720() override; std::shared_ptr<Set<0>> mff0; std::shared_ptr<Set<10>> m1000; P6_42c720 m1010; char _1018[0x90]; L5_42c720 m10a8; std::shared_ptr<Set<10>> m10b0; std::shared_ptr<Set<1>> m10c0; std::shared_ptr<Set<1>> m10d0; std::shared_ptr<Set<11>> m10e0; std::shared_ptr<Set<11>> m10f0; std::shared_ptr<Set<11>> m1100; P4_42c720 m1110; char _1150[0x260]; L3_42c720 m13b0; char _13b8[0x48]; std::shared_ptr<Set<12>> m1400; char _1410[0x30]; L2_42c720 m1440; P1_42c720 m1448; };
struct L1_440a10 { void* _0; ~L1_440a10() { drop(_0); } };
struct P2_440a10 { ~P2_440a10(); long _0; };
struct P3_440a10 { virtual ~P3_440a10() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B4_440a10 { virtual ~B4_440a10(); char _[0xfe8]; };
struct D5_440a10 : B4_440a10 { ~D5_440a10() override; P3_440a10 mff0; char _1030[0x560]; P2_440a10 m1590; char _1598[0xa8]; std::shared_ptr<Set<0>> m1640; std::shared_ptr<Set<10>> m1650; char _1660[0x8]; L1_440a10 m1668; std::shared_ptr<Set<11>> m1670; std::shared_ptr<Set<11>> m1680; std::shared_ptr<Set<1>> m1690; std::shared_ptr<Set<1>> m16a0; std::shared_ptr<Set<11>> m16b0; std::shared_ptr<Set<1>> m16c0; std::shared_ptr<Set<11>> m16d0; std::shared_ptr<Set<1>> m16e0; std::shared_ptr<Set<10>> m16f0; std::shared_ptr<Set<10>> m1700; char _1710[0x88]; std::weak_ptr<int> m1798; };
struct L1_44d370 { void* _0; ~L1_44d370() { drop(_0); } };
struct P2_44d370 { virtual ~P2_44d370() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct P3_44d370 { ~P3_44d370(); long _0; };
struct B4_44d370 { virtual ~B4_44d370(); char _[0xfe8]; };
struct D5_44d370 : B4_44d370 { ~D5_44d370() override; P3_44d370 mff0; char _ff8[0x68]; P2_44d370 m1060; char _10a0[0x3c0]; std::shared_ptr<Set<0>> m1460; std::shared_ptr<Set<10>> m1470; char _1480[0x8]; L1_44d370 m1488; std::shared_ptr<Set<11>> m1490; std::shared_ptr<Set<1>> m14a0; std::shared_ptr<Set<11>> m14b0; std::shared_ptr<Set<1>> m14c0; std::shared_ptr<Set<10>> m14d0; std::shared_ptr<Set<10>> m14e0; };
struct P1_465510 { virtual ~P1_465510() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct L2_465510 { void* _0; ~L2_465510() { drop(_0); } };
struct B3_465510 { virtual ~B3_465510(); char _[0xff0]; };
struct D4_465510 : B3_465510 { ~D4_465510() override; L2_465510 mff8; std::shared_ptr<Set<0>> m1000; std::shared_ptr<Set<10>> m1010; std::shared_ptr<Set<10>> m1020; std::shared_ptr<Set<10>> m1030; std::shared_ptr<Set<10>> m1040; std::shared_ptr<Set<10>> m1050; std::shared_ptr<Set<10>> m1060; std::shared_ptr<Set<10>> m1070; std::shared_ptr<Set<10>> m1080; std::shared_ptr<Set<10>> m1090; std::shared_ptr<Set<1>> m10a0; P1_465510 m10b0; char _10f0[0x370]; std::shared_ptr<Set<10>> m1460; std::shared_ptr<Set<1>> m1470; };
struct P1_4703d0 { ~P1_4703d0(); long _0; };
struct L2_4703d0 { void* _0; ~L2_4703d0() { drop(_0); } };
struct P3_4703d0 { virtual ~P3_4703d0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B4_4703d0 { virtual ~B4_4703d0(); char _[0xfe8]; };
struct D5_4703d0 : B4_4703d0 { ~D5_4703d0() override; P3_4703d0 mff0; char _1030[0x3a8]; std::shared_ptr<Set<0>> m13d8; std::shared_ptr<Set<10>> m13e8; char _13f8[0x8]; L2_4703d0 m1400; std::shared_ptr<Set<11>> m1408; std::shared_ptr<Set<1>> m1418; std::shared_ptr<Set<11>> m1428; std::shared_ptr<Set<1>> m1438; std::shared_ptr<Set<10>> m1448; std::shared_ptr<Set<10>> m1458; std::shared_ptr<Set<10>> m1468; P1_4703d0 m1478; };
struct P1_4e73c0 { ~P1_4e73c0(); long _0; };
struct L2_4e73c0 { void* _0; ~L2_4e73c0() { drop(_0); } };
struct P3_4e73c0 { virtual ~P3_4e73c0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct L4_4e73c0 { void* _0; ~L4_4e73c0() { drop(_0); } };
struct P5_4e73c0 { ~P5_4e73c0(); long _0; };
struct B6_4e73c0 { virtual ~B6_4e73c0(); char _[0xfe8]; };
struct D7_4e73c0 : B6_4e73c0 { ~D7_4e73c0() override; std::shared_ptr<Set<0>> mff0; std::shared_ptr<Set<10>> m1000; P5_4e73c0 m1010; char _1018[0xe0]; L4_4e73c0 m10f8; std::shared_ptr<Set<11>> m1100; std::shared_ptr<Set<11>> m1110; std::shared_ptr<Set<11>> m1120; std::shared_ptr<Set<11>> m1130; std::shared_ptr<Set<1>> m1140; std::shared_ptr<Set<1>> m1150; std::shared_ptr<Set<1>> m1160; std::shared_ptr<Set<11>> m1170; std::shared_ptr<Set<11>> m1180; std::shared_ptr<Set<11>> m1190; P3_4e73c0 m11a0; char _11e0[0x298]; L2_4e73c0 m1478; P1_4e73c0 m1480; };
struct L1_4fcc10 { void* _0; ~L1_4fcc10() { drop(_0); } };
struct P2_4fcc10 { virtual ~P2_4fcc10() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B3_4fcc10 { virtual ~B3_4fcc10(); char _[0xfe8]; };
struct D4_4fcc10 : B3_4fcc10 { ~D4_4fcc10() override; P2_4fcc10 mff0; char _1030[0x2f0]; std::shared_ptr<Set<10>> m1320; std::shared_ptr<Set<10>> m1330; std::shared_ptr<Set<10>> m1340; std::shared_ptr<Set<10>> m1350; std::shared_ptr<Set<0>> m1360; std::shared_ptr<Set<10>> m1370; char _1380[0x8]; L1_4fcc10 m1388; std::shared_ptr<Set<11>> m1390; std::shared_ptr<Set<1>> m13a0; std::shared_ptr<Set<11>> m13b0; std::shared_ptr<Set<1>> m13c0; std::shared_ptr<Set<10>> m13d0; std::shared_ptr<Set<10>> m13e0; std::shared_ptr<Set<10>> m13f0; };
struct L1_5084f0 { void* _0; ~L1_5084f0() { drop(_0); } };
struct P2_5084f0 { ~P2_5084f0(); long _0; };
struct P3_5084f0 { virtual ~P3_5084f0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct L4_5084f0 { void* _0; ~L4_5084f0() { drop(_0); } };
struct B5_5084f0 { virtual ~B5_5084f0(); char _[0xff0]; };
struct D6_5084f0 : B5_5084f0 { ~D6_5084f0() override; L4_5084f0 mff8; std::shared_ptr<Set<0>> m1000; std::shared_ptr<Set<11>> m1010; std::shared_ptr<Set<11>> m1020; std::shared_ptr<Set<11>> m1030; std::shared_ptr<Set<11>> m1040; std::shared_ptr<Set<11>> m1050; std::shared_ptr<Set<11>> m1060; std::shared_ptr<Set<1>> m1070; std::shared_ptr<Set<10>> m1080; P3_5084f0 m1090; char _10d0[0x3b0]; P2_5084f0 m1480; char _1488[0x18]; std::shared_ptr<Set<1>> m14a0; std::shared_ptr<Set<11>> m14b0; char _14c0[0x8]; L1_5084f0 m14c8; };
struct P1_512d70 { virtual ~P1_512d70() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct P2_512d70 { ~P2_512d70(); long _0; };
struct B3_512d70 { virtual ~B3_512d70(); char _[0xfe8]; };
struct D4_512d70 : B3_512d70 { ~D4_512d70() override; P2_512d70 mff0; char _ff8[0x68]; P1_512d70 m1060; char _10a0[0x360]; std::shared_ptr<Set<0>> m1400; std::shared_ptr<Set<10>> m1410; std::shared_ptr<Set<10>> m1420; std::shared_ptr<Set<10>> m1430; std::shared_ptr<Set<1>> m1440; std::shared_ptr<Set<10>> m1450; std::shared_ptr<Set<1>> m1460; std::shared_ptr<Set<10>> m1470; std::shared_ptr<Set<10>> m1480; };
struct P1_5449a0 { virtual ~P1_5449a0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct L2_5449a0 { void* _0; ~L2_5449a0() { drop(_0); } };
struct P3_5449a0 { ~P3_5449a0(); long _0; };
struct B4_5449a0 { virtual ~B4_5449a0(); char _[0xfe8]; };
struct D5_5449a0 : B4_5449a0 { ~D5_5449a0() override; std::shared_ptr<Set<0>> mff0; std::shared_ptr<Set<10>> m1000; P3_5449a0 m1010; char _1018[0x60]; L2_5449a0 m1078; std::shared_ptr<Set<12>> m1080; std::shared_ptr<Set<1>> m1090; std::shared_ptr<Set<1>> m10a0; std::shared_ptr<Set<11>> m10b0; std::shared_ptr<Set<11>> m10c0; std::shared_ptr<Set<11>> m10d0; std::shared_ptr<Set<11>> m10e0; P1_5449a0 m10f0; char _1130[0x3a0]; std::shared_ptr<Set<12>> m14d0; std::shared_ptr<Set<1>> m14e0; std::shared_ptr<Set<12>> m14f0; std::shared_ptr<Set<12>> m1500; char _1510[0x8]; std::shared_ptr<Set<12>> m1518; };
struct P1_5502b0 { virtual ~P1_5502b0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B2_5502b0 { virtual ~B2_5502b0(); char _[0xfe8]; };
struct D3_5502b0 : B2_5502b0 { ~D3_5502b0() override; P1_5502b0 mff0; char _1030[0x418]; std::shared_ptr<Set<10>> m1448; std::shared_ptr<Set<0>> m1458; std::shared_ptr<Set<11>> m1468; std::shared_ptr<Set<11>> m1478; std::shared_ptr<Set<11>> m1488; std::shared_ptr<Set<11>> m1498; std::shared_ptr<Set<11>> m14a8; std::shared_ptr<Set<11>> m14b8; std::shared_ptr<Set<11>> m14c8; std::shared_ptr<Set<11>> m14d8; std::shared_ptr<Set<1>> m14e8; std::shared_ptr<Set<11>> m14f8; std::shared_ptr<Set<1>> m1508; char _1518[0x68]; std::shared_ptr<Set<1>> m1580; };
struct L1_570490 { void* _0; ~L1_570490() { drop(_0); } };
struct P2_570490 { virtual ~P2_570490() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B3_570490 { virtual ~B3_570490(); char _[0xfe8]; };
struct D4_570490 : B3_570490 { ~D4_570490() override; std::shared_ptr<Set<10>> mff0; std::shared_ptr<Set<10>> m1000; std::shared_ptr<Set<10>> m1010; std::shared_ptr<Set<10>> m1020; P2_570490 m1030; char _1070[0x400]; std::shared_ptr<Set<0>> m1470; std::shared_ptr<Set<10>> m1480; char _1490[0x8]; L1_570490 m1498; std::shared_ptr<Set<11>> m14a0; std::shared_ptr<Set<1>> m14b0; std::shared_ptr<Set<11>> m14c0; std::shared_ptr<Set<1>> m14d0; std::shared_ptr<Set<10>> m14e0; std::shared_ptr<Set<10>> m14f0; };
struct P1_579320 { virtual ~P1_579320() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct P2_579320 { ~P2_579320(); long _0; };
struct B3_579320 { virtual ~B3_579320(); char _[0xfe8]; };
struct D4_579320 : B3_579320 { ~D4_579320() override; P2_579320 mff0; char _ff8[0x68]; P1_579320 m1060; char _10a0[0x388]; std::shared_ptr<Set<0>> m1428; std::shared_ptr<Set<10>> m1438; std::shared_ptr<Set<10>> m1448; std::shared_ptr<Set<10>> m1458; std::shared_ptr<Set<1>> m1468; std::shared_ptr<Set<10>> m1478; std::shared_ptr<Set<1>> m1488; std::shared_ptr<Set<10>> m1498; std::shared_ptr<Set<10>> m14a8; };
struct L1_5837b0 { void* _0; ~L1_5837b0() { drop(_0); } };
struct P2_5837b0 { virtual ~P2_5837b0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct P3_5837b0 { ~P3_5837b0(); long _0; };
struct B4_5837b0 { virtual ~B4_5837b0(); char _[0xfe8]; };
struct D5_5837b0 : B4_5837b0 { ~D5_5837b0() override; P3_5837b0 mff0; char _ff8[0x68]; P2_5837b0 m1060; char _10a0[0x4d0]; std::shared_ptr<Set<0>> m1570; std::shared_ptr<Set<10>> m1580; char _1590[0x8]; L1_5837b0 m1598; std::shared_ptr<Set<11>> m15a0; std::shared_ptr<Set<1>> m15b0; std::shared_ptr<Set<11>> m15c0; std::shared_ptr<Set<1>> m15d0; std::shared_ptr<Set<10>> m15e0; std::shared_ptr<Set<10>> m15f0; };
struct L1_58e950 { void* _0; ~L1_58e950() { drop(_0); } };
struct L2_58e950 { void* _0; ~L2_58e950() { drop(_0); } };
struct L3_58e950 { void* _0; ~L3_58e950() { drop(_0); } };
struct L4_58e950 { void* _0; ~L4_58e950() { drop(_0); } };
struct L5_58e950 { void* _0; ~L5_58e950() { drop(_0); } };
struct L6_58e950 { void* _0; ~L6_58e950() { drop(_0); } };
struct P7_58e950 { ~P7_58e950(); long _0; };
struct L8_58e950 { void* _0; ~L8_58e950() { drop(_0); } };
struct P9_58e950 { ~P9_58e950(); long _0; };
struct P10_58e950 { virtual ~P10_58e950() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B11_58e950 { virtual ~B11_58e950(); char _[0xfe8]; };
struct D12_58e950 : B11_58e950 { ~D12_58e950() override; P10_58e950 mff0; char _1030[0x1e8]; std::shared_ptr<Set<0>> m1218; std::shared_ptr<Set<10>> m1228; std::shared_ptr<Set<1>> m1238; std::shared_ptr<Set<10>> m1248; P9_58e950 m1258; char _1260[0x50]; L8_58e950 m12b0; P7_58e950 m12b8; char _12c0[0x50]; L6_58e950 m1310; char _1318[0x8]; L5_58e950 m1320; char _1328[0x8]; L4_58e950 m1330; char _1338[0x8]; L3_58e950 m1340; char _1348[0x8]; L2_58e950 m1350; char _1358[0x8]; L1_58e950 m1360; };
struct D1_5aa960 { virtual ~D1_5aa960(); std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<0>> m18; std::shared_ptr<Set<1>> m28; std::shared_ptr<Set<10>> m38; std::shared_ptr<Set<10>> m48; std::shared_ptr<Set<10>> m58; };
struct B1_5ab400 { virtual ~B1_5ab400(); char _[0xa8]; };
struct D2_5ab400 : B1_5ab400 { ~D2_5ab400() override; std::shared_ptr<Set<10>> mb0; };
struct P1_5ae4a0 { ~P1_5ae4a0(); long _0; };
struct B2_5ae4a0 { virtual ~B2_5ae4a0(); char _[0xa8]; };
struct D3_5ae4a0 : B2_5ae4a0 { ~D3_5ae4a0() override; P1_5ae4a0 mb0; char _b8[0x88]; std::shared_ptr<Set<10>> m140; std::shared_ptr<Set<0>> m150; std::shared_ptr<Set<10>> m160; };
struct B1_5b0fb0 { virtual ~B1_5b0fb0(); char _[0x2a0]; };
struct D2_5b0fb0 : B1_5b0fb0 { ~D2_5b0fb0() override; std::shared_ptr<Set<0>> m2a8; std::shared_ptr<Set<0>> m2b8; std::shared_ptr<Set<1>> m2c8; std::shared_ptr<Set<10>> m2d8; std::shared_ptr<Set<10>> m2e8; };
struct P1_5b3bc0 { virtual ~P1_5b3bc0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B2_5b3bc0 { virtual ~B2_5b3bc0(); char _[0xfe8]; };
struct D3_5b3bc0 : B2_5b3bc0 { ~D3_5b3bc0() override; std::shared_ptr<Set<10>> mff0; std::shared_ptr<Set<2>> m1000; std::shared_ptr<Set<0>> m1010; std::shared_ptr<Set<10>> m1020; std::shared_ptr<Set<10>> m1030; std::shared_ptr<Set<10>> m1040; std::shared_ptr<Set<10>> m1050; std::shared_ptr<Set<10>> m1060; std::shared_ptr<Set<10>> m1070; std::shared_ptr<Set<10>> m1080; std::shared_ptr<Set<10>> m1090; std::shared_ptr<Set<2>> m10a0; std::shared_ptr<Set<1>> m10b0; P1_5b3bc0 m10c0; char _1100[0x378]; std::shared_ptr<Set<2>> m1478; std::shared_ptr<Set<10>> m1488; char _1498[0x68]; P1_5b3bc0 m1500; char _1540[0x138]; std::weak_ptr<int> m1678; };
struct P1_5bfc90 { ~P1_5bfc90(); long _0; };
struct L2_5bfc90 { void* _0; ~L2_5bfc90() { drop(_0); } };
struct P3_5bfc90 { virtual ~P3_5bfc90() { ended(); }; char _8[0x8]; std::function<void(Call<17>)> m10; };
struct D4_5bfc90 { virtual ~D4_5bfc90(); char _8[0x8]; P3_5bfc90 m10; char _50[0x1a8]; L2_5bfc90 m1f8; std::shared_ptr<Set<1>> m200; std::shared_ptr<Set<0>> m210; std::shared_ptr<Set<16>> m220; std::shared_ptr<Set<12>> m230; std::shared_ptr<Set<1>> m240; P1_5bfc90 m250; char _258[0x68]; std::shared_ptr<Set<11>> m2c0; std::shared_ptr<Set<10>> m2d0; char _2e0[0x8]; std::shared_ptr<Set<10>> m2e8; std::shared_ptr<Set<10>> m2f8; };
struct P1_5cf6d0 { ~P1_5cf6d0(); long _0; };
struct L2_5cf6d0 { void* _0; ~L2_5cf6d0() { drop(_0); } };
struct P3_5cf6d0 { virtual ~P3_5cf6d0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B4_5cf6d0 { virtual ~B4_5cf6d0(); char _[0xfe8]; };
struct D5_5cf6d0 : B4_5cf6d0 { ~D5_5cf6d0() override; P3_5cf6d0 mff0; char _1030[0x438]; std::shared_ptr<Set<0>> m1468; std::shared_ptr<Set<10>> m1478; char _1488[0x8]; L2_5cf6d0 m1490; std::shared_ptr<Set<11>> m1498; std::shared_ptr<Set<1>> m14a8; std::shared_ptr<Set<11>> m14b8; std::shared_ptr<Set<10>> m14c8; std::shared_ptr<Set<1>> m14d8; std::shared_ptr<Set<12>> m14e8; std::shared_ptr<Set<11>> m14f8; std::shared_ptr<Set<10>> m1508; P1_5cf6d0 m1518; };
struct P1_5fd170 { virtual ~P1_5fd170() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct L2_5fd170 { void* _0; ~L2_5fd170() { drop(_0); } };
struct B3_5fd170 { virtual ~B3_5fd170(); char _[0xff0]; };
struct D4_5fd170 : B3_5fd170 { ~D4_5fd170() override; L2_5fd170 mff8; std::shared_ptr<Set<0>> m1000; std::shared_ptr<Set<10>> m1010; std::shared_ptr<Set<10>> m1020; std::shared_ptr<Set<10>> m1030; std::shared_ptr<Set<10>> m1040; std::shared_ptr<Set<10>> m1050; std::shared_ptr<Set<10>> m1060; std::shared_ptr<Set<10>> m1070; std::shared_ptr<Set<10>> m1080; std::shared_ptr<Set<10>> m1090; std::shared_ptr<Set<10>> m10a0; std::shared_ptr<Set<10>> m10b0; std::shared_ptr<Set<10>> m10c0; std::shared_ptr<Set<10>> m10d0; std::shared_ptr<Set<10>> m10e0; std::shared_ptr<Set<1>> m10f0; std::shared_ptr<Set<11>> m1100; std::shared_ptr<Set<11>> m1110; char _1120[0x8]; std::shared_ptr<Set<11>> m1128; std::shared_ptr<Set<2>> m1138; char _1148[0x8]; P1_5fd170 m1150; char _1190[0x3e8]; std::shared_ptr<Set<1>> m1578; std::shared_ptr<Set<10>> m1588; char _1598[0x48]; std::shared_ptr<Set<10>> m15e0; std::shared_ptr<Set<10>> m15f0; std::shared_ptr<Set<10>> m1600; char _1610[0x38]; std::shared_ptr<Set<1>> m1648; };
struct P1_60dec0 { ~P1_60dec0(); long _0; };
struct P2_60dec0 { virtual ~P2_60dec0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct P3_60dec0 { ~P3_60dec0(); long _0; };
struct L4_60dec0 { void* _0; ~L4_60dec0() { drop(_0); } };
struct B5_60dec0 { virtual ~B5_60dec0(); char _[0xff8]; };
struct D6_60dec0 : B5_60dec0 { ~D6_60dec0() override; L4_60dec0 m1000; std::shared_ptr<Set<0>> m1008; std::shared_ptr<Set<10>> m1018; P3_60dec0 m1028; char _1030[0x78]; std::shared_ptr<Set<11>> m10a8; std::shared_ptr<Set<11>> m10b8; std::shared_ptr<Set<11>> m10c8; std::shared_ptr<Set<2>> m10d8; std::shared_ptr<Set<1>> m10e8; char _10f8[0x8]; P2_60dec0 m1100; char _1140[0x450]; std::shared_ptr<Set<2>> m1590; std::shared_ptr<Set<11>> m15a0; char _15b0[0x50]; P2_60dec0 m1600; char _1640[0x130]; P1_60dec0 m1770; char _1778[0x48]; std::shared_ptr<Set<10>> m17c0; };
struct P1_61bcc0 { ~P1_61bcc0(); long _0; };
struct L2_61bcc0 { void* _0; ~L2_61bcc0() { drop(_0); } };
struct P3_61bcc0 { ~P3_61bcc0(); long _0; };
struct P4_61bcc0 { ~P4_61bcc0(); long _0; };
struct P5_61bcc0 { virtual ~P5_61bcc0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct L6_61bcc0 { void* _0; ~L6_61bcc0() { drop(_0); } };
struct P7_61bcc0 { ~P7_61bcc0(); long _0; };
struct B8_61bcc0 { virtual ~B8_61bcc0(); char _[0xfe8]; };
struct D9_61bcc0 : B8_61bcc0 { ~D9_61bcc0() override; P5_61bcc0 mff0; char _1030[0x210]; P7_61bcc0 m1240; char _1248[0x78]; std::shared_ptr<Set<0>> m12c0; std::shared_ptr<Set<10>> m12d0; char _12e0[0x8]; L6_61bcc0 m12e8; std::shared_ptr<Set<11>> m12f0; std::shared_ptr<Set<1>> m1300; std::shared_ptr<Set<11>> m1310; std::shared_ptr<Set<1>> m1320; std::shared_ptr<Set<11>> m1330; std::shared_ptr<Set<11>> m1340; char _1350[0x60]; P5_61bcc0 m13b0; char _13f0[0x130]; P4_61bcc0 m1520; char _1528[0x48]; std::shared_ptr<Set<10>> m1570; char _1580[0x88]; std::weak_ptr<int> m1608; P3_61bcc0 m1618; char _1620[0x58]; L2_61bcc0 m1678; P1_61bcc0 m1680; };
struct L1_62dbb0 { void* _0; ~L1_62dbb0() { drop(_0); } };
struct P2_62dbb0 { virtual ~P2_62dbb0() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct P3_62dbb0 { ~P3_62dbb0(); long _0; };
struct B4_62dbb0 { virtual ~B4_62dbb0(); char _[0xfe8]; };
struct D5_62dbb0 : B4_62dbb0 { ~D5_62dbb0() override; P3_62dbb0 mff0; char _ff8[0x48]; P2_62dbb0 m1040; char _1080[0x400]; std::shared_ptr<Set<0>> m1480; std::shared_ptr<Set<10>> m1490; char _14a0[0x8]; L1_62dbb0 m14a8; std::shared_ptr<Set<11>> m14b0; std::shared_ptr<Set<2>> m14c0; std::shared_ptr<Set<13>> m14d0; std::shared_ptr<Set<1>> m14e0; std::shared_ptr<Set<12>> m14f0; std::shared_ptr<Set<10>> m1500; };
struct L1_637a40 { void* _0; ~L1_637a40() { drop(_0); } };
struct P2_637a40 { virtual ~P2_637a40() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B3_637a40 { virtual ~B3_637a40(); char _[0xfe8]; };
struct D4_637a40 : B3_637a40 { ~D4_637a40() override; P2_637a40 mff0; char _1030[0x2f8]; std::shared_ptr<Set<10>> m1328; std::shared_ptr<Set<0>> m1338; std::shared_ptr<Set<13>> m1348; std::shared_ptr<Set<10>> m1358; std::shared_ptr<Set<10>> m1368; std::shared_ptr<Set<10>> m1378; std::shared_ptr<Set<12>> m1388; std::shared_ptr<Set<10>> m1398; std::shared_ptr<Set<10>> m13a8; char _13b8[0x8]; L1_637a40 m13c0; std::shared_ptr<Set<11>> m13c8; std::shared_ptr<Set<4>> m13d8; std::shared_ptr<Set<4>> m13e8; std::shared_ptr<Set<11>> m13f8; std::shared_ptr<Set<10>> m1408; char _1418[0x28]; std::shared_ptr<Set<1>> m1440; };
struct L1_644750 { void* _0; ~L1_644750() { drop(_0); } };
struct L2_644750 { void* _0; ~L2_644750() { drop(_0); } };
struct P3_644750 { ~P3_644750(); long _0; };
struct P4_644750 { ~P4_644750(); long _0; };
struct P5_644750 { virtual ~P5_644750() { ended(); }; char _8[0x8]; std::function<void(Call<18>)> m10; };
struct B6_644750 { virtual ~B6_644750(); char _[0xfe8]; };
struct D7_644750 : B6_644750 { ~D7_644750() override; P5_644750 mff0; char _1030[0x3d0]; std::shared_ptr<Set<0>> m1400; std::shared_ptr<Set<0>> m1410; std::shared_ptr<Set<10>> m1420; P4_644750 m1430; char _1438[0x78]; std::shared_ptr<Set<10>> m14b0; P3_644750 m14c0; char _14c8[0x78]; std::shared_ptr<Set<11>> m1540; std::shared_ptr<Set<11>> m1550; std::shared_ptr<Set<11>> m1560; std::shared_ptr<Set<11>> m1570; std::shared_ptr<Set<1>> m1580; std::shared_ptr<Set<11>> m1590; char _15a0[0x8]; L2_644750 m15a8; char _15b0[0x8]; L1_644750 m15b8; std::shared_ptr<Set<12>> m15c0; std::shared_ptr<Set<2>> m15d0; };
struct D1_650f40 { ~D1_650f40(); std::shared_ptr<Set<10>> m0; std::shared_ptr<Set<10>> m10; std::shared_ptr<Set<10>> m20; std::shared_ptr<Set<10>> m30; std::shared_ptr<Set<10>> m40; std::shared_ptr<Set<10>> m50; };
}
per::D1_7880::~D1_7880() {}
per::D5_7ab0::~D5_7ab0() {}
per::D2_7d20::~D2_7d20() {}
per::D1_1cf70::~D1_1cf70() {}
per::D1_25f90::~D1_25f90() {}
per::D1_266e0::~D1_266e0() {}
per::D4_319f0::~D4_319f0() {}
per::D1_3d2d0::~D1_3d2d0() {}
per::D1_3d670::~D1_3d670() {}
per::D2_41300::~D2_41300() {}
per::D8_4f9f0::~D8_4f9f0() {}
per::D1_55fa0::~D1_55fa0() {}
per::D1_56140::~D1_56140() {}
per::D1_576a0::~D1_576a0() {}
per::D1_57a40::~D1_57a40() {}
per::D3_5e410::~D3_5e410() {}
per::D2_62e50::~D2_62e50() {}
per::D3_64800::~D3_64800() {}
per::D2_6fd00::~D2_6fd00() {}
per::D6_78400::~D6_78400() {}
per::D1_79ac0::~D1_79ac0() {}
per::D2_80920::~D2_80920() {}
per::D2_84880::~D2_84880() {}
per::D3_88650::~D3_88650() {}
per::D2_9a400::~D2_9a400() {}
per::D4_9c5c0::~D4_9c5c0() {}
per::D3_aa030::~D3_aa030() {}
per::D6_b9f00::~D6_b9f00() {}
per::D3_bd6c0::~D3_bd6c0() {}
per::D1_bd6f0::~D1_bd6f0() {}
per::D1_c7f00::~D1_c7f00() {}
per::D2_c91e0::~D2_c91e0() {}
per::D1_cd3e0::~D1_cd3e0() {}
per::D1_cec90::~D1_cec90() {}
per::D9_d2980::~D9_d2980() {}
per::D1_d2c90::~D1_d2c90() {}
per::D2_d94d0::~D2_d94d0() {}
per::D1_f6810::~D1_f6810() {}
per::D2_121780::~D2_121780() {}
per::D2_1236a0::~D2_1236a0() {}
per::D4_12d690::~D4_12d690() {}
per::D2_135f20::~D2_135f20() {}
per::D3_13fab0::~D3_13fab0() {}
per::D1_144720::~D1_144720() {}
per::D1_14a410::~D1_14a410() {}
per::D1_158860::~D1_158860() {}
per::D1_159eb0::~D1_159eb0() {}
per::D9_15f300::~D9_15f300() {}
per::D2_17cb80::~D2_17cb80() {}
per::D1_17ccf0::~D1_17ccf0() {}
per::D1_188c60::~D1_188c60() {}
per::D11_18c370::~D11_18c370() {}
per::D5_1a5400::~D5_1a5400() {}
per::D1_1aecb0::~D1_1aecb0() {}
per::D4_1b1800::~D4_1b1800() {}
per::D5_1bb040::~D5_1bb040() {}
per::D1_1d2690::~D1_1d2690() {}
per::D4_1dd8a0::~D4_1dd8a0() {}
per::D4_1e9be0::~D4_1e9be0() {}
per::D4_229210::~D4_229210() {}
per::D1_23be40::~D1_23be40() {}
per::D5_23f960::~D5_23f960() {}
per::D3_24cde0::~D3_24cde0() {}
per::D3_257f20::~D3_257f20() {}
per::D2_2614b0::~D2_2614b0() {}
per::D2_261840::~D2_261840() {}
per::D8_267ee0::~D8_267ee0() {}
per::D1_27a450::~D1_27a450() {}
per::D8_27da50::~D8_27da50() {}
per::D1_28ef10::~D1_28ef10() {}
per::D1_2b5000::~D1_2b5000() {}
per::D10_2b8200::~D10_2b8200() {}
per::D1_2e4730::~D1_2e4730() {}
per::D1_2e49a0::~D1_2e49a0() {}
per::D1_331300::~D1_331300() {}
per::D9_334b70::~D9_334b70() {}
per::D1_34b5b0::~D1_34b5b0() {}
per::D5_34cb20::~D5_34cb20() {}
per::D3_363da0::~D3_363da0() {}
per::D4_3700d0::~D4_3700d0() {}
per::D5_378d90::~D5_378d90() {}
per::D1_3829d0::~D1_3829d0() {}
per::D4_39f750::~D4_39f750() {}
per::D4_3a9df0::~D4_3a9df0() {}
per::D5_3d2fc0::~D5_3d2fc0() {}
per::D9_3e19b0::~D9_3e19b0() {}
per::D1_4053d0::~D1_4053d0() {}
per::D2_40fe20::~D2_40fe20() {}
per::D2_40fe90::~D2_40fe90() {}
per::D2_413bc0::~D2_413bc0() {}
per::D2_416360::~D2_416360() {}
per::D8_42c720::~D8_42c720() {}
per::D5_440a10::~D5_440a10() {}
per::D5_44d370::~D5_44d370() {}
per::D4_465510::~D4_465510() {}
per::D5_4703d0::~D5_4703d0() {}
per::D7_4e73c0::~D7_4e73c0() {}
per::D4_4fcc10::~D4_4fcc10() {}
per::D6_5084f0::~D6_5084f0() {}
per::D4_512d70::~D4_512d70() {}
per::D5_5449a0::~D5_5449a0() {}
per::D3_5502b0::~D3_5502b0() {}
per::D4_570490::~D4_570490() {}
per::D4_579320::~D4_579320() {}
per::D5_5837b0::~D5_5837b0() {}
per::D12_58e950::~D12_58e950() {}
per::D1_5aa960::~D1_5aa960() {}
per::D2_5ab400::~D2_5ab400() {}
per::D3_5ae4a0::~D3_5ae4a0() {}
per::D2_5b0fb0::~D2_5b0fb0() {}
per::D3_5b3bc0::~D3_5b3bc0() {}
per::D4_5bfc90::~D4_5bfc90() {}
per::D5_5cf6d0::~D5_5cf6d0() {}
per::D4_5fd170::~D4_5fd170() {}
per::D6_60dec0::~D6_60dec0() {}
per::D9_61bcc0::~D9_61bcc0() {}
per::D5_62dbb0::~D5_62dbb0() {}
per::D4_637a40::~D4_637a40() {}
per::D7_644750::~D7_644750() {}
per::D1_650f40::~D1_650f40() {}
// family 0x0007880 _ZN3per7D1_7880D1Ev
// family 0x0007ab0 _ZN3per7D5_7ab0D1Ev
// family 0x0007d20 _ZN3per7D2_7d20D1Ev
// family 0x001cf70 _ZN3per8D1_1cf70D1Ev
// family 0x0025f90 _ZN3per8D1_25f90D1Ev
// family 0x00266e0 _ZN3per8D1_266e0D1Ev
// family 0x00319f0 _ZN3per8D4_319f0D1Ev
// family 0x003d2d0 _ZN3per8D1_3d2d0D1Ev
// family 0x003d670 _ZN3per8D1_3d670D1Ev
// family 0x0041300 _ZN3per8D2_41300D1Ev
// family 0x004f9f0 _ZN3per8D8_4f9f0D1Ev
// family 0x0055fa0 _ZN3per8D1_55fa0D1Ev
// family 0x0056140 _ZN3per8D1_56140D1Ev
// family 0x00576a0 _ZN3per8D1_576a0D1Ev
// family 0x0057a40 _ZN3per8D1_57a40D1Ev
// family 0x005e410 _ZN3per8D3_5e410D1Ev
// family 0x0062e50 _ZN3per8D2_62e50D1Ev
// family 0x0064800 _ZN3per8D3_64800D1Ev
// family 0x006fd00 _ZN3per8D2_6fd00D1Ev
// family 0x0078400 _ZN3per8D6_78400D1Ev
// family 0x0079ac0 _ZN3per8D1_79ac0D1Ev
// family 0x0080920 _ZN3per8D2_80920D1Ev
// family 0x0084880 _ZN3per8D2_84880D1Ev
// family 0x0088650 _ZN3per8D3_88650D1Ev
// family 0x009a400 _ZN3per8D2_9a400D1Ev
// family 0x009c5c0 _ZN3per8D4_9c5c0D1Ev
// family 0x00aa030 _ZN3per8D3_aa030D1Ev
// family 0x00b9f00 _ZN3per8D6_b9f00D1Ev
// family 0x00bd6c0 _ZN3per8D3_bd6c0D1Ev
// family 0x00bd6f0 _ZN3per8D1_bd6f0D1Ev
// family 0x00c7f00 _ZN3per8D1_c7f00D1Ev
// family 0x00c91e0 _ZN3per8D2_c91e0D1Ev
// family 0x00cd3e0 _ZN3per8D1_cd3e0D1Ev
// family 0x00cec90 _ZN3per8D1_cec90D1Ev
// family 0x00d2980 _ZN3per8D9_d2980D1Ev
// family 0x00d2c90 _ZN3per8D1_d2c90D1Ev
// family 0x00d94d0 _ZN3per8D2_d94d0D1Ev
// family 0x00f6810 _ZN3per8D1_f6810D1Ev
// family 0x0121780 _ZN3per9D2_121780D1Ev
// family 0x01236a0 _ZN3per9D2_1236a0D1Ev
// family 0x012d690 _ZN3per9D4_12d690D1Ev
// family 0x0135f20 _ZN3per9D2_135f20D1Ev
// family 0x013fab0 _ZN3per9D3_13fab0D1Ev
// family 0x0144720 _ZN3per9D1_144720D1Ev
// family 0x014a410 _ZN3per9D1_14a410D1Ev
// family 0x0158860 _ZN3per9D1_158860D1Ev
// family 0x0159eb0 _ZN3per9D1_159eb0D1Ev
// family 0x015f300 _ZN3per9D9_15f300D1Ev
// family 0x017cb80 _ZN3per9D2_17cb80D1Ev
// family 0x017ccf0 _ZN3per9D1_17ccf0D1Ev
// family 0x0188c60 _ZN3per9D1_188c60D1Ev
// family 0x018c370 _ZN3per10D11_18c370D1Ev
// family 0x01a5400 _ZN3per9D5_1a5400D1Ev
// family 0x01aecb0 _ZN3per9D1_1aecb0D1Ev
// family 0x01b1800 _ZN3per9D4_1b1800D1Ev
// family 0x01bb040 _ZN3per9D5_1bb040D1Ev
// family 0x01d2690 _ZN3per9D1_1d2690D1Ev
// family 0x01dd8a0 _ZN3per9D4_1dd8a0D1Ev
// family 0x01e9be0 _ZN3per9D4_1e9be0D1Ev
// family 0x0229210 _ZN3per9D4_229210D1Ev
// family 0x023be40 _ZN3per9D1_23be40D1Ev
// family 0x023f960 _ZN3per9D5_23f960D1Ev
// family 0x024cde0 _ZN3per9D3_24cde0D1Ev
// family 0x0257f20 _ZN3per9D3_257f20D1Ev
// family 0x02614b0 _ZN3per9D2_2614b0D1Ev
// family 0x0261840 _ZN3per9D2_261840D1Ev
// family 0x0267ee0 _ZN3per9D8_267ee0D1Ev
// family 0x027a450 _ZN3per9D1_27a450D1Ev
// family 0x027da50 _ZN3per9D8_27da50D1Ev
// family 0x028ef10 _ZN3per9D1_28ef10D1Ev
// family 0x02b5000 _ZN3per9D1_2b5000D1Ev
// family 0x02b8200 _ZN3per10D10_2b8200D1Ev
// family 0x02e4730 _ZN3per9D1_2e4730D1Ev
// family 0x02e49a0 _ZN3per9D1_2e49a0D1Ev
// family 0x0331300 _ZN3per9D1_331300D1Ev
// family 0x0334b70 _ZN3per9D9_334b70D1Ev
// family 0x034b5b0 _ZN3per9D1_34b5b0D1Ev
// family 0x034cb20 _ZN3per9D5_34cb20D1Ev
// family 0x0363da0 _ZN3per9D3_363da0D1Ev
// family 0x03700d0 _ZN3per9D4_3700d0D1Ev
// family 0x0378d90 _ZN3per9D5_378d90D1Ev
// family 0x03829d0 _ZN3per9D1_3829d0D1Ev
// family 0x039f750 _ZN3per9D4_39f750D1Ev
// family 0x03a9df0 _ZN3per9D4_3a9df0D1Ev
// family 0x03d2fc0 _ZN3per9D5_3d2fc0D1Ev
// family 0x03e19b0 _ZN3per9D9_3e19b0D1Ev
// family 0x04053d0 _ZN3per9D1_4053d0D1Ev
// family 0x040fe20 _ZN3per9D2_40fe20D1Ev
// family 0x040fe90 _ZN3per9D2_40fe90D1Ev
// family 0x0413bc0 _ZN3per9D2_413bc0D1Ev
// family 0x0416360 _ZN3per9D2_416360D1Ev
// family 0x042c720 _ZN3per9D8_42c720D1Ev
// family 0x0440a10 _ZN3per9D5_440a10D1Ev
// family 0x044d370 _ZN3per9D5_44d370D1Ev
// family 0x0465510 _ZN3per9D4_465510D1Ev
// family 0x04703d0 _ZN3per9D5_4703d0D1Ev
// family 0x04e73c0 _ZN3per9D7_4e73c0D1Ev
// family 0x04fcc10 _ZN3per9D4_4fcc10D1Ev
// family 0x05084f0 _ZN3per9D6_5084f0D1Ev
// family 0x0512d70 _ZN3per9D4_512d70D1Ev
// family 0x05449a0 _ZN3per9D5_5449a0D1Ev
// family 0x05502b0 _ZN3per9D3_5502b0D1Ev
// family 0x0570490 _ZN3per9D4_570490D1Ev
// family 0x0579320 _ZN3per9D4_579320D1Ev
// family 0x05837b0 _ZN3per9D5_5837b0D1Ev
// family 0x058e950 _ZN3per10D12_58e950D1Ev
// family 0x05aa960 _ZN3per9D1_5aa960D1Ev
// family 0x05ab400 _ZN3per9D2_5ab400D1Ev
// family 0x05ae4a0 _ZN3per9D3_5ae4a0D1Ev
// family 0x05b0fb0 _ZN3per9D2_5b0fb0D1Ev
// family 0x05b3bc0 _ZN3per9D3_5b3bc0D1Ev
// family 0x05bfc90 _ZN3per9D4_5bfc90D1Ev
// family 0x05cf6d0 _ZN3per9D5_5cf6d0D1Ev
// family 0x05fd170 _ZN3per9D4_5fd170D1Ev
// family 0x060dec0 _ZN3per9D6_60dec0D1Ev
// family 0x061bcc0 _ZN3per9D9_61bcc0D1Ev
// family 0x062dbb0 _ZN3per9D5_62dbb0D1Ev
// family 0x0637a40 _ZN3per9D4_637a40D1Ev
// family 0x0644750 _ZN3per9D7_644750D1Ev
// family 0x0650f40 _ZN3per9D1_650f40D1Ev
