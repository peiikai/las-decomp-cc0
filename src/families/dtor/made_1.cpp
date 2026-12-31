// Destructors: made with std::make_shared. Written by tools/gen_dtors.py.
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
struct B1_800c0 { virtual ~B1_800c0(); char _[0x2a0]; };
struct alignas(16) D2_800c0 final : B1_800c0 { ~D2_800c0() { ended(); }; std::shared_ptr<Set<10>> m2a8; };
struct B1_87cc0 { virtual ~B1_87cc0(); char _[0x2a0]; };
struct alignas(16) D2_87cc0 : B1_87cc0 { ~D2_87cc0() { ended(); }; std::shared_ptr<Set<0>> m2a8; std::shared_ptr<Set<10>> m2b8; };
struct B1_87d90 { virtual ~B1_87d90(); char _[0x2a0]; };
struct alignas(16) D2_87d90 : B1_87d90 { ~D2_87d90() { ended(); }; std::shared_ptr<Set<0>> m2a8; std::shared_ptr<Set<10>> m2b8; };
struct D1_dc380 { ~D1_dc380() { ended(); }; };
struct D1_880930 { virtual ~D1_880930() { ended(); }; };
struct D1_880950 { virtual ~D1_880950() { ended(); }; };
struct B1_88b8c0 { virtual ~B1_88b8c0(); char _[0x2c8]; };
struct alignas(16) D2_88b8c0 : B1_88b8c0 { ~D2_88b8c0() { ended(); }; std::shared_ptr<Set<0>> m2d0; char _2e0[0x10]; std::shared_ptr<Set<1>> m2f0; };
struct B1_88b990 { virtual ~B1_88b990(); char _[0x2c8]; };
struct alignas(16) D2_88b990 : B1_88b990 { ~D2_88b990() { ended(); }; std::shared_ptr<Set<0>> m2d0; char _2e0[0x10]; std::shared_ptr<Set<1>> m2f0; };
struct L1_8f9860 { void* _0; ~L1_8f9860() { drop(_0); } };
struct B2_8f9860 { virtual ~B2_8f9860(); char _[0x390]; };
struct alignas(16) D3_8f9860 : B2_8f9860 { ~D3_8f9860() { ended(); }; L1_8f9860 m398; };
struct L1_8f98b0 { void* _0; ~L1_8f98b0() { drop(_0); } };
struct B2_8f98b0 { virtual ~B2_8f98b0(); char _[0x390]; };
struct alignas(16) D3_8f98b0 : B2_8f98b0 { ~D3_8f98b0() { ended(); }; L1_8f98b0 m398; };
struct P1_984a90 { virtual ~P1_984a90() { ended(); }; char _8[0x8]; std::function<void(Call<9>)> m10; };
struct L2_984a90 { void* _0; ~L2_984a90() { drop(_0); } };
struct L3_984a90 { void* _0; ~L3_984a90() { drop(_0); } };
struct B4_984a90 { virtual ~B4_984a90(); char _[0x2a8]; };
struct alignas(16) D5_984a90 : B4_984a90 { ~D5_984a90() { ended(); }; L3_984a90 m2b0; char _2b8[0x8]; L2_984a90 m2c0; char _2c8[0x8]; P1_984a90 m2d0; };
struct P1_984b20 { virtual ~P1_984b20() { ended(); }; char _8[0x8]; std::function<void(Call<9>)> m10; };
struct L2_984b20 { void* _0; ~L2_984b20() { drop(_0); } };
struct L3_984b20 { void* _0; ~L3_984b20() { drop(_0); } };
struct B4_984b20 { virtual ~B4_984b20(); char _[0x2a8]; };
struct alignas(16) D5_984b20 : B4_984b20 { ~D5_984b20() { ended(); }; L3_984b20 m2b0; char _2b8[0x8]; L2_984b20 m2c0; char _2c8[0x8]; P1_984b20 m2d0; };
struct L1_990f40 { void* _0; ~L1_990f40() { drop(_0); } };
struct B2_990f40 { virtual ~B2_990f40(); char _[0x2a8]; };
struct alignas(16) D3_990f40 : B2_990f40 { ~D3_990f40() { ended(); }; L1_990f40 m2b0; };
struct L1_990f90 { void* _0; ~L1_990f90() { drop(_0); } };
struct B2_990f90 { virtual ~B2_990f90(); char _[0x2a8]; };
struct alignas(16) D3_990f90 : B2_990f90 { ~D3_990f90() { ended(); }; L1_990f90 m2b0; };
struct P1_9da950 { virtual ~P1_9da950() { ended(); }; char _8[0x8]; std::function<void(Call<17>)> m10; };
struct B2_9da950 { virtual ~B2_9da950(); char _[0x2a0]; };
struct alignas(16) D3_9da950 : B2_9da950 { ~D3_9da950() { ended(); }; std::shared_ptr<Set<3>> m2a8; char _2b8[0x58]; P1_9da950 m310; };
struct P1_9daa20 { virtual ~P1_9daa20() { ended(); }; char _8[0x8]; std::function<void(Call<17>)> m10; };
struct B2_9daa20 { virtual ~B2_9daa20(); char _[0x2a0]; };
struct alignas(16) D3_9daa20 : B2_9daa20 { ~D3_9daa20() { ended(); }; std::shared_ptr<Set<4>> m2a8; char _2b8[0x58]; P1_9daa20 m310; };
struct B1_a000c0 { virtual ~B1_a000c0(); char _[0x2c8]; };
struct alignas(16) D2_a000c0 : B1_a000c0 { ~D2_a000c0() { ended(); }; std::shared_ptr<int> m2d0; };
struct B1_a00150 { virtual ~B1_a00150(); char _[0x2c8]; };
struct alignas(16) D2_a00150 : B1_a00150 { ~D2_a00150() { ended(); }; std::shared_ptr<int> m2d0; };
struct P1_a16ab0 { virtual ~P1_a16ab0() { ended(); }; char _8[0x8]; std::function<void(Call<17>)> m10; };
struct B2_a16ab0 { virtual ~B2_a16ab0(); char _[0x2a0]; };
struct alignas(16) D3_a16ab0 : B2_a16ab0 { ALWAYS ~D3_a16ab0() { ended(); }; std::shared_ptr<Set<20>> m2a8; std::weak_ptr<Set<10>> m2b8; std::weak_ptr<Set<23>> m2c8; char _2d8[0x8]; P1_a16ab0 m2e0; };
struct P1_a16bb0 { virtual ~P1_a16bb0() { ended(); }; char _8[0x8]; std::function<void(Call<17>)> m10; };
struct B2_a16bb0 { virtual ~B2_a16bb0(); char _[0x2a0]; };
struct alignas(16) D3_a16bb0 : B2_a16bb0 { ALWAYS ~D3_a16bb0() { ended(); }; std::shared_ptr<Set<23>> m2a8; std::weak_ptr<Set<14>> m2b8; std::weak_ptr<Set<14>> m2c8; char _2d8[0x8]; P1_a16bb0 m2e0; };
struct P1_a2b750 { virtual ~P1_a2b750() { ended(); }; char _8[0x8]; std::function<void(Call<17>)> m10; };
struct B2_a2b750 { virtual ~B2_a2b750(); char _[0x2a0]; };
struct alignas(16) D3_a2b750 : B2_a2b750 { ~D3_a2b750() { ended(); }; std::shared_ptr<Set<3>> m2a8; char _2b8[0x8]; P1_a2b750 m2c0; };
struct P1_a2b820 { virtual ~P1_a2b820() { ended(); }; char _8[0x8]; std::function<void(Call<28>)> m10; };
struct B2_a2b820 { virtual ~B2_a2b820(); char _[0x2a0]; };
struct alignas(16) D3_a2b820 : B2_a2b820 { ~D3_a2b820() { ended(); }; std::shared_ptr<int> m2a8; char _2b8[0x8]; P1_a2b820 m2c0; };
struct B1_a47120 { virtual ~B1_a47120(); char _[0x2a0]; };
struct alignas(16) D2_a47120 : B1_a47120 { ~D2_a47120() { ended(); }; std::shared_ptr<Set<20>> m2a8; std::shared_ptr<Set<10>> m2b8; };
struct B1_a471f0 { virtual ~B1_a471f0(); char _[0x2a0]; };
struct alignas(16) D2_a471f0 : B1_a471f0 { ~D2_a471f0() { ended(); }; std::shared_ptr<Set<20>> m2a8; std::shared_ptr<Set<10>> m2b8; };
struct P1_a4f200 { ~P1_a4f200(); long _0; };
struct L2_a4f200 { void* _0; ~L2_a4f200() { drop(_0); } };
struct B3_a4f200 { virtual ~B3_a4f200(); char _[0x2a0]; };
struct alignas(16) D4_a4f200 : B3_a4f200 { ~D4_a4f200() { ended(); }; std::weak_ptr<int> m2a8; char _2b8[0x8]; L2_a4f200 m2c0; P1_a4f200 m2c8; };
struct P1_a4f260 { ~P1_a4f260(); long _0; };
struct L2_a4f260 { void* _0; ~L2_a4f260() { drop(_0); } };
struct B3_a4f260 { virtual ~B3_a4f260(); char _[0x2a0]; };
struct alignas(16) D4_a4f260 : B3_a4f260 { ~D4_a4f260() { ended(); }; std::weak_ptr<int> m2a8; char _2b8[0x8]; L2_a4f260 m2c0; P1_a4f260 m2c8; };
struct L1_a55490 { void* _0; ~L1_a55490() { drop(_0); } };
struct B2_a55490 { virtual ~B2_a55490(); char _[0x2a8]; };
struct alignas(16) D3_a55490 : B2_a55490 { ~D3_a55490() { ended(); }; L1_a55490 m2b0; std::shared_ptr<Set<10>> m2b8; };
struct L1_a55520 { void* _0; ~L1_a55520() { drop(_0); } };
struct B2_a55520 { virtual ~B2_a55520(); char _[0x2a8]; };
struct alignas(16) D3_a55520 : B2_a55520 { ~D3_a55520() { ended(); }; L1_a55520 m2b0; std::shared_ptr<Set<10>> m2b8; };
struct B1_a82480 { virtual ~B1_a82480(); char _[0x2a0]; };
struct alignas(16) D2_a82480 : B1_a82480 { ~D2_a82480() { ended(); }; std::shared_ptr<int> m2a8; std::shared_ptr<int> m2b8; };
struct B1_a82550 { virtual ~B1_a82550(); char _[0x2a0]; };
struct alignas(16) D2_a82550 : B1_a82550 { ~D2_a82550() { ended(); }; std::shared_ptr<int> m2a8; std::shared_ptr<int> m2b8; };
struct B1_a93b50 { virtual ~B1_a93b50(); char _[0x2a0]; };
struct alignas(16) D2_a93b50 : B1_a93b50 { ~D2_a93b50() { ended(); }; std::shared_ptr<Set<20>> m2a8; std::shared_ptr<Set<0>> m2b8; };
struct B1_a93c20 { virtual ~B1_a93c20(); char _[0x2a0]; };
struct alignas(16) D2_a93c20 : B1_a93c20 { ~D2_a93c20() { ended(); }; std::shared_ptr<Set<20>> m2a8; std::shared_ptr<Set<0>> m2b8; };
struct P1_b32e10 { ~P1_b32e10(); long _0; };
struct B2_b32e10 { virtual ~B2_b32e10(); char _[0x340]; };
struct alignas(16) D3_b32e10 : B2_b32e10 { ~D3_b32e10() { ended(); }; P1_b32e10 m348; };
struct P1_b32e60 { ~P1_b32e60(); long _0; };
struct B2_b32e60 { virtual ~B2_b32e60(); char _[0x340]; };
struct alignas(16) D3_b32e60 : B2_b32e60 { ~D3_b32e60() { ended(); }; P1_b32e60 m348; };
struct P1_b32ec0 { ~P1_b32ec0(); long _0; };
struct B2_b32ec0 { virtual ~B2_b32ec0(); char _[0x340]; };
struct alignas(16) D3_b32ec0 final : B2_b32ec0 { ~D3_b32ec0() { ended(); }; P1_b32ec0 m348; };
struct B1_bb06a0 { virtual ~B1_bb06a0(); char _[0x2a0]; };
struct alignas(16) D2_bb06a0 : B1_bb06a0 { ALWAYS ~D2_bb06a0() { ended(); }; std::shared_ptr<Set<21>> m2a8; std::shared_ptr<Set<25>> m2b8; std::shared_ptr<Set<2>> m2c8; std::weak_ptr<Set<4>> m2d8; };
struct B1_c10f20 { virtual ~B1_c10f20(); char _[0x2f0]; };
struct alignas(16) D2_c10f20 : B1_c10f20 { ~D2_c10f20() { ended(); }; std::shared_ptr<int> m2f8; };
struct B1_c10fb0 { virtual ~B1_c10fb0(); char _[0x2f0]; };
struct alignas(16) D2_c10fb0 : B1_c10fb0 { ~D2_c10fb0() { ended(); }; std::shared_ptr<int> m2f8; };
struct B1_c11040 { virtual ~B1_c11040(); char _[0x2f0]; };
struct alignas(16) D2_c11040 final : B1_c11040 { ~D2_c11040() { ended(); }; std::shared_ptr<int> m2f8; };
struct B1_c87f40 { virtual ~B1_c87f40(); char _[0x460]; };
struct alignas(16) D2_c87f40 : B1_c87f40 { ~D2_c87f40() { ended(); }; std::shared_ptr<Set<10>> m468; };
struct B1_c87fd0 { virtual ~B1_c87fd0(); char _[0x460]; };
struct alignas(16) D2_c87fd0 : B1_c87fd0 { ~D2_c87fd0() { ended(); }; std::shared_ptr<Set<10>> m468; };
struct D1_d781d0 { ~D1_d781d0() { ended(); }; std::shared_ptr<Set<13>> m0; };
struct D1_d78240 { ~D1_d78240() { ended(); }; std::shared_ptr<Set<10>> m0; };
struct P1_dfc500 { ~P1_dfc500(); long _0; };
struct alignas(16) D2_dfc500 { virtual ~D2_dfc500() { ended(); }; char _8[0x5f18]; P1_dfc500 m5f20; };
struct P1_dfc550 { ~P1_dfc550(); long _0; };
struct alignas(16) D2_dfc550 { virtual ~D2_dfc550() { ended(); }; char _8[0x5f18]; P1_dfc550 m5f20; };
struct P1_dfc5a0 { ~P1_dfc5a0(); long _0; };
struct alignas(16) D2_dfc5a0 final { virtual ~D2_dfc5a0() { ended(); }; char _8[0x5f18]; P1_dfc5a0 m5f20; };
struct P1_e125f0 { ~P1_e125f0(); long _0; };
struct B2_e125f0 { virtual ~B2_e125f0(); char _[0x2a8]; };
struct alignas(16) D3_e125f0 : B2_e125f0 { ~D3_e125f0() { ended(); }; P1_e125f0 m2b0; };
struct P1_e12640 { ~P1_e12640(); long _0; };
struct B2_e12640 { virtual ~B2_e12640(); char _[0x2a8]; };
struct alignas(16) D3_e12640 : B2_e12640 { ~D3_e12640() { ended(); }; P1_e12640 m2b0; };
struct P1_e13690 { ~P1_e13690(); long _0; };
struct B2_e13690 { virtual ~B2_e13690(); char _[0x2a8]; };
struct alignas(16) D3_e13690 final : B2_e13690 { ~D3_e13690() { ended(); }; P1_e13690 m2b0; };
struct P1_e15ce0 { ~P1_e15ce0(); long _0[6]; };
struct B2_e15ce0 { virtual ~B2_e15ce0(); char _[0x2a8]; };
struct alignas(16) D3_e15ce0 final : B2_e15ce0 { ~D3_e15ce0() { ended(); }; P1_e15ce0 m2b0[6]; };
struct B1_e26ed0 { virtual ~B1_e26ed0(); char _[0x2a0]; };
struct alignas(16) D2_e26ed0 final : B1_e26ed0 { ~D2_e26ed0() { ended(); }; std::shared_ptr<int> m2a8; };
struct B1_e84da0 { virtual ~B1_e84da0(); char _[0xc8]; };
struct D2_e84da0 : B1_e84da0 { ~D2_e84da0() { ended(); }; std::shared_ptr<int> md0; };
struct B1_e84e30 { virtual ~B1_e84e30(); char _[0xc8]; };
struct D2_e84e30 : B1_e84e30 { ~D2_e84e30() { ended(); }; std::shared_ptr<int> md0; };
struct B1_ec50c0 { virtual ~B1_ec50c0(); char _[0x70]; };
struct D2_ec50c0 : B1_ec50c0 { ~D2_ec50c0() { ended(); }; std::shared_ptr<int> m78; };
struct B1_ec5150 { virtual ~B1_ec5150(); char _[0x70]; };
struct D2_ec5150 : B1_ec5150 { ~D2_ec5150() { ended(); }; std::shared_ptr<int> m78; };
struct B1_ec5460 { virtual ~B1_ec5460(); char _[0x5c8]; };
struct alignas(16) D2_ec5460 : B1_ec5460 { ~D2_ec5460() { ended(); }; std::shared_ptr<int> m5d0; };
struct B1_ec54f0 { virtual ~B1_ec54f0(); char _[0x5c8]; };
struct alignas(16) D2_ec54f0 : B1_ec54f0 { ~D2_ec54f0() { ended(); }; std::shared_ptr<int> m5d0; };
struct B1_8dafd0 { virtual ~B1_8dafd0(); char _[0x2c8]; };
struct A2_8dafd0 : B1_8dafd0 { ~A2_8dafd0() { ended(); }; std::shared_ptr<Set<0>> m2d0; char _2e0[0x10]; std::shared_ptr<Set<0>> m2f0; };
struct alignas(16) D3_8dafd0 : A2_8dafd0 { ALWAYS ~D3_8dafd0() { ended(); }; char _300[0x18]; std::shared_ptr<Set<1>> m318; };
struct B1_8db0f0 { virtual ~B1_8db0f0(); char _[0x2c8]; };
struct A2_8db0f0 : B1_8db0f0 { ~A2_8db0f0() { ended(); }; std::shared_ptr<Set<0>> m2d0; char _2e0[0x10]; std::shared_ptr<Set<0>> m2f0; };
struct alignas(16) D3_8db0f0 : A2_8db0f0 { ALWAYS ~D3_8db0f0() { ended(); }; char _300[0x18]; std::shared_ptr<Set<1>> m318; };
struct P1_a21780 { ~P1_a21780(); long _0; };
struct P2_a21780 { ~P2_a21780(); long _0; };
struct B3_a21780 { virtual ~B3_a21780(); char _[0x2a0]; };
struct alignas(16) D4_a21780 : B3_a21780 { ALWAYS ~D4_a21780() { ended(); }; std::shared_ptr<int> m2a8; std::shared_ptr<int> m2b8; P2_a21780 m2c8; char _2d0[0x10]; P1_a21780 m2e0; };
struct P1_a21860 { ~P1_a21860(); long _0; };
struct P2_a21860 { ~P2_a21860(); long _0; };
struct B3_a21860 { virtual ~B3_a21860(); char _[0x2a0]; };
struct alignas(16) D4_a21860 : B3_a21860 { ALWAYS ~D4_a21860() { ended(); }; std::shared_ptr<int> m2a8; std::shared_ptr<int> m2b8; P2_a21860 m2c8; char _2d0[0x10]; P1_a21860 m2e0; };
struct alignas(16) D1_ba2840 { ALWAYS virtual ~D1_ba2840() { ended(); }; std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<1>> m18; std::shared_ptr<Set<10>> m28; };
struct alignas(16) D1_ba2940 { ALWAYS virtual ~D1_ba2940() { ended(); }; std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<1>> m18; std::shared_ptr<Set<10>> m28; };
}
template class std::__shared_ptr_emplace<per::D2_800c0, std::allocator<per::D2_800c0>>;
template class std::__shared_ptr_emplace<per::D2_87cc0, std::allocator<per::D2_87cc0>>;
template class std::__shared_ptr_emplace<per::D2_87d90, std::allocator<per::D2_87d90>>;
template class std::__shared_ptr_emplace<per::D1_dc380, std::allocator<per::D1_dc380>>;
template class std::__shared_ptr_emplace<per::D1_880930, std::allocator<per::D1_880930>>;
template class std::__shared_ptr_emplace<per::D1_880950, std::allocator<per::D1_880950>>;
template class std::__shared_ptr_emplace<per::D2_88b8c0, std::allocator<per::D2_88b8c0>>;
template class std::__shared_ptr_emplace<per::D2_88b990, std::allocator<per::D2_88b990>>;
template class std::__shared_ptr_emplace<per::D3_8f9860, std::allocator<per::D3_8f9860>>;
template class std::__shared_ptr_emplace<per::D3_8f98b0, std::allocator<per::D3_8f98b0>>;
template class std::__shared_ptr_emplace<per::D5_984a90, std::allocator<per::D5_984a90>>;
template class std::__shared_ptr_emplace<per::D5_984b20, std::allocator<per::D5_984b20>>;
template class std::__shared_ptr_emplace<per::D3_990f40, std::allocator<per::D3_990f40>>;
template class std::__shared_ptr_emplace<per::D3_990f90, std::allocator<per::D3_990f90>>;
template class std::__shared_ptr_emplace<per::D3_9da950, std::allocator<per::D3_9da950>>;
template class std::__shared_ptr_emplace<per::D3_9daa20, std::allocator<per::D3_9daa20>>;
template class std::__shared_ptr_emplace<per::D2_a000c0, std::allocator<per::D2_a000c0>>;
template class std::__shared_ptr_emplace<per::D2_a00150, std::allocator<per::D2_a00150>>;
template class std::__shared_ptr_emplace<per::D3_a16ab0, std::allocator<per::D3_a16ab0>>;
template class std::__shared_ptr_emplace<per::D3_a16bb0, std::allocator<per::D3_a16bb0>>;
template class std::__shared_ptr_emplace<per::D3_a2b750, std::allocator<per::D3_a2b750>>;
template class std::__shared_ptr_emplace<per::D3_a2b820, std::allocator<per::D3_a2b820>>;
template class std::__shared_ptr_emplace<per::D2_a47120, std::allocator<per::D2_a47120>>;
template class std::__shared_ptr_emplace<per::D2_a471f0, std::allocator<per::D2_a471f0>>;
template class std::__shared_ptr_emplace<per::D4_a4f200, std::allocator<per::D4_a4f200>>;
template class std::__shared_ptr_emplace<per::D4_a4f260, std::allocator<per::D4_a4f260>>;
template class std::__shared_ptr_emplace<per::D3_a55490, std::allocator<per::D3_a55490>>;
template class std::__shared_ptr_emplace<per::D3_a55520, std::allocator<per::D3_a55520>>;
template class std::__shared_ptr_emplace<per::D2_a82480, std::allocator<per::D2_a82480>>;
template class std::__shared_ptr_emplace<per::D2_a82550, std::allocator<per::D2_a82550>>;
template class std::__shared_ptr_emplace<per::D2_a93b50, std::allocator<per::D2_a93b50>>;
template class std::__shared_ptr_emplace<per::D2_a93c20, std::allocator<per::D2_a93c20>>;
template class std::__shared_ptr_emplace<per::D3_b32e10, std::allocator<per::D3_b32e10>>;
template class std::__shared_ptr_emplace<per::D3_b32e60, std::allocator<per::D3_b32e60>>;
template class std::__shared_ptr_emplace<per::D3_b32ec0, std::allocator<per::D3_b32ec0>>;
template class std::__shared_ptr_emplace<per::D2_bb06a0, std::allocator<per::D2_bb06a0>>;
template class std::__shared_ptr_emplace<per::D2_c10f20, std::allocator<per::D2_c10f20>>;
template class std::__shared_ptr_emplace<per::D2_c10fb0, std::allocator<per::D2_c10fb0>>;
template class std::__shared_ptr_emplace<per::D2_c11040, std::allocator<per::D2_c11040>>;
template class std::__shared_ptr_emplace<per::D2_c87f40, std::allocator<per::D2_c87f40>>;
template class std::__shared_ptr_emplace<per::D2_c87fd0, std::allocator<per::D2_c87fd0>>;
template class std::__shared_ptr_emplace<per::D1_d781d0, std::allocator<per::D1_d781d0>>;
template class std::__shared_ptr_emplace<per::D1_d78240, std::allocator<per::D1_d78240>>;
template class std::__shared_ptr_emplace<per::D2_dfc500, std::allocator<per::D2_dfc500>>;
template class std::__shared_ptr_emplace<per::D2_dfc550, std::allocator<per::D2_dfc550>>;
template class std::__shared_ptr_emplace<per::D2_dfc5a0, std::allocator<per::D2_dfc5a0>>;
template class std::__shared_ptr_emplace<per::D3_e125f0, std::allocator<per::D3_e125f0>>;
template class std::__shared_ptr_emplace<per::D3_e12640, std::allocator<per::D3_e12640>>;
template class std::__shared_ptr_emplace<per::D3_e13690, std::allocator<per::D3_e13690>>;
template class std::__shared_ptr_emplace<per::D3_e15ce0, std::allocator<per::D3_e15ce0>>;
template class std::__shared_ptr_emplace<per::D2_e26ed0, std::allocator<per::D2_e26ed0>>;
template class std::__shared_ptr_emplace<per::D2_e84da0, std::allocator<per::D2_e84da0>>;
template class std::__shared_ptr_emplace<per::D2_e84e30, std::allocator<per::D2_e84e30>>;
template class std::__shared_ptr_emplace<per::D2_ec50c0, std::allocator<per::D2_ec50c0>>;
template class std::__shared_ptr_emplace<per::D2_ec5150, std::allocator<per::D2_ec5150>>;
template class std::__shared_ptr_emplace<per::D2_ec5460, std::allocator<per::D2_ec5460>>;
template class std::__shared_ptr_emplace<per::D2_ec54f0, std::allocator<per::D2_ec54f0>>;
template class std::__shared_ptr_emplace<per::D3_8dafd0, std::allocator<per::D3_8dafd0>>;
template class std::__shared_ptr_emplace<per::D3_8db0f0, std::allocator<per::D3_8db0f0>>;
template class std::__shared_ptr_emplace<per::D4_a21780, std::allocator<per::D4_a21780>>;
template class std::__shared_ptr_emplace<per::D4_a21860, std::allocator<per::D4_a21860>>;
template class std::__shared_ptr_emplace<per::D1_ba2840, std::allocator<per::D1_ba2840>>;
template class std::__shared_ptr_emplace<per::D1_ba2940, std::allocator<per::D1_ba2940>>;
// family 0x00800c0 _ZNSt3__120__shared_ptr_emplaceIN3per8D2_800c0ENS_9allocatorIS2_EEE16__on_zero_sharedEv
// family 0x0087cc0 _ZNSt3__120__shared_ptr_emplaceIN3per8D2_87cc0ENS_9allocatorIS2_EEED2Ev
// family 0x0087d90 _ZNSt3__120__shared_ptr_emplaceIN3per8D2_87d90ENS_9allocatorIS2_EEED0Ev
// family 0x00dc380 _ZNSt3__120__shared_ptr_emplaceIN3per8D1_dc380ENS_9allocatorIS2_EEED0Ev
// family 0x0880930 _ZNSt3__120__shared_ptr_emplaceIN3per9D1_880930ENS_9allocatorIS2_EEED2Ev
// family 0x0880950 _ZNSt3__120__shared_ptr_emplaceIN3per9D1_880950ENS_9allocatorIS2_EEED0Ev
// family 0x088b8c0 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_88b8c0ENS_9allocatorIS2_EEED2Ev
// family 0x088b990 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_88b990ENS_9allocatorIS2_EEED0Ev
// family 0x08f9860 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_8f9860ENS_9allocatorIS2_EEED2Ev
// family 0x08f98b0 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_8f98b0ENS_9allocatorIS2_EEED0Ev
// family 0x0984a90 _ZNSt3__120__shared_ptr_emplaceIN3per9D5_984a90ENS_9allocatorIS2_EEED2Ev
// family 0x0984b20 _ZNSt3__120__shared_ptr_emplaceIN3per9D5_984b20ENS_9allocatorIS2_EEED0Ev
// family 0x0990f40 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_990f40ENS_9allocatorIS2_EEED2Ev
// family 0x0990f90 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_990f90ENS_9allocatorIS2_EEED0Ev
// family 0x09da950 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_9da950ENS_9allocatorIS2_EEED2Ev
// family 0x09daa20 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_9daa20ENS_9allocatorIS2_EEED0Ev
// family 0x0a000c0 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_a000c0ENS_9allocatorIS2_EEED2Ev
// family 0x0a00150 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_a00150ENS_9allocatorIS2_EEED0Ev
// family 0x0a16ab0 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_a16ab0ENS_9allocatorIS2_EEED2Ev
// family 0x0a16bb0 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_a16bb0ENS_9allocatorIS2_EEED0Ev
// family 0x0a2b750 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_a2b750ENS_9allocatorIS2_EEED2Ev
// family 0x0a2b820 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_a2b820ENS_9allocatorIS2_EEED0Ev
// family 0x0a47120 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_a47120ENS_9allocatorIS2_EEED2Ev
// family 0x0a471f0 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_a471f0ENS_9allocatorIS2_EEED0Ev
// family 0x0a4f200 _ZNSt3__120__shared_ptr_emplaceIN3per9D4_a4f200ENS_9allocatorIS2_EEED2Ev
// family 0x0a4f260 _ZNSt3__120__shared_ptr_emplaceIN3per9D4_a4f260ENS_9allocatorIS2_EEED0Ev
// family 0x0a55490 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_a55490ENS_9allocatorIS2_EEED2Ev
// family 0x0a55520 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_a55520ENS_9allocatorIS2_EEED0Ev
// family 0x0a82480 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_a82480ENS_9allocatorIS2_EEED2Ev
// family 0x0a82550 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_a82550ENS_9allocatorIS2_EEED0Ev
// family 0x0a93b50 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_a93b50ENS_9allocatorIS2_EEED2Ev
// family 0x0a93c20 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_a93c20ENS_9allocatorIS2_EEED0Ev
// family 0x0b32e10 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_b32e10ENS_9allocatorIS2_EEED2Ev
// family 0x0b32e60 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_b32e60ENS_9allocatorIS2_EEED0Ev
// family 0x0b32ec0 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_b32ec0ENS_9allocatorIS2_EEE16__on_zero_sharedEv
// family 0x0bb06a0 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_bb06a0ENS_9allocatorIS2_EEED2Ev
// family 0x0c10f20 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_c10f20ENS_9allocatorIS2_EEED2Ev
// family 0x0c10fb0 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_c10fb0ENS_9allocatorIS2_EEED0Ev
// family 0x0c11040 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_c11040ENS_9allocatorIS2_EEE16__on_zero_sharedEv
// family 0x0c87f40 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_c87f40ENS_9allocatorIS2_EEED2Ev
// family 0x0c87fd0 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_c87fd0ENS_9allocatorIS2_EEED0Ev
// family 0x0d781d0 _ZNSt3__120__shared_ptr_emplaceIN3per9D1_d781d0ENS_9allocatorIS2_EEED2Ev
// family 0x0d78240 _ZNSt3__120__shared_ptr_emplaceIN3per9D1_d78240ENS_9allocatorIS2_EEED0Ev
// family 0x0dfc500 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_dfc500ENS_9allocatorIS2_EEED2Ev
// family 0x0dfc550 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_dfc550ENS_9allocatorIS2_EEED0Ev
// family 0x0dfc5a0 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_dfc5a0ENS_9allocatorIS2_EEE16__on_zero_sharedEv
// family 0x0e125f0 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_e125f0ENS_9allocatorIS2_EEED2Ev
// family 0x0e12640 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_e12640ENS_9allocatorIS2_EEED0Ev
// family 0x0e13690 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_e13690ENS_9allocatorIS2_EEE16__on_zero_sharedEv
// family 0x0e15ce0 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_e15ce0ENS_9allocatorIS2_EEE16__on_zero_sharedEv
// family 0x0e26ed0 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_e26ed0ENS_9allocatorIS2_EEE16__on_zero_sharedEv
// family 0x0e84da0 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_e84da0ENS_9allocatorIS2_EEED2Ev
// family 0x0e84e30 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_e84e30ENS_9allocatorIS2_EEED0Ev
// family 0x0ec50c0 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_ec50c0ENS_9allocatorIS2_EEED2Ev
// family 0x0ec5150 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_ec5150ENS_9allocatorIS2_EEED0Ev
// family 0x0ec5460 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_ec5460ENS_9allocatorIS2_EEED2Ev
// family 0x0ec54f0 _ZNSt3__120__shared_ptr_emplaceIN3per9D2_ec54f0ENS_9allocatorIS2_EEED0Ev
// family 0x08dafd0 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_8dafd0ENS_9allocatorIS2_EEED2Ev
// family 0x08db0f0 _ZNSt3__120__shared_ptr_emplaceIN3per9D3_8db0f0ENS_9allocatorIS2_EEED0Ev
// family 0x0a21780 _ZNSt3__120__shared_ptr_emplaceIN3per9D4_a21780ENS_9allocatorIS2_EEED2Ev
// family 0x0a21860 _ZNSt3__120__shared_ptr_emplaceIN3per9D4_a21860ENS_9allocatorIS2_EEED0Ev
// family 0x0ba2840 _ZNSt3__120__shared_ptr_emplaceIN3per9D1_ba2840ENS_9allocatorIS2_EEED2Ev
// family 0x0ba2940 _ZNSt3__120__shared_ptr_emplaceIN3per9D1_ba2940ENS_9allocatorIS2_EEED0Ev
