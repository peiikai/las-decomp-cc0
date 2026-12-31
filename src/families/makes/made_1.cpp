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
struct B_a980 { B_a980(); ~B_a980(); char _0[0x118]; };
__attribute__((noinline)) std::shared_ptr<B_a980> make_a980() { return std::make_shared<B_a980>(); }
KEEP void use_a980(std::shared_ptr<B_a980>& p) { p = make_a980(); p = make_a980(); }
struct B_a9f0_calm { B_a9f0_calm() noexcept; ~B_a9f0_calm(); char _0[0x570]; };
__attribute__((noinline)) std::shared_ptr<B_a9f0_calm> make_a9f0_calm() { return std::make_shared<B_a9f0_calm>(); }
KEEP void use_a9f0_calm(std::shared_ptr<B_a9f0_calm>& p) { p = make_a9f0_calm(); p = make_a9f0_calm(); }
struct B_1a940_calm { B_1a940_calm(const Setup&, const Setup&) noexcept; ~B_1a940_calm(); char _0[0xa0]; };
__attribute__((noinline)) std::shared_ptr<B_1a940_calm> make_1a940_calm(const Setup& a1, const Setup& a2) { return std::make_shared<B_1a940_calm>(a1, a2); }
KEEP void use_1a940_calm(std::shared_ptr<B_1a940_calm>& p, const Setup& a1, const Setup& a2) { p = make_1a940_calm(a1, a2); p = make_1a940_calm(a1, a2); }
struct alignas(16) B_25e40_calm { B_25e40_calm(const Setup&, const Setup&, int) noexcept; ~B_25e40_calm(); char _0[0x40]; };
__attribute__((noinline)) std::shared_ptr<B_25e40_calm> make_25e40_calm(const Setup& a1, const Setup& a2, int a3) { return std::make_shared<B_25e40_calm>(a1, a2, a3); }
KEEP void use_25e40_calm(std::shared_ptr<B_25e40_calm>& p, const Setup& a1, const Setup& a2, int a3) { p = make_25e40_calm(a1, a2, a3); p = make_25e40_calm(a1, a2, a3); }
struct B_4e290 : Based { B_4e290(const Setup&); ~B_4e290() override; char _18[0x8c]; unsigned short ma4; char _a6[0x20a]; };
struct alignas(16) C_4e290 : B_4e290 { C_4e290(const Setup& a1) : B_4e290(a1) { ma4 |= 0x81; } ~C_4e290() override; I4 m2b0 = {8388608, 8388608, 8388608, 0}; I4 m2c0 = {2139095039, 2139095039, 2139095039, 0}; char _2d0[0x10]; char m2e0 = 0; };
KEEP void make_4e290(std::shared_ptr<B_4e290>& p, const Setup& a1) { p = std::make_shared<C_4e290>(a1); p = std::make_shared<C_4e290>(a1); }
struct B_62cf0 : Based { B_62cf0(const Setup&); ~B_62cf0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_62cf0 : B_62cf0 { C_62cf0(const Setup& a1) : B_62cf0(a1) { ma4 |= 0x81; } ~C_62cf0() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; char m2c8 = 1; };
KEEP void make_62cf0(std::shared_ptr<B_62cf0>& p, const Setup& a1) { p = std::make_shared<C_62cf0>(a1); p = std::make_shared<C_62cf0>(a1); }
struct B_6b440 : Based { B_6b440(const Setup&); ~B_6b440() override; char _18[0x348]; };
struct alignas(16) C_6b440 : B_6b440 { C_6b440(const Setup& a1) : B_6b440(a1) {  } ~C_6b440() override; long m360 = 0; long m368 = 0; };
KEEP void make_6b440(std::shared_ptr<B_6b440>& p, const Setup& a1) { p = std::make_shared<C_6b440>(a1); p = std::make_shared<C_6b440>(a1); }
struct B_78270 : Based { B_78270(const Setup&); ~B_78270() override; char _18[0x8c]; unsigned short ma4; char _a6[0x1fe]; };
struct alignas(16) C_78270 : B_78270 { C_78270(const Setup& a1) : B_78270(a1) { ma4 |= 0x81; } ~C_78270() override; char m2a4 = 0; char _2a5[0x3]; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; int m2d8 = 0; char _2dc[0x4]; long m2e0 = 0; long m2e8 = 0; long m2f0 = 0; long m2f8 = 0; long m300 = 0; long m308 = 0; long m310 = 0; long m318 = 0; long m320 = 0; };
KEEP void make_78270(std::shared_ptr<B_78270>& p, const Setup& a1) { p = std::make_shared<C_78270>(a1); p = std::make_shared<C_78270>(a1); }
struct B_807c0 : Based { B_807c0(const Setup&); ~B_807c0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_807c0 : B_807c0 { C_807c0(const Setup& a1) : B_807c0(a1) { ma4 |= 0x81; } ~C_807c0() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; long m2c8 = 0; long m2d0 = 0; };
KEEP void make_807c0(std::shared_ptr<B_807c0>& p, const Setup& a1) { p = std::make_shared<C_807c0>(a1); p = std::make_shared<C_807c0>(a1); }
struct B_83200 : Based { B_83200(const Setup&); ~B_83200() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_83200 : B_83200 { C_83200(const Setup& a1) : B_83200(a1) { ma4 |= 0x81; } ~C_83200() override; long m2a8 = 0; long m2b0 = 0; char _2b8[0x8]; I4 m2c0 = {8388608, 8388608, 8388608, 0}; I4 m2d0 = {2139095039, 2139095039, 2139095039, 0}; char m2e0 = 0; };
KEEP void make_83200(std::shared_ptr<B_83200>& p, const Setup& a1) { p = std::make_shared<C_83200>(a1); p = std::make_shared<C_83200>(a1); }
struct B_8d550 : Based { B_8d550(const Setup&); ~B_8d550() override; char _18[0x290]; };
struct alignas(16) C_8d550 : B_8d550 { C_8d550(const Setup& a1) : B_8d550(a1) {  } ~C_8d550() override; long m2a8 = 0; long m2b0 = 0; char _2b8[0x8]; I4 m2c0 = {8388608, 8388608, 8388608, 0}; I4 m2d0 = {2139095039, 2139095039, 2139095039, 0}; };
KEEP void make_8d550(std::shared_ptr<B_8d550>& p, const Setup& a1) { p = std::make_shared<C_8d550>(a1); p = std::make_shared<C_8d550>(a1); }
struct B_95640 : Based { B_95640(const Setup&); ~B_95640() override; char _18[0x80]; };
KEEP void make_95640(std::shared_ptr<B_95640>& p, const Setup& a1) { p = std::make_shared<B_95640>(a1); p = std::make_shared<B_95640>(a1); }
struct alignas(16) B_bf310 : Based { B_bf310(const Setup&, const Setup&, int); ~B_bf310() override; char _18[0x788]; };
KEEP void make_bf310(std::shared_ptr<B_bf310>& p, const Setup& a1, const Setup& a2, int a3) { p = std::make_shared<B_bf310>(a1, a2, a3); p = std::make_shared<B_bf310>(a1, a2, a3); }
struct alignas(16) B_f7c00 { B_f7c00(const Setup&, const Setup&); ~B_f7c00(); char _0[0x70]; };
__attribute__((noinline)) std::shared_ptr<B_f7c00> make_f7c00(const Setup& a1, const Setup& a2) { return std::make_shared<B_f7c00>(a1, a2); }
KEEP void use_f7c00(std::shared_ptr<B_f7c00>& p, const Setup& a1, const Setup& a2) { p = make_f7c00(a1, a2); p = make_f7c00(a1, a2); }
struct B_14edf0 { B_14edf0(const Name&); B_14edf0() : B_14edf0(Name{"effect/Common.ptcl", 18}) {} ~B_14edf0(); char _0[0x50]; };
__attribute__((noinline)) std::shared_ptr<B_14edf0> make_14edf0() { return std::make_shared<B_14edf0>(); }
KEEP void use_14edf0(std::shared_ptr<B_14edf0>& p) { p = make_14edf0(); p = make_14edf0(); }
struct alignas(16) B_432380 { B_432380(); ~B_432380(); char _0[0x160]; };
__attribute__((noinline)) std::shared_ptr<B_432380> make_432380() { return std::make_shared<B_432380>(); }
KEEP void use_432380(std::shared_ptr<B_432380>& p) { p = make_432380(); p = make_432380(); }
struct alignas(16) B_7e85c0 { B_7e85c0(const Setup&, const Setup&); ~B_7e85c0(); char _0[0x60]; };
__attribute__((noinline)) std::shared_ptr<B_7e85c0> make_7e85c0(const Setup& a1, const Setup& a2) { return std::make_shared<B_7e85c0>(a1, a2); }
KEEP void use_7e85c0(std::shared_ptr<B_7e85c0>& p, const Setup& a1, const Setup& a2) { p = make_7e85c0(a1, a2); p = make_7e85c0(a1, a2); }
struct alignas(16) B_8011c0 { B_8011c0(const Setup&, const Setup&); ~B_8011c0(); char _0[0x70]; };
__attribute__((noinline)) std::shared_ptr<B_8011c0> make_8011c0(const Setup& a1, const Setup& a2) { return std::make_shared<B_8011c0>(a1, a2); }
KEEP void use_8011c0(std::shared_ptr<B_8011c0>& p, const Setup& a1, const Setup& a2) { p = make_8011c0(a1, a2); p = make_8011c0(a1, a2); }
struct B_81cba0 { B_81cba0(const Name&); B_81cba0() : B_81cba0(Name{"event/common.evhb", 17}) {} ~B_81cba0(); char _0[0x50]; };
__attribute__((noinline)) std::shared_ptr<B_81cba0> make_81cba0() { return std::make_shared<B_81cba0>(); }
KEEP void use_81cba0(std::shared_ptr<B_81cba0>& p) { p = make_81cba0(); p = make_81cba0(); }
struct B_81ed90 : Based { B_81ed90(const Setup&); ~B_81ed90() override; char _18[0xb0]; };
KEEP void make_81ed90(std::shared_ptr<B_81ed90>& p, const Setup& a1) { p = std::make_shared<B_81ed90>(a1); p = std::make_shared<B_81ed90>(a1); }
struct B_83e0a0 { B_83e0a0(const Name&); B_83e0a0() : B_83e0a0(Name{"datasheets/PlayerAnimation.gsheet", 33}) {} ~B_83e0a0(); char _0[0x50]; };
__attribute__((noinline)) std::shared_ptr<B_83e0a0> make_83e0a0() { return std::make_shared<B_83e0a0>(); }
KEEP void use_83e0a0(std::shared_ptr<B_83e0a0>& p) { p = make_83e0a0(); p = make_83e0a0(); }
struct B_8472a0 { B_8472a0(const Setup&); ~B_8472a0(); char _0[0x70]; };
__attribute__((noinline)) std::shared_ptr<B_8472a0> make_8472a0(const Setup& a1) { return std::make_shared<B_8472a0>(a1); }
KEEP void use_8472a0(std::shared_ptr<B_8472a0>& p, const Setup& a1) { p = make_8472a0(a1); p = make_8472a0(a1); }
struct B_847730 { B_847730(const Name&); B_847730() : B_847730(Name{"actor/ObjDungeonRoof.bfres", 26}) {} ~B_847730(); char _0[0x50]; };
__attribute__((noinline)) std::shared_ptr<B_847730> make_847730() { return std::make_shared<B_847730>(); }
KEEP void use_847730(std::shared_ptr<B_847730>& p) { p = make_847730(); p = make_847730(); }
struct B_851a70 { B_851a70(const Setup&); ~B_851a70(); char _0[0xa8]; };
__attribute__((noinline)) std::shared_ptr<B_851a70> make_851a70(const Setup& a1) { return std::make_shared<B_851a70>(a1); }
KEEP void use_851a70(std::shared_ptr<B_851a70>& p, const Setup& a1) { p = make_851a70(a1); p = make_851a70(a1); }
struct B_85f230 { B_85f230(const Setup&); ~B_85f230(); char _0[0x70]; };
__attribute__((noinline)) std::shared_ptr<B_85f230> make_85f230(const Setup& a1) { return std::make_shared<B_85f230>(a1); }
KEEP void use_85f230(std::shared_ptr<B_85f230>& p, const Setup& a1) { p = make_85f230(a1); p = make_85f230(a1); }
struct B_86cb80 { B_86cb80(const Name&); B_86cb80() : B_86cb80(Name{"datasheets/GlobalFlags.gsheet", 29}) {} ~B_86cb80(); char _0[0x50]; };
__attribute__((noinline)) std::shared_ptr<B_86cb80> make_86cb80() { return std::make_shared<B_86cb80>(); }
KEEP void use_86cb80(std::shared_ptr<B_86cb80>& p) { p = make_86cb80(); p = make_86cb80(); }
struct B_87a9c0 { B_87a9c0(const Name&); B_87a9c0() : B_87a9c0(Name{"datasheets/FadePreset.gsheet", 28}) {} ~B_87a9c0(); char _0[0x50]; };
__attribute__((noinline)) std::shared_ptr<B_87a9c0> make_87a9c0() { return std::make_shared<B_87a9c0>(); }
KEEP void use_87a9c0(std::shared_ptr<B_87a9c0>& p) { p = make_87a9c0(); p = make_87a9c0(); }
struct B_8822e0 { B_8822e0(const Setup&); ~B_8822e0(); char _0[0x4a8]; };
__attribute__((noinline)) std::shared_ptr<B_8822e0> make_8822e0(const Setup& a1) { return std::make_shared<B_8822e0>(a1); }
KEEP void use_8822e0(std::shared_ptr<B_8822e0>& p, const Setup& a1) { p = make_8822e0(a1); p = make_8822e0(a1); }
struct B_8f2c40 : Based { B_8f2c40(const Setup&); ~B_8f2c40() override; char _18[0x40b0]; };
KEEP void make_8f2c40(std::shared_ptr<B_8f2c40>& p, const Setup& a1) { p = std::make_shared<B_8f2c40>(a1); p = std::make_shared<B_8f2c40>(a1); }
struct alignas(16) B_8f4760_calm { B_8f4760_calm(const Setup&, const Setup&, int) noexcept; ~B_8f4760_calm(); char _0[0xd0]; };
__attribute__((noinline)) std::shared_ptr<B_8f4760_calm> make_8f4760_calm(const Setup& a1, const Setup& a2, int a3) { return std::make_shared<B_8f4760_calm>(a1, a2, a3); }
KEEP void use_8f4760_calm(std::shared_ptr<B_8f4760_calm>& p, const Setup& a1, const Setup& a2, int a3) { p = make_8f4760_calm(a1, a2, a3); p = make_8f4760_calm(a1, a2, a3); }
struct B_9c98f0 : Based { B_9c98f0(const Setup&); ~B_9c98f0() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_9c98f0 : B_9c98f0 { C_9c98f0(const Setup& a1) : B_9c98f0(a1) { ma4 |= 0x801; } ~C_9c98f0() override; long m2a8 = 0; long m2b0 = 0; char m2b8 = 0; };
KEEP void make_9c98f0(std::shared_ptr<B_9c98f0>& p, const Setup& a1) { p = std::make_shared<C_9c98f0>(a1); p = std::make_shared<C_9c98f0>(a1); }
struct alignas(16) B_9fecc0_stay : Based { B_9fecc0_stay(const Setup&, const Name& __attribute__((noescape))); B_9fecc0_stay(const Setup& a1) : B_9fecc0_stay(a1, Name{"NpcGrandpaUlrira", 16}) {} ~B_9fecc0_stay() override; char _18[0x2c8]; };
KEEP void make_9fecc0_stay(std::shared_ptr<B_9fecc0_stay>& p, const Setup& a1) { p = std::make_shared<B_9fecc0_stay>(a1); p = std::make_shared<B_9fecc0_stay>(a1); }
struct alignas(16) B_a00880_stay : Based { B_a00880_stay(const Setup&, const Name& __attribute__((noescape))); B_a00880_stay(const Setup& a1) : B_a00880_stay(a1, Name{"NpcQuadrupletsMother", 20}) {} ~B_a00880_stay() override; char _18[0x2c8]; };
KEEP void make_a00880_stay(std::shared_ptr<B_a00880_stay>& p, const Setup& a1) { p = std::make_shared<B_a00880_stay>(a1); p = std::make_shared<B_a00880_stay>(a1); }
struct alignas(16) B_a033f0_stay : Based { B_a033f0_stay(const Setup&, const Name& __attribute__((noescape))); B_a033f0_stay(const Setup& a1) : B_a033f0_stay(a1, Name{"NpcToucan", 9}) {} ~B_a033f0_stay() override; char _18[0x2c8]; };
KEEP void make_a033f0_stay(std::shared_ptr<B_a033f0_stay>& p, const Setup& a1) { p = std::make_shared<B_a033f0_stay>(a1); p = std::make_shared<B_a033f0_stay>(a1); }
struct alignas(16) B_a040c0_stay : Based { B_a040c0_stay(const Setup&, const Name& __attribute__((noescape))); B_a040c0_stay(const Setup& a1) : B_a040c0_stay(a1, Name{"NpcAlbatossPiccolo", 18}) {} ~B_a040c0_stay() override; char _18[0x2c8]; };
KEEP void make_a040c0_stay(std::shared_ptr<B_a040c0_stay>& p, const Setup& a1) { p = std::make_shared<B_a040c0_stay>(a1); p = std::make_shared<B_a040c0_stay>(a1); }
struct alignas(16) B_a05c10_stay : Based { B_a05c10_stay(const Setup&, const Name& __attribute__((noescape))); B_a05c10_stay(const Setup& a1) : B_a05c10_stay(a1, Name{"PanelSwitchEventTrigger", 23}) {} ~B_a05c10_stay() override; char _18[0x2c8]; };
KEEP void make_a05c10_stay(std::shared_ptr<B_a05c10_stay>& p, const Setup& a1) { p = std::make_shared<B_a05c10_stay>(a1); p = std::make_shared<B_a05c10_stay>(a1); }
struct B_a25340 : Based { B_a25340(const Setup&); ~B_a25340() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_a25340 : B_a25340 { C_a25340(const Setup& a1) : B_a25340(a1) { ma4 |= 0x801; } ~C_a25340() override; long m2a8 = 0; long m2b0 = 0; int m2b8 = 0; };
KEEP void make_a25340(std::shared_ptr<B_a25340>& p, const Setup& a1) { p = std::make_shared<C_a25340>(a1); p = std::make_shared<C_a25340>(a1); }
struct B_a4f960 : Based { B_a4f960(const Setup&); ~B_a4f960() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_a4f960 : B_a4f960 { C_a4f960(const Setup& a1) : B_a4f960(a1) { ma4 |= 0x801; } ~C_a4f960() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; };
KEEP void make_a4f960(std::shared_ptr<B_a4f960>& p, const Setup& a1) { p = std::make_shared<C_a4f960>(a1); p = std::make_shared<C_a4f960>(a1); }
struct B_a6c7b0 { B_a6c7b0(); ~B_a6c7b0(); char _0[0x70]; };
__attribute__((noinline)) std::shared_ptr<B_a6c7b0> make_a6c7b0() { return std::make_shared<B_a6c7b0>(); }
KEEP void use_a6c7b0(std::shared_ptr<B_a6c7b0>& p) { p = make_a6c7b0(); p = make_a6c7b0(); }
struct B_a7fd40 : Based { B_a7fd40(const Setup&); ~B_a7fd40() override; char _18[0x8c]; unsigned short ma4; char _a6[0x202]; };
struct alignas(16) C_a7fd40 : B_a7fd40 { C_a7fd40(const Setup& a1) : B_a7fd40(a1) { ma4 |= 0x1001; } ~C_a7fd40() override; long m2a8 = 0; long m2b0 = 0; long m2b8 = 0; long m2c0 = 0; char m2c8 = 0; };
KEEP void make_a7fd40(std::shared_ptr<B_a7fd40>& p, const Setup& a1) { p = std::make_shared<C_a7fd40>(a1); p = std::make_shared<C_a7fd40>(a1); }
}
// family 0x000a980 _ZN3per9make_a980Ev
// family 0x000a9f0 _ZN3per14make_a9f0_calmEv
// family 0x001a940 _ZN3per15make_1a940_calmERKNS_5SetupES2_
// family 0x0025e40 _ZN3per15make_25e40_calmERKNS_5SetupES2_i
// family 0x004e290 _ZNSt3__110shared_ptrIN3per7C_4e290EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0062cf0 _ZNSt3__110shared_ptrIN3per7C_62cf0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x006b440 _ZNSt3__110shared_ptrIN3per7C_6b440EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0078270 _ZNSt3__110shared_ptrIN3per7C_78270EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x00807c0 _ZNSt3__110shared_ptrIN3per7C_807c0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0083200 _ZNSt3__110shared_ptrIN3per7C_83200EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x008d550 _ZNSt3__110shared_ptrIN3per7C_8d550EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0095640 _ZNSt3__110shared_ptrIN3per7B_95640EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x00bf310 _ZNSt3__110shared_ptrIN3per7B_bf310EE11make_sharedIJRKNS1_5SetupES7_RiEEES3_DpOT_
// family 0x00f7c00 _ZN3per10make_f7c00ERKNS_5SetupES2_
// family 0x014edf0 _ZN3per11make_14edf0Ev
// family 0x0432380 _ZN3per11make_432380Ev
// family 0x07e85c0 _ZN3per11make_7e85c0ERKNS_5SetupES2_
// family 0x08011c0 _ZN3per11make_8011c0ERKNS_5SetupES2_
// family 0x081cba0 _ZN3per11make_81cba0Ev
// family 0x081ed90 _ZNSt3__110shared_ptrIN3per8B_81ed90EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x083e0a0 _ZN3per11make_83e0a0Ev
// family 0x08472a0 _ZN3per11make_8472a0ERKNS_5SetupE
// family 0x0847730 _ZN3per11make_847730Ev
// family 0x0851a70 _ZN3per11make_851a70ERKNS_5SetupE
// family 0x085f230 _ZN3per11make_85f230ERKNS_5SetupE
// family 0x086cb80 _ZN3per11make_86cb80Ev
// family 0x087a9c0 _ZN3per11make_87a9c0Ev
// family 0x08822e0 _ZN3per11make_8822e0ERKNS_5SetupE
// family 0x08f2c40 _ZNSt3__110shared_ptrIN3per8B_8f2c40EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x08f4760 _ZN3per16make_8f4760_calmERKNS_5SetupES2_i
// family 0x09c98f0 _ZNSt3__110shared_ptrIN3per8C_9c98f0EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x09fecc0 _ZNSt3__110shared_ptrIN3per13B_9fecc0_stayEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0a00880 _ZNSt3__110shared_ptrIN3per13B_a00880_stayEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0a033f0 _ZNSt3__110shared_ptrIN3per13B_a033f0_stayEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0a040c0 _ZNSt3__110shared_ptrIN3per13B_a040c0_stayEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0a05c10 _ZNSt3__110shared_ptrIN3per13B_a05c10_stayEE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0a25340 _ZNSt3__110shared_ptrIN3per8C_a25340EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0a4f960 _ZNSt3__110shared_ptrIN3per8C_a4f960EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
// family 0x0a6c7b0 _ZN3per11make_a6c7b0Ev
// family 0x0a7fd40 _ZNSt3__110shared_ptrIN3per8C_a7fd40EE11make_sharedIJRKNS1_5SetupEEEES3_DpOT_
