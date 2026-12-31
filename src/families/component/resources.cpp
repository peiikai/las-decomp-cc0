// Loads the files of an object: one function for each file of its list, which requests the file and passes the next name on.
// build: lto
// level: O3 (the search loops exist once for each case, which clang 7 does only at -O3)
#include "actor/std.h"
#include "actor/Resources.h"

namespace per {
extern const char cNext[];                                      // the next file, such as "actor/PanelBossDoor.bfres"
void loadNext(ResourceSet* set, const Name& name);              // the function for it

// Seldom tells two versions apart that differ only in their counts: whether the file was usually loaded already.
template <size_t Length, int Seldom> __attribute__((noinline)) void load(ResourceSet* set, const Name& name) {
    ResourceHandle handle = ResourceLoader::instance()->request(name);
    if (handle.name<Seldom * 2>().data()) set->mFiles.emplace(handle.name<1>(), handle);
    loadNext(set, Name(cNext, Length));
}

__attribute__((used)) void loadTwo(ResourceSet* set, const Name& name) {   // some caller
    load<28, 1>(set, name);
    load<28, 0>(set, name);
    set->mFiles.rehash(100);                                    // the game calls it from many places
}

// The instances, written by tools/gen_loaders.py: one for each length of the next name.
// family 0x0ed7310 _ZN3per4loadILm13ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<13, 0>(ResourceSet*, const Name&);
// family 0x01515e0 _ZN3per4loadILm14ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<14, 0>(ResourceSet*, const Name&);
// family 0x014ff60 _ZN3per4loadILm15ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<15, 0>(ResourceSet*, const Name&);
// family 0x014f050 _ZN3per4loadILm17ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<17, 0>(ResourceSet*, const Name&);
// family 0x01506e0 _ZN3per4loadILm18ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<18, 0>(ResourceSet*, const Name&);
// family 0x081ce00 _ZN3per4loadILm19ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<19, 0>(ResourceSet*, const Name&);
// family 0x0ed3630 _ZN3per4loadILm20ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<20, 0>(ResourceSet*, const Name&);
// family 0x083fa70 _ZN3per4loadILm21ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<21, 0>(ResourceSet*, const Name&);
// family 0x0844570 _ZN3per4loadILm22ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<22, 0>(ResourceSet*, const Name&);
// family 0x0842770 _ZN3per4loadILm23ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<23, 0>(ResourceSet*, const Name&);
// family 0x0849110 _ZN3per4loadILm23ELi1EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<23, 1>(ResourceSet*, const Name&);
// family 0x083e300 _ZN3per4loadILm24ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<24, 0>(ResourceSet*, const Name&);
// family 0x0848210 _ZN3per4loadILm25ELi1EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<25, 1>(ResourceSet*, const Name&);
// family 0x083f2f0 _ZN3per4loadILm26ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<26, 0>(ResourceSet*, const Name&);
// family 0x086ef40 _ZN3per4loadILm27ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<27, 0>(ResourceSet*, const Name&);
// family 0x084fa10 _ZN3per4loadILm27ELi1EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<27, 1>(ResourceSet*, const Name&);
// family 0x083eb70 _ZN3per4loadILm28ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<28, 0>(ResourceSet*, const Name&);
// family 0x0847990 _ZN3per4loadILm28ELi1EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<28, 1>(ResourceSet*, const Name&);
// family 0x0842ef0 _ZN3per4loadILm29ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<29, 0>(ResourceSet*, const Name&);
// family 0x084a010 _ZN3per4loadILm29ELi1EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<29, 1>(ResourceSet*, const Name&);
// family 0x086f6c0 _ZN3per4loadILm30ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<30, 0>(ResourceSet*, const Name&);
// family 0x086fe40 _ZN3per4loadILm31ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<31, 0>(ResourceSet*, const Name&);
// family 0x0850910 _ZN3per4loadILm31ELi1EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<31, 1>(ResourceSet*, const Name&);
// family 0x08732c0 _ZN3per4loadILm32ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<32, 0>(ResourceSet*, const Name&);
// family 0x08723c0 _ZN3per4loadILm33ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<33, 0>(ResourceSet*, const Name&);
// family 0x084c590 _ZN3per4loadILm33ELi1EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<33, 1>(ResourceSet*, const Name&);
// family 0x08401f0 _ZN3per4loadILm34ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<34, 0>(ResourceSet*, const Name&);
// family 0x0879440 _ZN3per4loadILm35ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<35, 0>(ResourceSet*, const Name&);
// family 0x084b690 _ZN3per4loadILm35ELi1EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<35, 1>(ResourceSet*, const Name&);
// family 0x0870d40 _ZN3per4loadILm37ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<37, 0>(ResourceSet*, const Name&);
// family 0x084a790 _ZN3per4loadILm37ELi1EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<37, 1>(ResourceSet*, const Name&);
// family 0x084d490 _ZN3per4loadILm39ELi1EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<39, 1>(ResourceSet*, const Name&);
// family 0x0872b40 _ZN3per4loadILm40ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<40, 0>(ResourceSet*, const Name&);
// family 0x08410f0 _ZN3per4loadILm41ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<41, 0>(ResourceSet*, const Name&);
// family 0x084cd10 _ZN3per4loadILm41ELi1EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<41, 1>(ResourceSet*, const Name&);
// family 0x084dc10 _ZN3per4loadILm42ELi1EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<42, 1>(ResourceSet*, const Name&);
// family 0x0876ec0 _ZN3per4loadILm43ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<43, 0>(ResourceSet*, const Name&);
// family 0x0841870 _ZN3per4loadILm47ELi0EEEvP11ResourceSetRK4Name
template __attribute__((used, noinline)) void load<47, 0>(ResourceSet*, const Name&);
}
