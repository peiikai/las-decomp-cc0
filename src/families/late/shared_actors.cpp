// build: lto
// make_shared for single things in a level and for three screens. Names are guesses.
#include "actor/Creator.h"
namespace per {
template <int N> struct Pickable : Resident<0x2a4> {                 // e103b0, e12d30
    Pickable(const LevelArg& arg) : Resident<0x2a4>(arg) { mTraits |= 0x4001; }
    ~Pickable() override;
    unsigned char m2a4 = 2;
    int m2a8 = 0;
    std::vector<int> m2b0;
};
struct Switched : Resident<0x2a4> {
    Switched(const LevelArg& arg) : Resident<0x2a4>(arg) { mTraits |= 0x4001; m2a8 = false; m2a4 = 0; }
    ~Switched() override;
    int m2a4;
    bool m2a8;
};
struct Plain : Resident<0x2a4> {
    Plain(const LevelArg& arg) : Resident<0x2a4>(arg) { mTraits |= 0x4001; }
    ~Plain() override;
};
template <int Size> struct alignas(16) Screen : Middle {
    Screen(int kind);
    ~Screen() override;
    char _44[Size - 0x44];
};
template <class T, class A> __attribute__((used)) void twice(std::shared_ptr<T>* p, const A& a) { p[0] = std::make_shared<T>(a); p[1] = std::make_shared<T>(a); }
template void twice(std::shared_ptr<Pickable<0>>*, const LevelArg&);
template void twice(std::shared_ptr<Pickable<1>>*, const LevelArg&);
template void twice(std::shared_ptr<Switched>*, const LevelArg&);
template void twice(std::shared_ptr<Plain>*, const LevelArg&);
template void twice(std::shared_ptr<Screen<0x970>>*, const int&);
template void twice(std::shared_ptr<Screen<0x440>>*, const int&);
template void twice(std::shared_ptr<Screen<0x81d0>>*, const int&);
}
// family 0x0e33690 _ZNSt3__110shared_ptrIN3per5PlainEE11make_sharedIJRKNS1_8LevelArgEEEES3_DpOT_
// family 0x0ec7550 _ZNSt3__110shared_ptrIN3per6ScreenILi1088EEEE11make_sharedIJRKiEEES4_DpOT_
// family 0x0ec6670 _ZNSt3__110shared_ptrIN3per6ScreenILi2416EEEE11make_sharedIJRKiEEES4_DpOT_
// family 0x0ec77e0 _ZNSt3__110shared_ptrIN3per6ScreenILi33232EEEE11make_sharedIJRKiEEES4_DpOT_
// family 0x0e103b0 _ZNSt3__110shared_ptrIN3per8PickableILi0EEEE11make_sharedIJRKNS1_8LevelArgEEEES4_DpOT_
// OPEN 0x0e12d30 _ZNSt3__110shared_ptrIN3per8PickableILi1EEEE11make_sharedIJRKNS1_8LevelArgEEEES4_DpOT_
// family 0x0e32560 _ZNSt3__110shared_ptrIN3per8SwitchedEE11make_sharedIJRKNS1_8LevelArgEEEES3_DpOT_
