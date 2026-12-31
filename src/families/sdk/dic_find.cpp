// build: lto ../../engine/ResDic.cpp
// flags: -g
// Members that look up a name in one of their dictionaries. The class names are guesses.
#include "engine/ResDic.h"
namespace per {
template <class Owner, int Offset> struct DicOwner {
    char _0[Offset];
    const nn::util::ResDic* names;
    int find(const char* name) const;
};
template <class Owner, int Offset> __attribute__((used, noinline)) int DicOwner<Owner, Offset>::find(const char* name) const {
    if (__builtin_expect(names != nullptr, 1)) return names->find(name);
    return -1;
}
// family 0x178c90 _ZNK3per8DicOwnerINS_5FileAELi8EE4findEPKc
template struct DicOwner<struct FileA, 8>;
// family 0x103bcc0 _ZNK3per8DicOwnerINS_5FileCELi48EE4findEPKc
template struct DicOwner<struct FileC, 0x30>;
// family 0xfe6250 _ZNK3per8DicOwnerINS_5FileDELi72EE4findEPKc
template struct DicOwner<struct FileD, 0x48>;
// family 0xd3fec0 _ZNK3per8DicOwnerINS_5FileEELi8EE4findEPKc
template struct DicOwner<struct FileE, 8>;
}
