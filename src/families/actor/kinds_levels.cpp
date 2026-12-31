// build: lto
// The type checks of all other classes. What differs is how far the class is from the top, which of the type objects are set up by a
// function of their own (classes that never ran), and which of the comparisons was true most often. Names are guesses.
#include "actor/TypeInfo.h"

namespace per {
// Class number Id, Depth levels below the top.
template <int Id, int Depth> struct Level : Level<Id, Depth - 1> { typedef Level<Id, Depth - 1> Above; DERIVED_BASE_TYPE(Level, Above) };
template <int Id> struct Level<Id, 0> { ROOT_TYPE(Level) };
template <int Id, int Depth> __attribute__((used)) Level<Id, 0>* make() { return new Level<Id, Depth>; }
// Others use the check itself.
typedef bool Check(const TypeInfo*);
template <int Id, int Depth> __attribute__((used)) Check* checkOf() { return Level<Id, Depth>::check; }
template Level<1, 0>* make<1, 4>();
template Level<2, 0>* make<2, 4>();
template Check* checkOf<3, 6>();
template Level<3, 0>* make<3, 6>();
template Level<4, 0>* make<4, 5>();
template Level<5, 0>* make<5, 5>();
template Level<6, 0>* make<6, 1>();
template Level<7, 0>* make<7, 3>();
template Level<8, 0>* make<8, 1>();
template Level<9, 0>* make<9, 5>();
template Level<10, 0>* make<10, 4>();
template Level<11, 0>* make<11, 5>();
template Level<12, 0>* make<12, 2>();
template Level<13, 0>* make<13, 1>();
template Level<14, 0>* make<14, 0>();
template Level<15, 0>* make<15, 4>();
template Level<16, 0>* make<16, 4>();
template Level<18, 0>* make<18, 6>();
template Level<19, 0>* make<19, 2>();
template Check* checkOf<21, 4>();
template Level<21, 0>* make<21, 4>();
template Level<22, 0>* make<22, 2>();
template Level<23, 0>* make<23, 5>();
template Level<24, 0>* make<24, 4>();
template Level<25, 0>* make<25, 4>();
template Level<26, 0>* make<26, 2>();
template Level<27, 0>* make<27, 5>();
template Level<28, 0>* make<28, 3>();
template Level<29, 0>* make<29, 4>();
template Level<30, 0>* make<30, 2>();
template Level<31, 0>* make<31, 2>();
template Level<33, 0>* make<33, 1>();
template Check* checkOf<34, 2>();
template Level<34, 0>* make<34, 2>();
template Level<35, 0>* make<35, 1>();
template Level<36, 0>* make<36, 2>();
}

// family 0x088f840 _ZNK3per5LevelILi1ELi4EE8isKindOfEPK8TypeInfo
// family 0x0884590 _ZNK3per5LevelILi2ELi4EE8isKindOfEPK8TypeInfo
// family 0x0226830 _ZN3per5LevelILi3ELi6EE5checkEPK8TypeInfo
// family 0x00de120 _ZNK3per5LevelILi4ELi5EE8isKindOfEPK8TypeInfo
// family 0x0888bc0 _ZNK3per5LevelILi5ELi5EE8isKindOfEPK8TypeInfo
// family 0x082e810 _ZNK3per5LevelILi6ELi1EE8isKindOfEPK8TypeInfo
// family 0x012bd80 _ZNK3per5LevelILi7ELi3EE8isKindOfEPK8TypeInfo
// family 0x0867140 _ZNK3per5LevelILi8ELi1EE8isKindOfEPK8TypeInfo
// family 0x005afb0 _ZNK3per5LevelILi9ELi5EE8isKindOfEPK8TypeInfo
// family 0x097ae60 _ZNK3per5LevelILi10ELi4EE8isKindOfEPK8TypeInfo
// family 0x088cf80 _ZNK3per5LevelILi11ELi5EE8isKindOfEPK8TypeInfo
// family 0x00f02d0 _ZNK3per5LevelILi12ELi2EE8isKindOfEPK8TypeInfo
// family 0x0095f90 _ZNK3per5LevelILi13ELi1EE8isKindOfEPK8TypeInfo
// family 0x00954c0 _ZNK3per5LevelILi14ELi0EE8isKindOfEPK8TypeInfo
// family 0x08ac170 _ZNK3per5LevelILi15ELi4EE8isKindOfEPK8TypeInfo
// family 0x0c03680 _ZNK3per5LevelILi16ELi4EE8isKindOfEPK8TypeInfo
// family 0x0c3dc20 _ZNK3per5LevelILi18ELi6EE8isKindOfEPK8TypeInfo
// family 0x082f9c0 _ZNK3per5LevelILi19ELi2EE8isKindOfEPK8TypeInfo
// family 0x0137ec0 _ZN3per5LevelILi21ELi4EE5checkEPK8TypeInfo
// family 0x001e2e0 _ZNK3per5LevelILi22ELi2EE8isKindOfEPK8TypeInfo
// family 0x10b7c70 _ZNK3per5LevelILi23ELi5EE8isKindOfEPK8TypeInfo
// family 0x00ba570 _ZNK3per5LevelILi24ELi4EE8isKindOfEPK8TypeInfo
// family 0x10b58a0 _ZNK3per5LevelILi25ELi4EE8isKindOfEPK8TypeInfo
// family 0x00cea50 _ZNK3per5LevelILi26ELi2EE8isKindOfEPK8TypeInfo
// family 0x0069430 _ZNK3per5LevelILi27ELi5EE8isKindOfEPK8TypeInfo
// family 0x00ebcc0 _ZNK3per5LevelILi28ELi3EE8isKindOfEPK8TypeInfo
// family 0x013d770 _ZNK3per5LevelILi29ELi4EE8isKindOfEPK8TypeInfo
// family 0x102a150 _ZNK3per5LevelILi30ELi2EE8isKindOfEPK8TypeInfo
// family 0x10aab30 _ZNK3per5LevelILi31ELi2EE8isKindOfEPK8TypeInfo
// family 0x00951e0 _ZNK3per5LevelILi33ELi1EE8isKindOfEPK8TypeInfo
// family 0x1052b30 _ZN3per5LevelILi34ELi2EE5checkEPK8TypeInfo
// family 0x103fa00 _ZNK3per5LevelILi35ELi1EE8isKindOfEPK8TypeInfo
// family 0x0e52e60 _ZNK3per5LevelILi36ELi2EE8isKindOfEPK8TypeInfo
