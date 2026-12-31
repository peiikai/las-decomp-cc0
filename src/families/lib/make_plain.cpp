// build: lto
// std::make_shared for objects that are made without arguments (0xec3030), and for a class whose constructor is known (0x36da0).
#include <memory>

#define KEEP __attribute__((used))

namespace per {
struct Based : std::enable_shared_from_this<Based> { virtual int v0() const; virtual ~Based(); };
template <int SIZE> struct alignas(16) Plain : Based { Plain(); ~Plain() override; char _18[SIZE - 0x18]; };
template <int SIZE> struct PlainLight : Based { PlainLight(); ~PlainLight() override; char _18[SIZE - 0x18]; };       // needs no 16 byte alignment
template <class T> KEEP void makePlain(std::shared_ptr<Based>& p) { p = std::make_shared<T>(); p = std::make_shared<T>(); }

struct Setup;
struct alignas(16) Parent : Based { Parent(const Setup& s); ~Parent() override; char _18[0x8c]; unsigned short mFlags; char _a6[0x202]; };
struct Target;
template <int Flags> struct Child : Parent {
    Child(const Setup& s) : Parent(s) { mFlags |= Flags; }
    ~Child() override;
    std::shared_ptr<Target> mTarget;                    // 0x2a8
};
template <int Flags> KEEP void makeChild(std::shared_ptr<Based>& p, const Setup& s) { p = std::make_shared<Child<Flags>>(s); p = std::make_shared<Child<Flags>>(s); }
template void makePlain<PlainLight<0xb0>>(std::shared_ptr<Based>&);
template void makePlain<PlainLight<0xd0>>(std::shared_ptr<Based>&);
template void makePlain<PlainLight<0x158>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x1e0>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x210>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x290>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x2a0>>(std::shared_ptr<Based>&);
template void makePlain<PlainLight<0x358>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x3f0>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x570>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x5d0>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0xa40>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0xd70>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0xd80>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0xeb0>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x11a0>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x1260>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x1350>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x14f0>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x1d20>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x2e60>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x4250>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x5500>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x6300>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x64d0>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0x7aa0>>(std::shared_ptr<Based>&);
template void makePlain<Plain<0xa1c0>>(std::shared_ptr<Based>&);
template void makeChild<0x81>(std::shared_ptr<Based>&, const Setup&);
template void makeChild<0x801>(std::shared_ptr<Based>&, const Setup&);
template void makeChild<0x1001>(std::shared_ptr<Based>&, const Setup&);
}
// family 0x0ec3e60 _ZNSt3__110shared_ptrIN3per10PlainLightILi176EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec4fa0 _ZNSt3__110shared_ptrIN3per10PlainLightILi208EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec4d10 _ZNSt3__110shared_ptrIN3per10PlainLightILi344EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec3b50 _ZNSt3__110shared_ptrIN3per5PlainILi480EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec5d80 _ZNSt3__110shared_ptrIN3per5PlainILi528EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec4840 _ZNSt3__110shared_ptrIN3per5PlainILi656EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec5950 _ZNSt3__110shared_ptrIN3per5PlainILi672EEEE11make_sharedIJEEES4_DpOT_
// family 0x0f2a130 _ZNSt3__110shared_ptrIN3per10PlainLightILi856EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec4aa0 _ZNSt3__110shared_ptrIN3per5PlainILi1008EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ecab90 _ZNSt3__110shared_ptrIN3per5PlainILi1392EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec93d0 _ZNSt3__110shared_ptrIN3per5PlainILi1488EEEE11make_sharedIJEEES4_DpOT_
// family 0x0eca310 _ZNSt3__110shared_ptrIN3per5PlainILi2624EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec8e90 _ZNSt3__110shared_ptrIN3per5PlainILi3440EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec3030 _ZNSt3__110shared_ptrIN3per5PlainILi3456EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec4180 _ZNSt3__110shared_ptrIN3per5PlainILi3760EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec6120 _ZNSt3__110shared_ptrIN3per5PlainILi4512EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec9b00 _ZNSt3__110shared_ptrIN3per5PlainILi4704EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec8c20 _ZNSt3__110shared_ptrIN3per5PlainILi4944EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec7ec0 _ZNSt3__110shared_ptrIN3per5PlainILi5360EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec9630 _ZNSt3__110shared_ptrIN3per5PlainILi7456EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec7bf0 _ZNSt3__110shared_ptrIN3per5PlainILi11872EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec9890 _ZNSt3__110shared_ptrIN3per5PlainILi16976EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ecae00 _ZNSt3__110shared_ptrIN3per5PlainILi21760EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec9160 _ZNSt3__110shared_ptrIN3per5PlainILi25344EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ecb390 _ZNSt3__110shared_ptrIN3per5PlainILi25808EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ecb0d0 _ZNSt3__110shared_ptrIN3per5PlainILi31392EEEE11make_sharedIJEEES4_DpOT_
// family 0x0ec63e0 _ZNSt3__110shared_ptrIN3per5PlainILi41408EEEE11make_sharedIJEEES4_DpOT_
// family 0x0036da0 _ZNSt3__110shared_ptrIN3per5ChildILi129EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0942250 _ZNSt3__110shared_ptrIN3per5ChildILi2049EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0a94390 _ZNSt3__110shared_ptrIN3per5ChildILi4097EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
