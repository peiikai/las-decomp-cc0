// build: lto
// Objects made with std::make_shared. Written by tools/gen_makes.py.
// The classes hold what their constructors store; members are named after their offsets, and names and gaps are not known.
#include <memory>
#define KEEP __attribute__((used))
namespace nn { namespace util {
struct Vector3f { long a, b; __attribute__((visibility("default"))) static const Vector3f ConstantZero, ConstantOne, ConstantUnitX, ConstantUnitY, ConstantUnitZ; };
struct Quaternion { long a, b; __attribute__((visibility("default"))) static const Quaternion ConstantIdentity; };
} }
namespace per {
struct Setup;
typedef float V4 __attribute__((vector_size(16)));
typedef int I4 __attribute__((vector_size(16)));
struct Name { const char* text; unsigned long length; };
struct Based : std::enable_shared_from_this<Based> { virtual ~Based(); };
struct B_a9c060 : Based { B_a9c060(const Setup&); ~B_a9c060() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_a9c060 : B_a9c060 { C_a9c060(const Setup& a1) : B_a9c060(a1) { ma4 |= 0x1001; } ~C_a9c060() override; long m2a8 = 0; long m2b0 = 0; int m2b8 = 0; };
KEEP void make_a9c060(std::shared_ptr<B_a9c060>& p, const Setup& a1) { p = std::make_shared<C_a9c060>(a1); p = std::make_shared<C_a9c060>(a1); }
struct B_aa6d30 { B_aa6d30(); ~B_aa6d30(); char _0[0x70]; };
__attribute__((noinline)) std::shared_ptr<B_aa6d30> make_aa6d30() { return std::make_shared<B_aa6d30>(); }
KEEP void use_aa6d30(std::shared_ptr<B_aa6d30>& p) { p = make_aa6d30(); p = make_aa6d30(); }
struct B_ab3680 : Based { B_ab3680(const Setup&); ~B_ab3680() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_ab3680 : B_ab3680 { C_ab3680(const Setup& a1) : B_ab3680(a1) { ma4 |= 0x1001; } ~C_ab3680() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; int m2d8 = 0; };
KEEP void make_ab3680(std::shared_ptr<B_ab3680>& p, const Setup& a1) { p = std::make_shared<C_ab3680>(a1); p = std::make_shared<C_ab3680>(a1); }
struct B_ac3990 { B_ac3990(); ~B_ac3990(); char _0[0x70]; };
__attribute__((noinline)) std::shared_ptr<B_ac3990> make_ac3990() { return std::make_shared<B_ac3990>(); }
KEEP void use_ac3990(std::shared_ptr<B_ac3990>& p) { p = make_ac3990(); p = make_ac3990(); }
struct B_ac55c0 : Based { B_ac55c0(const Setup&); ~B_ac55c0() override; char _18[0x498]; };
struct alignas(16) C_ac55c0 : B_ac55c0 { C_ac55c0(const Setup& a1) : B_ac55c0(a1) {  } ~C_ac55c0() override; };
KEEP void make_ac55c0(std::shared_ptr<B_ac55c0>& p, const Setup& a1) { p = std::make_shared<C_ac55c0>(a1); p = std::make_shared<C_ac55c0>(a1); }
struct alignas(16) B_adae60 { B_adae60(const Setup&, const Setup&); ~B_adae60(); char _0[0x2f0]; };
__attribute__((noinline)) std::shared_ptr<B_adae60> make_adae60(const Setup& a1, const Setup& a2) { return std::make_shared<B_adae60>(a1, a2); }
KEEP void use_adae60(std::shared_ptr<B_adae60>& p, const Setup& a1, const Setup& a2) { p = make_adae60(a1, a2); p = make_adae60(a1, a2); }
struct alignas(16) B_adf050 { B_adf050(const Setup&, const Setup&); ~B_adf050(); char _0[0x3b0]; };
__attribute__((noinline)) std::shared_ptr<B_adf050> make_adf050(const Setup& a1, const Setup& a2) { return std::make_shared<B_adf050>(a1, a2); }
KEEP void use_adf050(std::shared_ptr<B_adf050>& p, const Setup& a1, const Setup& a2) { p = make_adf050(a1, a2); p = make_adf050(a1, a2); }
struct alignas(16) B_ae0c40 { B_ae0c40(const Setup&, const Setup&); ~B_ae0c40(); char _0[0x3c0]; };
__attribute__((noinline)) std::shared_ptr<B_ae0c40> make_ae0c40(const Setup& a1, const Setup& a2) { return std::make_shared<B_ae0c40>(a1, a2); }
KEEP void use_ae0c40(std::shared_ptr<B_ae0c40>& p, const Setup& a1, const Setup& a2) { p = make_ae0c40(a1, a2); p = make_ae0c40(a1, a2); }
struct B_aef420 : Based { B_aef420(const Setup&); ~B_aef420() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_aef420 : B_aef420 { C_aef420(const Setup& a1) : B_aef420(a1) { ma4 |= 0x1000; } ~C_aef420() override; long m2a8 = 0; long m2b0 = 0; };
KEEP void make_aef420(std::shared_ptr<B_aef420>& p, const Setup& a1) { p = std::make_shared<C_aef420>(a1); p = std::make_shared<C_aef420>(a1); }
struct B_b0cf20 { B_b0cf20(); ~B_b0cf20(); char _0[0x70]; };
__attribute__((noinline)) std::shared_ptr<B_b0cf20> make_b0cf20() { return std::make_shared<B_b0cf20>(); }
KEEP void use_b0cf20(std::shared_ptr<B_b0cf20>& p) { p = make_b0cf20(); p = make_b0cf20(); }
struct B_b0de70 : Based { B_b0de70(const Setup&); ~B_b0de70() override; char _18[0x8c]; unsigned short ma4; char _a6[0x4ea]; };
struct alignas(16) C_b0de70 : B_b0de70 { C_b0de70(const Setup& a1) : B_b0de70(a1) { ma4 |= 0x1001; } ~C_b0de70() override; };
KEEP void make_b0de70(std::shared_ptr<B_b0de70>& p, const Setup& a1) { p = std::make_shared<C_b0de70>(a1); p = std::make_shared<C_b0de70>(a1); }
struct B_b15960 { B_b15960(); ~B_b15960(); char _0[0x70]; };
__attribute__((noinline)) std::shared_ptr<B_b15960> make_b15960() { return std::make_shared<B_b15960>(); }
KEEP void use_b15960(std::shared_ptr<B_b15960>& p) { p = make_b15960(); p = make_b15960(); }
struct B_b1c0c0 { B_b1c0c0(); ~B_b1c0c0(); char _0[0x70]; };
__attribute__((noinline)) std::shared_ptr<B_b1c0c0> make_b1c0c0() { return std::make_shared<B_b1c0c0>(); }
KEEP void use_b1c0c0(std::shared_ptr<B_b1c0c0>& p) { p = make_b1c0c0(); p = make_b1c0c0(); }
struct B_b20b90 : Based { B_b20b90(const Setup&); ~B_b20b90() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_b20b90 : B_b20b90 { C_b20b90(const Setup& a1) : B_b20b90(a1) { ma4 |= 0x1001; } ~C_b20b90() override; long m2a8 = 0; long m2b0 = 0; int m2b8 = -1; char _2bc[0x4]; long m2c0 = 0; long m2c8 = 0; char _2d0[0x10]; };
KEEP void make_b20b90(std::shared_ptr<B_b20b90>& p, const Setup& a1) { p = std::make_shared<C_b20b90>(a1); p = std::make_shared<C_b20b90>(a1); }
struct B_b2ede0 : Based { B_b2ede0(const Setup&); ~B_b2ede0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_b2ede0 : B_b2ede0 { C_b2ede0(const Setup& a1) : B_b2ede0(a1) { ma4 |= 0x1000; } ~C_b2ede0() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; long m2e8 = 0; long m2f0 = 0; long m2f8 = 0; long m300 = 0; long m308 = 0; long m310 = 0; long m318 = 0; long m320 = 0; long m328 = 0; long m330 = 0; long m338 = 0; long m340 = 0; };
KEEP void make_b2ede0(std::shared_ptr<B_b2ede0>& p, const Setup& a1) { p = std::make_shared<C_b2ede0>(a1); p = std::make_shared<C_b2ede0>(a1); }
struct B_b33580 : Based { B_b33580(const Setup&); ~B_b33580() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_b33580 : B_b33580 { C_b33580(const Setup& a1) : B_b33580(a1) { ma4 |= 0x1001; } ~C_b33580() override; long m2a8 = 0; long m2b0 = 0; char m2b8 = 1; };
KEEP void make_b33580(std::shared_ptr<B_b33580>& p, const Setup& a1) { p = std::make_shared<C_b33580>(a1); p = std::make_shared<C_b33580>(a1); }
struct B_b95cb0 : Based { B_b95cb0(const Setup&); ~B_b95cb0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_b95cb0 : B_b95cb0 { C_b95cb0(const Setup& a1) : B_b95cb0(a1) { ma4 |= 0x1001; } ~C_b95cb0() override; long m2a8 = 0; long m2b0 = 0; short m2b8 = 0; };
KEEP void make_b95cb0(std::shared_ptr<B_b95cb0>& p, const Setup& a1) { p = std::make_shared<C_b95cb0>(a1); p = std::make_shared<C_b95cb0>(a1); }
struct B_ba7d00 : Based { B_ba7d00(const Setup&); ~B_ba7d00() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_ba7d00 : B_ba7d00 { C_ba7d00(const Setup& a1) : B_ba7d00(a1) { ma4 |= 0x1001; } ~C_ba7d00() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; };
KEEP void make_ba7d00(std::shared_ptr<B_ba7d00>& p, const Setup& a1) { p = std::make_shared<C_ba7d00>(a1); p = std::make_shared<C_ba7d00>(a1); }
struct B_ba9ee0 : Based { B_ba9ee0(const Setup&); ~B_ba9ee0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_ba9ee0 : B_ba9ee0 { C_ba9ee0(const Setup& a1) : B_ba9ee0(a1) { ma4 |= 0x1001; } ~C_ba9ee0() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; };
KEEP void make_ba9ee0(std::shared_ptr<B_ba9ee0>& p, const Setup& a1) { p = std::make_shared<C_ba9ee0>(a1); p = std::make_shared<C_ba9ee0>(a1); }
struct B_bae180 : Based { B_bae180(const Setup&); ~B_bae180() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_bae180 : B_bae180 { C_bae180(const Setup& a1) : B_bae180(a1) { ma4 |= 0x1002; } ~C_bae180() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; short m2e8 = 0; };
KEEP void make_bae180(std::shared_ptr<B_bae180>& p, const Setup& a1) { p = std::make_shared<C_bae180>(a1); p = std::make_shared<C_bae180>(a1); }
struct B_bc1370 : Based { B_bc1370(const Setup&); ~B_bc1370() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_bc1370 : B_bc1370 { C_bc1370(const Setup& a1) : B_bc1370(a1) { ma4 |= 0x1001; } ~C_bc1370() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; int m2e8 = 0; };
KEEP void make_bc1370(std::shared_ptr<B_bc1370>& p, const Setup& a1) { p = std::make_shared<C_bc1370>(a1); p = std::make_shared<C_bc1370>(a1); }
struct B_bc79f0 : Based { B_bc79f0(const Setup&); ~B_bc79f0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_bc79f0 : B_bc79f0 { C_bc79f0(const Setup& a1) : B_bc79f0(a1) { ma4 |= 0x1001; } ~C_bc79f0() override; long m2a8 = 0; long m2b0 = 0; int m2b8 = 0; };
KEEP void make_bc79f0(std::shared_ptr<B_bc79f0>& p, const Setup& a1) { p = std::make_shared<C_bc79f0>(a1); p = std::make_shared<C_bc79f0>(a1); }
struct B_c02970 { B_c02970(); ~B_c02970(); char _0[0x70]; };
__attribute__((noinline)) std::shared_ptr<B_c02970> make_c02970() { return std::make_shared<B_c02970>(); }
KEEP void use_c02970(std::shared_ptr<B_c02970>& p) { p = make_c02970(); p = make_c02970(); }
struct B_c043e0 : Based { B_c043e0(const Setup&); ~B_c043e0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_c043e0 : B_c043e0 { C_c043e0(const Setup& a1) : B_c043e0(a1) { ma4 |= 0x1000; } ~C_c043e0() override; long m2a8 = 0; long m2b0 = 0; };
KEEP void make_c043e0(std::shared_ptr<B_c043e0>& p, const Setup& a1) { p = std::make_shared<C_c043e0>(a1); p = std::make_shared<C_c043e0>(a1); }
struct B_c20670 : Based { B_c20670(const Setup&); ~B_c20670() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_c20670 : B_c20670 { C_c20670(const Setup& a1) : B_c20670(a1) { ma4 |= 0x1000; } ~C_c20670() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; long m2e8 = 0; long m2f0 = 0; long m2f8 = 0; long m300 = 0; long m308 = 0; long m310 = 0; long m318 = 0; long m320 = 0; int m328 = 0; };
KEEP void make_c20670(std::shared_ptr<B_c20670>& p, const Setup& a1) { p = std::make_shared<C_c20670>(a1); p = std::make_shared<C_c20670>(a1); }
struct B_c28f10 : Based { B_c28f10(const Setup&); ~B_c28f10() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_c28f10 : B_c28f10 { C_c28f10(const Setup& a1) : B_c28f10(a1) { ma4 |= 0x1001; } ~C_c28f10() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; char m2e8 = -1; };
KEEP void make_c28f10(std::shared_ptr<B_c28f10>& p, const Setup& a1) { p = std::make_shared<C_c28f10>(a1); p = std::make_shared<C_c28f10>(a1); }
struct B_c337f0 : Based { B_c337f0(const Setup&); ~B_c337f0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_c337f0 : B_c337f0 { C_c337f0(const Setup& a1) : B_c337f0(a1) { ma4 |= 0x1001; } ~C_c337f0() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; char m2d8 = 0; };
KEEP void make_c337f0(std::shared_ptr<B_c337f0>& p, const Setup& a1) { p = std::make_shared<C_c337f0>(a1); p = std::make_shared<C_c337f0>(a1); }
struct B_c63b30 { B_c63b30(const Setup&); ~B_c63b30(); char _0[0x70]; };
__attribute__((noinline)) std::shared_ptr<B_c63b30> make_c63b30(const Setup& a1) { return std::make_shared<B_c63b30>(a1); }
KEEP void use_c63b30(std::shared_ptr<B_c63b30>& p, const Setup& a1) { p = make_c63b30(a1); p = make_c63b30(a1); }
struct B_c6bbf0 : Based { B_c6bbf0(const Setup&, const Name&); ~B_c6bbf0() override; char _18[0x2c8]; };
struct alignas(16) C_c6bbf0 : B_c6bbf0 { C_c6bbf0(const Setup& a1) : B_c6bbf0(a1, Name{"ObjSinkingSword", 15}) {  } ~C_c6bbf0() override; };
KEEP void make_c6bbf0(std::shared_ptr<B_c6bbf0>& p, const Setup& a1) { p = std::make_shared<C_c6bbf0>(a1); p = std::make_shared<C_c6bbf0>(a1); }
struct B_c74f90 : Based { B_c74f90(const Setup&); ~B_c74f90() override; char _18[0x290]; };
struct alignas(16) C_c74f90 : B_c74f90 { C_c74f90(const Setup& a1) : B_c74f90(a1) {  } ~C_c74f90() override; long m2a8 = 0; long m2b0 = 0; };
KEEP void make_c74f90(std::shared_ptr<B_c74f90>& p, const Setup& a1) { p = std::make_shared<C_c74f90>(a1); p = std::make_shared<C_c74f90>(a1); }
struct B_c75ff0 : Based { B_c75ff0(const Setup&); ~B_c75ff0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_c75ff0 : B_c75ff0 { C_c75ff0(const Setup& a1) : B_c75ff0(a1) { ma4 |= 0x1001; } ~C_c75ff0() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; };
KEEP void make_c75ff0(std::shared_ptr<B_c75ff0>& p, const Setup& a1) { p = std::make_shared<C_c75ff0>(a1); p = std::make_shared<C_c75ff0>(a1); }
struct B_c77b70 : Based { B_c77b70(const Setup&); ~B_c77b70() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_c77b70 : B_c77b70 { C_c77b70(const Setup& a1) : B_c77b70(a1) { ma4 |= 0x1001; } ~C_c77b70() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; char m2d8 = 0; };
KEEP void make_c77b70(std::shared_ptr<B_c77b70>& p, const Setup& a1) { p = std::make_shared<C_c77b70>(a1); p = std::make_shared<C_c77b70>(a1); }
struct B_cb4440 : Based { B_cb4440(const Setup&); ~B_cb4440() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_cb4440 : B_cb4440 { C_cb4440(const Setup& a1) : B_cb4440(a1) { ma4 |= 0x1001; } ~C_cb4440() override; long m2a8 = 0; long m2b0 = 0; int m2b8 = 0; };
KEEP void make_cb4440(std::shared_ptr<B_cb4440>& p, const Setup& a1) { p = std::make_shared<C_cb4440>(a1); p = std::make_shared<C_cb4440>(a1); }
struct B_cbe1e0 : Based { B_cbe1e0(const Setup&); ~B_cbe1e0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_cbe1e0 : B_cbe1e0 { C_cbe1e0(const Setup& a1) : B_cbe1e0(a1) { ma4 |= 0x1000; } ~C_cbe1e0() override; long m2a8 = 0; long m2b0 = 0; };
KEEP void make_cbe1e0(std::shared_ptr<B_cbe1e0>& p, const Setup& a1) { p = std::make_shared<C_cbe1e0>(a1); p = std::make_shared<C_cbe1e0>(a1); }
struct B_cd4ae0 : Based { B_cd4ae0(const Setup&); ~B_cd4ae0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x362]; };
struct alignas(16) C_cd4ae0 : B_cd4ae0 { C_cd4ae0(const Setup& a1) : B_cd4ae0(a1) { ma4 |= 0x1008; } ~C_cd4ae0() override; long m408 = 0; long m410 = 0; long m418 = 0; long m420 = 0; long m428 = 0; long m430 = 0; };
KEEP void make_cd4ae0(std::shared_ptr<B_cd4ae0>& p, const Setup& a1) { p = std::make_shared<C_cd4ae0>(a1); p = std::make_shared<C_cd4ae0>(a1); }
struct B_ce2650 { B_ce2650(); ~B_ce2650(); char _0[0x68]; };
__attribute__((noinline)) std::shared_ptr<B_ce2650> make_ce2650() { return std::make_shared<B_ce2650>(); }
KEEP void use_ce2650(std::shared_ptr<B_ce2650>& p) { p = make_ce2650(); p = make_ce2650(); }
struct B_ceac60 : Based { B_ceac60(const Setup&); ~B_ceac60() override; char _18[0x3d0]; };
struct alignas(16) C_ceac60 : B_ceac60 { C_ceac60(const Setup& a1) : B_ceac60(a1) {  } ~C_ceac60() override; long m3e8 = 0; long m3f0 = 0; long m3f8 = 0; char _400[0x68]; long m468 = 0; long m470 = 0; char m478 = 1; };
KEEP void make_ceac60(std::shared_ptr<B_ceac60>& p, const Setup& a1) { p = std::make_shared<C_ceac60>(a1); p = std::make_shared<C_ceac60>(a1); }
struct B_cff870 : Based { B_cff870(const Setup&); ~B_cff870() override; char _18[0x8c]; unsigned short ma4; char _a6[0x20a]; };
struct alignas(16) C_cff870 : B_cff870 { C_cff870(const Setup& a1) : B_cff870(a1) { ma4 |= 0x4009; } ~C_cff870() override; };
KEEP void make_cff870(std::shared_ptr<B_cff870>& p, const Setup& a1) { p = std::make_shared<C_cff870>(a1); p = std::make_shared<C_cff870>(a1); }
struct alignas(16) B_d06860_calm { B_d06860_calm(const Setup&, const Setup&, const Setup&, int) noexcept; ~B_d06860_calm(); char _0[0xd0]; };
__attribute__((noinline)) std::shared_ptr<B_d06860_calm> make_d06860_calm(const Setup& a1, const Setup& a2, const Setup& a3, int a4) { return std::make_shared<B_d06860_calm>(a1, a2, a3, a4); }
KEEP void use_d06860_calm(std::shared_ptr<B_d06860_calm>& p, const Setup& a1, const Setup& a2, const Setup& a3, int a4) { p = make_d06860_calm(a1, a2, a3, a4); p = make_d06860_calm(a1, a2, a3, a4); }
struct B_def260 { B_def260(); ~B_def260(); char _0[0x60]; };
__attribute__((noinline)) std::shared_ptr<B_def260> make_def260() { return std::make_shared<B_def260>(); }
KEEP void use_def260(std::shared_ptr<B_def260>& p) { p = make_def260(); p = make_def260(); }
}
// family 0x0a9c060 _ZNSt3__110shared_ptrIN3per8C_a9c060EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0aa6d30 _ZN3per11make_aa6d30Ev
// family 0x0ab3680 _ZNSt3__110shared_ptrIN3per8C_ab3680EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0ac3990 _ZN3per11make_ac3990Ev
// family 0x0ac55c0 _ZNSt3__110shared_ptrIN3per8C_ac55c0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0adae60 _ZN3per11make_adae60ERKNS_5SetupES2_
// family 0x0adf050 _ZN3per11make_adf050ERKNS_5SetupES2_
// family 0x0ae0c40 _ZN3per11make_ae0c40ERKNS_5SetupES2_
// family 0x0aef420 _ZNSt3__110shared_ptrIN3per8C_aef420EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0b0cf20 _ZN3per11make_b0cf20Ev
// family 0x0b0de70 _ZNSt3__110shared_ptrIN3per8C_b0de70EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0b15960 _ZN3per11make_b15960Ev
// family 0x0b1c0c0 _ZN3per11make_b1c0c0Ev
// family 0x0b20b90 _ZNSt3__110shared_ptrIN3per8C_b20b90EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0b2ede0 _ZNSt3__110shared_ptrIN3per8C_b2ede0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0b33580 _ZNSt3__110shared_ptrIN3per8C_b33580EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0b95cb0 _ZNSt3__110shared_ptrIN3per8C_b95cb0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0ba7d00 _ZNSt3__110shared_ptrIN3per8C_ba7d00EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0ba9ee0 _ZNSt3__110shared_ptrIN3per8C_ba9ee0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0bae180 _ZNSt3__110shared_ptrIN3per8C_bae180EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0bc1370 _ZNSt3__110shared_ptrIN3per8C_bc1370EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0bc79f0 _ZNSt3__110shared_ptrIN3per8C_bc79f0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0c02970 _ZN3per11make_c02970Ev
// family 0x0c043e0 _ZNSt3__110shared_ptrIN3per8C_c043e0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0c20670 _ZNSt3__110shared_ptrIN3per8C_c20670EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0c28f10 _ZNSt3__110shared_ptrIN3per8C_c28f10EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0c337f0 _ZNSt3__110shared_ptrIN3per8C_c337f0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0c63b30 _ZN3per11make_c63b30ERKNS_5SetupE
// family 0x0c6bbf0 _ZNSt3__110shared_ptrIN3per8C_c6bbf0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0c74f90 _ZNSt3__110shared_ptrIN3per8C_c74f90EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0c75ff0 _ZNSt3__110shared_ptrIN3per8C_c75ff0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0c77b70 _ZNSt3__110shared_ptrIN3per8C_c77b70EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0cb4440 _ZNSt3__110shared_ptrIN3per8C_cb4440EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0cbe1e0 _ZNSt3__110shared_ptrIN3per8C_cbe1e0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0cd4ae0 _ZNSt3__110shared_ptrIN3per8C_cd4ae0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0ce2650 _ZN3per11make_ce2650Ev
// family 0x0ceac60 _ZNSt3__110shared_ptrIN3per8C_ceac60EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0cff870 _ZNSt3__110shared_ptrIN3per8C_cff870EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0d06860 _ZN3per16make_d06860_calmERKNS_5SetupES2_S2_i
// family 0x0def260 _ZN3per11make_def260Ev
