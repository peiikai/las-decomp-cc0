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
struct B_def330 { B_def330(); ~B_def330(); char _0[0x68]; };
__attribute__((noinline)) std::shared_ptr<B_def330> make_def330() { return std::make_shared<B_def330>(); }
KEEP void use_def330(std::shared_ptr<B_def330>& p) { p = make_def330(); p = make_def330(); }
struct B_e103b0 : Based { B_e103b0(const Setup&); ~B_e103b0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x1fe]; };
struct alignas(16) C_e103b0 : B_e103b0 { C_e103b0(const Setup& a1) : B_e103b0(a1) { ma4 |= 0x4001; } ~C_e103b0() override; char m2a4 = 2; char _2a5[0x3]; int m2a8 = 0; char _2ac[0x4]; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; };
KEEP void make_e103b0(std::shared_ptr<B_e103b0>& p, const Setup& a1) { p = std::make_shared<C_e103b0>(a1); p = std::make_shared<C_e103b0>(a1); }
struct B_e278b0 : Based { B_e278b0(const Setup&); ~B_e278b0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_e278b0 : B_e278b0 { C_e278b0(const Setup& a1) : B_e278b0(a1) { ma4 |= 0x4001; } ~C_e278b0() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; short m2c0 = 0; char m2c2 = 0; };
KEEP void make_e278b0(std::shared_ptr<B_e278b0>& p, const Setup& a1) { p = std::make_shared<C_e278b0>(a1); p = std::make_shared<C_e278b0>(a1); }
struct B_e2fd80 : Based { B_e2fd80(const Setup&); ~B_e2fd80() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_e2fd80 : B_e2fd80 { C_e2fd80(const Setup& a1) : B_e2fd80(a1) { ma4 |= 0x4001; } ~C_e2fd80() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; long m2d8 = 0; long m2e0 = 0; long m2e8 = 0; long m2f0 = 0; long m2f8 = 0; long m300 = 0; long m308 = 0; long m310 = 0; char m318 = 0; };
KEEP void make_e2fd80(std::shared_ptr<B_e2fd80>& p, const Setup& a1) { p = std::make_shared<C_e2fd80>(a1); p = std::make_shared<C_e2fd80>(a1); }
struct B_e33690 : Based { B_e33690(const Setup&); ~B_e33690() override; char _18[0x8c]; unsigned short ma4; char _a6[0x20a]; };
struct alignas(16) C_e33690 : B_e33690 { C_e33690(const Setup& a1) : B_e33690(a1) { ma4 |= 0x4001; } ~C_e33690() override; };
KEEP void make_e33690(std::shared_ptr<B_e33690>& p, const Setup& a1) { p = std::make_shared<C_e33690>(a1); p = std::make_shared<C_e33690>(a1); }
struct B_e4c3c0 { B_e4c3c0(const Name&); B_e4c3c0() : B_e4c3c0(Name{"EffectClip", 10}) {} ~B_e4c3c0(); char _0[0x10]; };
__attribute__((noinline)) std::shared_ptr<B_e4c3c0> make_e4c3c0() { return std::make_shared<B_e4c3c0>(); }
KEEP void use_e4c3c0(std::shared_ptr<B_e4c3c0>& p) { p = make_e4c3c0(); p = make_e4c3c0(); }
struct B_e4c4b0 { B_e4c4b0(const Name&); B_e4c4b0() : B_e4c4b0(Name{"SeClip", 6}) {} ~B_e4c4b0(); char _0[0x10]; };
__attribute__((noinline)) std::shared_ptr<B_e4c4b0> make_e4c4b0() { return std::make_shared<B_e4c4b0>(); }
KEEP void use_e4c4b0(std::shared_ptr<B_e4c4b0>& p) { p = make_e4c4b0(); p = make_e4c4b0(); }
struct B_e4c5a0 { B_e4c5a0(const Name&); B_e4c5a0() : B_e4c5a0(Name{"BgmClip", 7}) {} ~B_e4c5a0(); char _0[0x10]; };
__attribute__((noinline)) std::shared_ptr<B_e4c5a0> make_e4c5a0() { return std::make_shared<B_e4c5a0>(); }
KEEP void use_e4c5a0(std::shared_ptr<B_e4c5a0>& p) { p = make_e4c5a0(); p = make_e4c5a0(); }
struct B_e4c690 { B_e4c690(const Name&); B_e4c690() : B_e4c690(Name{"LightClip", 9}) {} ~B_e4c690(); char _0[0x10]; };
__attribute__((noinline)) std::shared_ptr<B_e4c690> make_e4c690() { return std::make_shared<B_e4c690>(); }
KEEP void use_e4c690(std::shared_ptr<B_e4c690>& p) { p = make_e4c690(); p = make_e4c690(); }
struct B_e4c780 { B_e4c780(const Name&); B_e4c780() : B_e4c780(Name{"MaterialClip", 12}) {} ~B_e4c780(); char _0[0x10]; };
__attribute__((noinline)) std::shared_ptr<B_e4c780> make_e4c780() { return std::make_shared<B_e4c780>(); }
KEEP void use_e4c780(std::shared_ptr<B_e4c780>& p) { p = make_e4c780(); p = make_e4c780(); }
struct B_e4c870 { B_e4c870(const Name&); B_e4c870() : B_e4c870(Name{"VibrationClip", 13}) {} ~B_e4c870(); char _0[0x10]; };
__attribute__((noinline)) std::shared_ptr<B_e4c870> make_e4c870() { return std::make_shared<B_e4c870>(); }
KEEP void use_e4c870(std::shared_ptr<B_e4c870>& p) { p = make_e4c870(); p = make_e4c870(); }
struct B_e4d790 { B_e4d790(const Name&); B_e4d790() : B_e4d790(Name{"tailor/Hit.drsb", 15}) {} ~B_e4d790(); char _0[0x50]; };
__attribute__((noinline)) std::shared_ptr<B_e4d790> make_e4d790() { return std::make_shared<B_e4d790>(); }
KEEP void use_e4d790(std::shared_ptr<B_e4d790>& p) { p = make_e4d790(); p = make_e4d790(); }
struct B_e58060 { B_e58060(); ~B_e58060(); char _0[0x68]; };
__attribute__((noinline)) std::shared_ptr<B_e58060> make_e58060() { return std::make_shared<B_e58060>(); }
KEEP void use_e58060(std::shared_ptr<B_e58060>& p) { p = make_e58060(); p = make_e58060(); }
struct B_e82e40 : Based { B_e82e40(const Name&); B_e82e40() : B_e82e40(Name{"Dg_DgnBoss.bflyt", 16}) {} ~B_e82e40() override; char _18[0xb8]; };
KEEP void make_e82e40(std::shared_ptr<B_e82e40>& p) { p = std::make_shared<B_e82e40>(); p = std::make_shared<B_e82e40>(); }
struct B_e83930 : Based { B_e83930(const Name&); B_e83930() : B_e83930(Name{"Dg_DgnTresure.bflyt", 19}) {} ~B_e83930() override; char _18[0xb8]; };
KEEP void make_e83930(std::shared_ptr<B_e83930>& p) { p = std::make_shared<B_e83930>(); p = std::make_shared<B_e83930>(); }
struct B_e83ad0 : Based { B_e83ad0(const Name&); B_e83ad0() : B_e83ad0(Name{"Dg_DgnDoor.bflyt", 16}) {} ~B_e83ad0() override; char _18[0xb8]; };
KEEP void make_e83ad0(std::shared_ptr<B_e83ad0>& p) { p = std::make_shared<B_e83ad0>(); p = std::make_shared<B_e83ad0>(); }
struct B_e83c70 : Based { B_e83c70(const Name&); B_e83c70() : B_e83c70(Name{"Dg_DgnDoor.bflyt", 16}) {} ~B_e83c70() override; char _18[0xb8]; };
KEEP void make_e83c70(std::shared_ptr<B_e83c70>& p) { p = std::make_shared<B_e83c70>(); p = std::make_shared<B_e83c70>(); }
struct B_e83fb0 : Based { B_e83fb0(const Name&); B_e83fb0() : B_e83fb0(Name{"Dg_DgnDoorOneWay.bflyt", 22}) {} ~B_e83fb0() override; char _18[0xb8]; };
KEEP void make_e83fb0(std::shared_ptr<B_e83fb0>& p) { p = std::make_shared<B_e83fb0>(); p = std::make_shared<B_e83fb0>(); }
struct B_e84690 : Based { B_e84690(const Name&); B_e84690() : B_e84690(Name{"Dg_DgnLockBlock.bflyt", 21}) {} ~B_e84690() override; char _18[0xb8]; };
KEEP void make_e84690(std::shared_ptr<B_e84690>& p) { p = std::make_shared<B_e84690>(); p = std::make_shared<B_e84690>(); }
struct B_ec52c0 : Based { B_ec52c0(); ~B_ec52c0() override; char _18[0x5b8]; };
struct alignas(16) C_ec52c0 : B_ec52c0 { C_ec52c0() : B_ec52c0() {  } ~C_ec52c0() override; long m5d0 = 0; long m5d8 = 0; long m5e0 = 0; };
KEEP void make_ec52c0(std::shared_ptr<B_ec52c0>& p) { p = std::make_shared<C_ec52c0>(); p = std::make_shared<C_ec52c0>(); }
struct alignas(16) B_ec6670 : Based { B_ec6670(int); ~B_ec6670() override; char _18[0x958]; };
KEEP void make_ec6670(std::shared_ptr<B_ec6670>& p, int a1) { p = std::make_shared<B_ec6670>(a1); p = std::make_shared<B_ec6670>(a1); }
struct alignas(16) B_ec7550 : Based { B_ec7550(int); ~B_ec7550() override; char _18[0x428]; };
KEEP void make_ec7550(std::shared_ptr<B_ec7550>& p, int a1) { p = std::make_shared<B_ec7550>(a1); p = std::make_shared<B_ec7550>(a1); }
struct alignas(16) B_ec77e0 : Based { B_ec77e0(int); ~B_ec77e0() override; char _18[0x81b8]; };
KEEP void make_ec77e0(std::shared_ptr<B_ec77e0>& p, int a1) { p = std::make_shared<B_ec77e0>(a1); p = std::make_shared<B_ec77e0>(a1); }
struct alignas(16) B_ec8120 : Based { B_ec8120(); ~B_ec8120() override; char _18[0x16a08]; };
KEEP void make_ec8120(std::shared_ptr<B_ec8120>& p) { p = std::make_shared<B_ec8120>(); p = std::make_shared<B_ec8120>(); }
struct alignas(16) B_ec83a0 : Based { B_ec83a0(); ~B_ec83a0() override; char _18[0x117d8]; };
KEEP void make_ec83a0(std::shared_ptr<B_ec83a0>& p) { p = std::make_shared<B_ec83a0>(); p = std::make_shared<B_ec83a0>(); }
struct alignas(16) B_ec8680 : Based { B_ec8680(); ~B_ec8680() override; char _18[0x15958]; };
KEEP void make_ec8680(std::shared_ptr<B_ec8680>& p) { p = std::make_shared<B_ec8680>(); p = std::make_shared<B_ec8680>(); }
struct B_ed2c20 { B_ed2c20(const Name&); B_ed2c20() : B_ed2c20(Name{"ui/StartUp.arc", 14}) {} ~B_ed2c20(); char _0[0x50]; };
__attribute__((noinline)) std::shared_ptr<B_ed2c20> make_ed2c20() { return std::make_shared<B_ed2c20>(); }
KEEP void use_ed2c20(std::shared_ptr<B_ed2c20>& p) { p = make_ed2c20(); p = make_ed2c20(); }
struct B_ed5840 { B_ed5840(const Name&); B_ed5840() : B_ed5840(Name{"ui/Game.arc", 11}) {} ~B_ed5840(); char _0[0x50]; };
__attribute__((noinline)) std::shared_ptr<B_ed5840> make_ed5840() { return std::make_shared<B_ed5840>(); }
KEEP void use_ed5840(std::shared_ptr<B_ed5840>& p) { p = make_ed5840(); p = make_ed5840(); }
struct B_f5fac0 : Based { B_f5fac0(const Name&); B_f5fac0() : B_f5fac0(Name{"Pd_Panel11.bflyt", 16}) {} ~B_f5fac0() override; char _18[0x3e0]; };
KEEP void make_f5fac0(std::shared_ptr<B_f5fac0>& p) { p = std::make_shared<B_f5fac0>(); p = std::make_shared<B_f5fac0>(); }
struct B_f90430 { B_f90430(); ~B_f90430(); char _0[0x68]; };
__attribute__((noinline)) std::shared_ptr<B_f90430> make_f90430() { return std::make_shared<B_f90430>(); }
KEEP void use_f90430(std::shared_ptr<B_f90430>& p) { p = make_f90430(); p = make_f90430(); }
struct B_fb7d40 { B_fb7d40(); ~B_fb7d40(); char _0[0x78]; };
__attribute__((noinline)) std::shared_ptr<B_fb7d40> make_fb7d40() { return std::make_shared<B_fb7d40>(); }
KEEP void use_fb7d40(std::shared_ptr<B_fb7d40>& p) { p = make_fb7d40(); p = make_fb7d40(); }
struct B_fc4730 { B_fc4730(const Setup&); ~B_fc4730(); char _0[0xd8]; };
__attribute__((noinline)) std::shared_ptr<B_fc4730> make_fc4730(const Setup& a1) { return std::make_shared<B_fc4730>(a1); }
KEEP void use_fc4730(std::shared_ptr<B_fc4730>& p, const Setup& a1) { p = make_fc4730(a1); p = make_fc4730(a1); }
struct B_fc9ee0 : Based { B_fc9ee0(const Setup&, const Setup&); ~B_fc9ee0() override; char _18[0x68]; };
KEEP void make_fc9ee0(std::shared_ptr<B_fc9ee0>& p, const Setup& a1, const Setup& a2) { p = std::make_shared<B_fc9ee0>(a1, a2); p = std::make_shared<B_fc9ee0>(a1, a2); }
struct B_10abde0 : Based { B_10abde0(const Setup&); ~B_10abde0() override; char _18[0x90]; };
KEEP void make_10abde0(std::shared_ptr<B_10abde0>& p, const Setup& a1) { p = std::make_shared<B_10abde0>(a1); p = std::make_shared<B_10abde0>(a1); }
struct B_10af6c0 : Based { B_10af6c0(const Setup&); ~B_10af6c0() override; char _18[0xc0]; };
KEEP void make_10af6c0(std::shared_ptr<B_10af6c0>& p, const Setup& a1) { p = std::make_shared<B_10af6c0>(a1); p = std::make_shared<B_10af6c0>(a1); }
}
// family 0x0def330 _ZN3per11make_def330Ev
// family 0x0e103b0 _ZNSt3__110shared_ptrIN3per8C_e103b0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0e278b0 _ZNSt3__110shared_ptrIN3per8C_e278b0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0e2fd80 _ZNSt3__110shared_ptrIN3per8C_e2fd80EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0e33690 _ZNSt3__110shared_ptrIN3per8C_e33690EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0e4c3c0 _ZN3per11make_e4c3c0Ev
// family 0x0e4c4b0 _ZN3per11make_e4c4b0Ev
// family 0x0e4c5a0 _ZN3per11make_e4c5a0Ev
// family 0x0e4c690 _ZN3per11make_e4c690Ev
// family 0x0e4c780 _ZN3per11make_e4c780Ev
// family 0x0e4c870 _ZN3per11make_e4c870Ev
// family 0x0e4d790 _ZN3per11make_e4d790Ev
// family 0x0e58060 _ZN3per11make_e58060Ev
// family 0x0e82e40 _ZNSt3__110shared_ptrIN3per8B_e82e40EE11make_sharedIJEEES3_DpOT_
// family 0x0e83930 _ZNSt3__110shared_ptrIN3per8B_e83930EE11make_sharedIJEEES3_DpOT_
// family 0x0e83ad0 _ZNSt3__110shared_ptrIN3per8B_e83ad0EE11make_sharedIJEEES3_DpOT_
// family 0x0e83c70 _ZNSt3__110shared_ptrIN3per8B_e83c70EE11make_sharedIJEEES3_DpOT_
// family 0x0e83fb0 _ZNSt3__110shared_ptrIN3per8B_e83fb0EE11make_sharedIJEEES3_DpOT_
// family 0x0e84690 _ZNSt3__110shared_ptrIN3per8B_e84690EE11make_sharedIJEEES3_DpOT_
// family 0x0ec52c0 _ZNSt3__110shared_ptrIN3per8C_ec52c0EE11make_sharedIJEEES3_DpOT_
// family 0x0ec6670 _ZNSt3__110shared_ptrIN3per8B_ec6670EE11make_sharedIJRiEEES3_DpOT_
// family 0x0ec7550 _ZNSt3__110shared_ptrIN3per8B_ec7550EE11make_sharedIJRiEEES3_DpOT_
// family 0x0ec77e0 _ZNSt3__110shared_ptrIN3per8B_ec77e0EE11make_sharedIJRiEEES3_DpOT_
// family 0x0ec8120 _ZNSt3__110shared_ptrIN3per8B_ec8120EE11make_sharedIJEEES3_DpOT_
// family 0x0ec83a0 _ZNSt3__110shared_ptrIN3per8B_ec83a0EE11make_sharedIJEEES3_DpOT_
// family 0x0ec8680 _ZNSt3__110shared_ptrIN3per8B_ec8680EE11make_sharedIJEEES3_DpOT_
// family 0x0ed2c20 _ZN3per11make_ed2c20Ev
// family 0x0ed5840 _ZN3per11make_ed5840Ev
// family 0x0f5fac0 _ZNSt3__110shared_ptrIN3per8B_f5fac0EE11make_sharedIJEEES3_DpOT_
// family 0x0f90430 _ZN3per11make_f90430Ev
// family 0x0fb7d40 _ZN3per11make_fb7d40Ev
// family 0x0fc4730 _ZN3per11make_fc4730ERKNS_5SetupE
// family 0x0fc9ee0 _ZNSt3__110shared_ptrIN3per8B_fc9ee0EE11make_sharedIJRKNS1_5SetupES7_EEES3_DpOT_
// family 0x10abde0 _ZNSt3__110shared_ptrIN3per9B_10abde0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x10af6c0 _ZNSt3__110shared_ptrIN3per9B_10af6c0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
