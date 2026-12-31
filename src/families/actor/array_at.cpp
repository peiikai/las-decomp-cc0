// build: lto
// std::array::at() as a function of its own, for every size used. The element types are guesses, only their size is known.
#include <array>

namespace per { template <int Size> struct alignas(Size < 8 ? Size : 8) Cell { char _0[Size]; }; }
// The game calls them from many places; a pointer to each keeps it a function here.
#define AT(size, n) __attribute__((used)) per::Cell<size>& (std::array<per::Cell<size>, n>::*gAt_##size##_##n)(size_t) = &std::array<per::Cell<size>, n>::at;
AT(8, 6)
AT(8, 4)
AT(16, 4)
AT(8, 8)
AT(8, 2)
AT(16, 8)
AT(16, 2)
AT(4, 2)
AT(4, 4)
AT(16, 500)
AT(32, 4)
AT(8, 64)
AT(4, 14)
AT(16, 6)
AT(2, 128)
// family 0x03fafa0 _ZNSt3__15arrayIN3per4CellILi8EEELm6EE2atEm
// family 0x03fd6f0 _ZNSt3__15arrayIN3per4CellILi8EEELm4EE2atEm
// family 0x03fd770 _ZNSt3__15arrayIN3per4CellILi16EEELm4EE2atEm
// family 0x04069b0 _ZNSt3__15arrayIN3per4CellILi8EEELm8EE2atEm
// family 0x063a4d0 _ZNSt3__15arrayIN3per4CellILi8EEELm2EE2atEm
// family 0x06495b0 _ZNSt3__15arrayIN3per4CellILi16EEELm8EE2atEm
// family 0x06ea9d0 _ZNSt3__15arrayIN3per4CellILi16EEELm2EE2atEm
// family 0x0883c60 _ZNSt3__15arrayIN3per4CellILi4EEELm2EE2atEm
// family 0x0aae180 _ZNSt3__15arrayIN3per4CellILi4EEELm4EE2atEm
// family 0x0b72570 _ZNSt3__15arrayIN3per4CellILi16EEELm500EE2atEm
// family 0x0b76aa0 _ZNSt3__15arrayIN3per4CellILi32EEELm4EE2atEm
// family 0x0cd3e20 _ZNSt3__15arrayIN3per4CellILi8EEELm64EE2atEm
// family 0x0cda5a0 _ZNSt3__15arrayIN3per4CellILi4EEELm14EE2atEm
// family 0x0cf9630 _ZNSt3__15arrayIN3per4CellILi16EEELm6EE2atEm
// family 0x0d06620 _ZNSt3__15arrayIN3per4CellILi2EEELm128EE2atEm
