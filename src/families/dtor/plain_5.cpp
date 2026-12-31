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
struct D1_f03f80 { ~D1_f03f80(); char _0[0x10]; std::shared_ptr<int> m10; char _20[0x10]; std::function<void(Call<4>)> m30; };
struct D1_f05bb0 { ~D1_f05bb0(); char _0[0x10]; std::shared_ptr<int> m10; char _20[0x30]; std::function<void(Call<4>)> m50; };
struct D1_f2fe00 { ~D1_f2fe00(); char _0[0x10]; std::shared_ptr<int> m10; char _20[0x20]; std::function<void(Call<4>)> m40; };
struct D1_10a1ae0 { ~D1_10a1ae0(); std::shared_ptr<Set<10>> m0; char _10[0x10]; std::function<void(Call<3>)> m20; };
struct D1_158b20 { ~D1_158b20(); std::function<void(Call<7>)> m0; std::function<void(Call<7>)> m30; std::function<void(Call<7>)> m60; };
struct P1_eb600 { virtual ~P1_eb600() { ended(); }; char _8[0x28]; std::shared_ptr<Set<10>> m30; };
struct B2_eb600 { virtual ~B2_eb600(); char _[0x198]; };
struct D3_eb600 : B2_eb600 { ~D3_eb600() override; P1_eb600 m1a0; char _1e0[0x98]; std::weak_ptr<Set<10>> m278; char _288[0x30]; std::shared_ptr<Set<0>> m2b8; std::shared_ptr<Set<11>> m2c8; char _2d8[0x8]; std::function<void(Call<6>)> m2e0; };
struct P1_c5040 { ~P1_c5040(); long _0; };
struct P2_c5040 { ~P2_c5040() { ended(); }; std::function<void(Call<12>)> m0; char _30[0x10]; P1_c5040 m40; };
struct B3_c5040 { virtual ~B3_c5040(); char _[0x2a0]; };
struct D4_c5040 : B3_c5040 { ~D4_c5040() override; std::shared_ptr<int> m2a8; std::shared_ptr<int> m2b8; char _2c8[0x8]; P2_c5040 m2d0; };
}
per::D1_f03f80::~D1_f03f80() {}
per::D1_f05bb0::~D1_f05bb0() {}
per::D1_f2fe00::~D1_f2fe00() {}
per::D1_10a1ae0::~D1_10a1ae0() {}
per::D1_158b20::~D1_158b20() {}
per::D3_eb600::~D3_eb600() {}
per::D4_c5040::~D4_c5040() {}
// family 0x0f03f80 _ZN3per9D1_f03f80D1Ev
// family 0x0f05bb0 _ZN3per9D1_f05bb0D1Ev
// family 0x0f2fe00 _ZN3per9D1_f2fe00D1Ev
// family 0x10a1ae0 _ZN3per10D1_10a1ae0D1Ev
// family 0x0158b20 _ZN3per9D1_158b20D1Ev
// family 0x00eb600 _ZN3per8D3_eb600D1Ev
// family 0x00c5040 _ZN3per8D4_c5040D1Ev
