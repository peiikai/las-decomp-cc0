// build: lto
// std::function members (clone, destroy, call wrapper) for every list of captured variables found in the game.
#include "lib/captures.h"

namespace per {
CAPTURES(Nothing,)
CAPTURES(One, Class* a;)
CAPTURES(OneInt, int a;)
CAPTURES(OneFloat, float a;)
CAPTURES(OneBool, bool a;)
CAPTURES(Two, Class* a; Class* b;)
CAPTURES(PtrInt, Class* a; int b;)
CAPTURES(PtrFloat, Class* a; float b;)
CAPTURES(PtrBool, Class* a; bool b;)
CAPTURES(TwoInts, int a; int b;)
CAPTURES(TwoFloats, float a; float b;)
CAPTURES(PtrTwoInts, Class* a; int b; int c;)
CAPTURES(PtrTwoFloats, Class* a; float b; float c;)
CAPTURES(PtrFloatInt, Class* a; float b; int c;)
CAPTURES(PtrIntBool, Class* a; int b; bool c;)
CAPTURES(PtrThreeFloats, Class* a; float b; float c; float d;)
CAPTURES(Three, Class* a; Class* b; Class* c;)
CAPTURES(TwoAndInt, Class* a; Class* b; int c;)
CAPTURES(TwoAndFloat, Class* a; Class* b; float c;)
CAPTURES(TwoAndBool, Class* a; Class* b; bool c;)
CAPTURES(Four, Class* a; Class* b; Class* c; Class* d;)
CAPTURES(Five, Class* a; Class* b; Class* c; Class* d; Class* e;)
CAPTURES(Weak, std::weak_ptr<Class> a;)
CAPTURES(PtrWeak, Class* p; std::weak_ptr<Class> a;)
CAPTURES(WeakPtr, std::weak_ptr<Class> a; Class* p;)
CAPTURES(WeakInt, std::weak_ptr<Class> a; int p;)
CAPTURES(WeakFloat, std::weak_ptr<Class> a; float p;)
CAPTURES(WeakBool, std::weak_ptr<Class> a; bool p;)
CAPTURES(WeakTwo, std::weak_ptr<Class> a; Class* p; Class* q;)
CAPTURES(PtrWeakPtr, Class* p; std::weak_ptr<Class> a; Class* q;)
CAPTURES(TwoWeak, Class* p; Class* q; std::weak_ptr<Class> a;)
CAPTURES(TwoWeakTwo, Class* p; Class* q; std::weak_ptr<Class> a; Class* r; Class* s;)
CAPTURES(WeakWeak, std::weak_ptr<Class> a; std::weak_ptr<Class> b;)

// shared_ptr captures; the pointed-to class was in use in the profiling session
CAPTURES(Shared, std::shared_ptr<Type<101>> a;)
CAPTURES(PtrShared, Class* p; std::shared_ptr<Type<102>> a;)
CAPTURES(SharedPtr, std::shared_ptr<Type<103>> a; Class* p;)
CAPTURES(SharedInt, std::shared_ptr<Type<104>> a; int p;)
CAPTURES(SharedFloat, std::shared_ptr<Type<105>> a; float p;)
CAPTURES(SharedBool, std::shared_ptr<Type<106>> a; bool p;)
CAPTURES(SharedTwo, std::shared_ptr<Type<107>> a; Class* p; Class* q;)
CAPTURES(PtrSharedPtr, Class* p; std::shared_ptr<Type<108>> a; Class* q;)
CAPTURES(PtrSharedTwo, Class* p; std::shared_ptr<Type<109>> a; Class* q; Class* r;)
CAPTURES(TwoShared, Class* p; Class* q; std::shared_ptr<Type<110>> a;)
CAPTURES(TwoSharedTwo, Class* p; Class* q; std::shared_ptr<Type<111>> a; Class* r; Class* s;)
CAPTURES(SharedShared, std::shared_ptr<Type<112>> a; std::shared_ptr<Type<113>> b;)
CAPTURES(SharedWeak, std::shared_ptr<Type<114>> a; std::weak_ptr<Class> b;)
CAPTURES(WeakShared, std::weak_ptr<Class> b; std::shared_ptr<Type<115>> a;)
CAPTURES(PtrSharedShared, Class* p; std::shared_ptr<Type<116>> a; std::shared_ptr<Type<117>> b;)

// shared_ptr captures; never released in the profiling session
CAPTURES(SharedCold, std::shared_ptr<Type<118>> a;)
CAPTURES(PtrSharedCold, Class* p; std::shared_ptr<Type<119>> a;)
CAPTURES(SharedPtrCold, std::shared_ptr<Type<120>> a; Class* p;)
CAPTURES(SharedIntCold, std::shared_ptr<Type<121>> a; int p;)
CAPTURES(SharedFloatCold, std::shared_ptr<Type<122>> a; float p;)
CAPTURES(SharedBoolCold, std::shared_ptr<Type<123>> a; bool p;)
CAPTURES(SharedTwoCold, std::shared_ptr<Type<124>> a; Class* p; Class* q;)
CAPTURES(PtrSharedPtrCold, Class* p; std::shared_ptr<Type<125>> a; Class* q;)
CAPTURES(PtrSharedTwoCold, Class* p; std::shared_ptr<Type<126>> a; Class* q; Class* r;)
CAPTURES(TwoSharedCold, Class* p; Class* q; std::shared_ptr<Type<127>> a;)
CAPTURES(TwoSharedTwoCold, Class* p; Class* q; std::shared_ptr<Type<128>> a; Class* r; Class* s;)
CAPTURES(SharedSharedCold, std::shared_ptr<Type<129>> a; std::shared_ptr<Type<130>> b;)
CAPTURES(SharedWeakCold, std::shared_ptr<Type<131>> a; std::weak_ptr<Class> b;)
CAPTURES(WeakSharedCold, std::weak_ptr<Class> b; std::shared_ptr<Type<132>> a;)
CAPTURES(PtrSharedSharedCold, Class* p; std::shared_ptr<Type<133>> a; std::shared_ptr<Type<134>> b;)

// std::function captures; counts of its destructor: 1000 500 250
CAPTURES(FuncEven, std::function<void(Arg<201>)> f;)
CAPTURES(PtrFuncEven, Class* p; std::function<void(Arg<202>)> f;)
CAPTURES(SharedFuncEven, std::shared_ptr<Type<135>> a; std::function<void(Arg<203>)> f;)
CAPTURES(WeakFuncEven, std::weak_ptr<Class> a; std::function<void(Arg<204>)> f;)

// std::function captures; counts of its destructor: 1000 1000 0
CAPTURES(FuncSmall, std::function<void(Arg<205>)> f;)
CAPTURES(PtrFuncSmall, Class* p; std::function<void(Arg<206>)> f;)
CAPTURES(SharedFuncSmall, std::shared_ptr<Type<136>> a; std::function<void(Arg<207>)> f;)
CAPTURES(WeakFuncSmall, std::weak_ptr<Class> a; std::function<void(Arg<208>)> f;)

// std::function captures; counts of its destructor: 1000 0 1000
CAPTURES(FuncLarge, std::function<void(Arg<209>)> f;)
CAPTURES(PtrFuncLarge, Class* p; std::function<void(Arg<210>)> f;)
CAPTURES(SharedFuncLarge, std::shared_ptr<Type<137>> a; std::function<void(Arg<211>)> f;)
CAPTURES(WeakFuncLarge, std::weak_ptr<Class> a; std::function<void(Arg<212>)> f;)

// std::function captures; counts of its destructor: 0 0 0
CAPTURES(FuncCold, std::function<void(Arg<213>)> f;)
CAPTURES(PtrFuncCold, Class* p; std::function<void(Arg<214>)> f;)
CAPTURES(SharedFuncCold, std::shared_ptr<Type<138>> a; std::function<void(Arg<215>)> f;)
CAPTURES(WeakFuncCold, std::weak_ptr<Class> a; std::function<void(Arg<216>)> f;)

// std::function captures; counts of its destructor: 1000 1 1
CAPTURES(FuncEmpty, std::function<void(Arg<217>)> f;)
CAPTURES(PtrFuncEmpty, Class* p; std::function<void(Arg<218>)> f;)
CAPTURES(SharedFuncEmpty, std::shared_ptr<Type<139>> a; std::function<void(Arg<219>)> f;)
CAPTURES(WeakFuncEmpty, std::weak_ptr<Class> a; std::function<void(Arg<220>)> f;)
CAPTURES(SharedSharedRare, std::shared_ptr<Type<174>> a; std::shared_ptr<Type<175>> b;)
CAPTURES(SharedSharedRare2, std::shared_ptr<Type<176>> a; std::shared_ptr<Type<177>> b;)
CAPTURES(SharedSharedRare3, std::shared_ptr<Type<180>> a; std::shared_ptr<Type<181>> b;)      // 0x186be0
CAPTURES(SharedOut, std::shared_ptr<Type<178>> a; std::shared_ptr<Type<179>> b;)          // 0x9433c0: the first class never ran
CAPTURES(SharedOut2, std::shared_ptr<Type<178>> a; std::shared_ptr<Type<177>> b;)         // 0x943580
CAPTURES(Function, std::function<void(Arg<244>)> f;)                                      // 0x1fcd0
CAPTURES(PtrThreeShared, Class* p; std::shared_ptr<Type<160>> a; std::shared_ptr<Type<161>> b; std::shared_ptr<Type<162>> c;)
CAPTURES(PtrThreeSharedCold, Class* p; std::shared_ptr<Type<163>> a; std::shared_ptr<Type<164>> b; std::shared_ptr<Type<165>> c;)
// A callback handed on together with more data. The const shared_ptr is copied even when the lambda itself is moved.
struct Handle { Class* p; Handle(const Handle& o) : p(o.p) {} };     // copied by its own constructor, not together with its neighbours
CAPTURES(PtrFunctionBool, Class* p; std::function<void(Arg<240>)> f; bool b;)                                     // 0x163200
CAPTURES(PtrFunctionShared, Class* p; std::function<void(Arg<241>)> f; Class* q; const std::shared_ptr<Type<170>> s; Class* r; Handle t;)       // 0x170640
CAPTURES(PtrFunctionSharedCold, Class* p; std::function<void(Arg<248>)> f; Class* q; const std::shared_ptr<Type<171>> s; Class* r; Handle t;)   // 0x16e150
CAPTURES(PtrFunctionSharedCold3, Class* p; std::function<void(Arg<242>)> f; Class* q; const std::shared_ptr<Type<174>> s; Class* r; Handle t;)   // keeps 0x5d9a0, 0xf1280
CAPTURES(PtrFunctionShared2, Class* p; std::function<void(Arg<241>)> f; Class* q; const std::shared_ptr<Type<172>> s; Class* r; Handle t;)
CAPTURES(PtrFunctionSharedCold2, Class* p; std::function<void(Arg<243>)> f; Class* q; const std::shared_ptr<Type<173>> s; Class* r; Handle t;)

// Assigning a new lambda to an existing std::function (0x107210), which swaps the old one out (0x108f90).
template <int N> struct SharedOnly { std::shared_ptr<Type<150 + N>> a; void operator()(Arg<231>) const { body(this); } };
template <int N> KEEP void assign(std::function<void(Arg<231>)>& f, SharedOnly<N>&& c) { f = std::move(c); }
template void assign(std::function<void(Arg<231>)>&, SharedOnly<1>&&);
template void assign(std::function<void(Arg<231>)>&, SharedOnly<2>&&);

KEEP void moveTo(std::function<void(Arg<234>)>* at, std::function<void(Arg<234>)>& f) { new (at) std::function<void(Arg<234>)>(std::move(f)); }     // 0x5d9a0

// A lambda that returns an empty shared_ptr (0x10a4d0): a job without a follow-up.
struct alignas(16) RunsSelf { Class* p; std::shared_ptr<Class> operator()() const { body(this); return std::shared_ptr<Class>(); } };     // 0x16e390
struct Runs { Class* p; std::shared_ptr<Class> operator()() const { body(p); return std::shared_ptr<Class>(); } };
template <class R, class C> KEEP std::function<R()> makeWithResult(const C& c) { return c; }
template std::function<std::shared_ptr<Class>()> makeWithResult(const Runs&);
template std::function<std::shared_ptr<Class>()> makeWithResult(const RunsSelf&);

// Passes a call on and notes that it was made (0x15ef20).
struct Noted { char _0[0x39]; bool mIsCalled; };
struct CallsAndNotes { Noted* p; std::function<void()> f; void operator()() const { Noted* noted = p; if (f) f(); noted->mIsCalled = true; } };
KEEP std::function<void()> makeNoted(const CallsAndNotes& c) { return c; }

// A lambda that returns two small numbers, called through std::function (0x176000).
struct Pair { unsigned char a, b; };
Pair answer(const void* captures);
struct GivesPair { std::weak_ptr<Class> a; Pair operator()(Class* const&, Class* const&) const { return answer(this); } };
KEEP std::function<Pair(Class* const&, Class* const&)> makePair(const GivesPair& c) { return c; }

// Captures with a context: five values that belong together, in a class with a copy constructor written by hand (each member is
// copied alone, 0x16c8a0). N: 1 used in the profiling session, 2 never released.
template <int N> struct Context {
    Class* a; std::shared_ptr<Type<140 + N>> b; Class* c; Class* d;
    Context(const Context& o) : a(o.a), b(o.b), c(o.c), d(o.d) {}
};
CAPTURES(PtrContext, Class* p; Context<1> c;)
CAPTURES(PtrContextCold, Class* p; Context<2> c;)
struct OneWithArg { Class* p; void operator()(Arg<231>) const { body(this); } };
KEEP std::function<void(Arg<231>)>& set(std::function<void(Arg<231>)>& f, const OneWithArg& c) { return f = c; }         // 0x93e8e0
template <int N> struct NothingAtAll { void operator()(Arg<233>) const { body(this); } };
template <int N> KEEP std::function<void(Arg<233>)>& set(std::function<void(Arg<233>)>& f, NothingAtAll<N> c) { return f = c; }     // 0xec14f0
template std::function<void(Arg<233>)>& set(std::function<void(Arg<233>)>&, NothingAtAll<1>);
template std::function<void(Arg<233>)>& set(std::function<void(Arg<233>)>&, NothingAtAll<2>);
struct OneWithArg2 { Class* p; void operator()(Arg<238>) const { body(this); } };
KEEP void swapThem(std::function<void(Arg<238>)>& a, std::function<void(Arg<238>)>& b) { a.swap(b); }        // a second caller, or it would be inlined
KEEP void setOnly(std::function<void(Arg<238>)>& f, const OneWithArg2& c) { f = c; }                                // 0xad8d40, other counts in swap
KEEP void setOnly(std::function<void(Arg<231>)>& f, const OneWithArg& c) { f = c; }                                // 0x8a7e30
struct ContextWithArg { Class* p; Context<2> c; void operator()(Arg<231>) const { body(this); } };
template <int N> struct NothingWithArg { void operator()(Arg<232>) const { body(this); } };
template <int N> KEEP std::function<void(Arg<232>)>& set(std::function<void(Arg<232>)>& f, NothingWithArg<N> c) { return f = c; }     // 0x16c550
template std::function<void(Arg<232>)>& set(std::function<void(Arg<232>)>&, NothingWithArg<1>);
template std::function<void(Arg<232>)>& set(std::function<void(Arg<232>)>&, NothingWithArg<2>);
KEEP std::function<void(Arg<231>)>& set(std::function<void(Arg<231>)>& f, const ContextWithArg& c) { return f = c; }     // 0x16d8a0
}

// Matched against the game (one address of each family):
// family 0x0006670 _ZNKSt3__110__function6__funcIN3per6SharedENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0065d30 _ZNSt3__110__function6__funcIN3per4WeakENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0007a50 _ZNSt3__110shared_ptrIN3per4TypeILi118EEEED2Ev
// family 0x0065dd0 _ZNKSt3__110__function6__funcIN3per4WeakENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0008b50 _ZNKSt3__110__function6__funcIN3per3OneENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0065e20 _ZNSt3__110__function6__funcIN3per4WeakENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0006600 _ZNSt3__110__function6__funcIN3per6SharedENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0006590 _ZNSt3__110__function6__funcIN3per6SharedENS_9allocatorIS3_EEFvvEED2Ev
// family 0x00066d0 _ZNKSt3__110__function6__funcIN3per6SharedENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0006710 _ZNSt3__110__function6__funcIN3per6SharedENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x016d8a0 _ZN3per3setERNSt3__18functionIFvNS_3ArgILi231EEEEEERKNS_14ContextWithArgE
// family 0x0065d10 _ZNSt3__110__function6__funcIN3per4WeakENS_9allocatorIS3_EEFvvEED2Ev
// family 0x004f8e0 _ZNSt3__110__function6__funcIN3per8FuncColdENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0019e60 _ZNKSt3__110__function6__funcIN3per7NothingENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0008b90 _ZNKSt3__110__function6__funcIN3per3OneENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x016c8a0 _ZNSt3__18functionIFvvEEC2IN3per10PtrContextEvEET_
// family 0x0065e10 _ZNSt3__110__function6__funcIN3per4WeakENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x016ca10 _ZNKSt3__110__function6__funcIN3per10PtrContextENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x004f8a0 _ZNSt3__110__function6__funcIN3per9FuncEmptyENS_9allocatorIS3_EEFvvEED2Ev
// family 0x0033ca0 _ZNSt3__110__function6__funcIN3per10SharedColdENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0058dd0 _ZNSt3__110__function6__funcIN3per9TwoSharedENS_9allocatorIS3_EEFvvEED0Ev
// family 0x016c930 _ZNSt3__110__function6__funcIN3per9TwoSharedENS_9allocatorIS3_EEFvvEED2Ev
// family 0x016cb50 _ZNSt3__110__function6__funcIN3per14PtrContextColdENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x016caf0 _ZNSt3__110__function6__funcIN3per14PtrContextColdENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x016ca90 _ZNKSt3__110__function6__funcIN3per10PtrContextENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0106ff0 _ZNKSt3__110__function6__funcIN3per11PtrFuncEvenENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0033d90 _ZNSt3__110__function6__funcIN3per10SharedColdENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0107210 _ZN3per6assignILi1EEEvRNSt3__18functionIFvNS_3ArgILi231EEEEEEONS_10SharedOnlyIXT_EEE
// family 0x015d1a0 _ZNSt3__18functionIFvvEEC2IN3per11PtrFuncEvenEvEET_
// family 0x0019e90 _ZNKSt3__110__function6__funcIN3per7NothingENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0107090 _ZNKSt3__110__function6__funcIN3per11PtrFuncEvenENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x000e690 _ZNSt3__18functionIFvN3per3ArgILi231EEEEE4swapERS5_
// family 0x015e050 _ZNSt3__110__function6__funcIN3per12PtrFuncSmallENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0061fa0 _ZNSt3__110__function6__funcIN3per14PtrThreeSharedENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0061eb0 _ZNSt3__110__function6__funcIN3per14PtrThreeSharedENS_9allocatorIS3_EEFvvEED2Ev
// family 0x0107140 _ZNSt3__110__function6__funcIN3per12PtrFuncSmallENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x016c550 _ZN3per3setILi1EEERNSt3__18functionIFvNS_3ArgILi232EEEEEES7_NS_14NothingWithArgIXT_EEE
// family 0x00621f0 _ZNSt3__110__function6__funcIN3per18PtrThreeSharedColdENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x00622d0 _ZNSt3__110__function6__funcIN3per18PtrThreeSharedColdENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x002dfc0 _ZNKSt3__110__function6__funcIN3per9SharedOutENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0062090 _ZNKSt3__110__function6__funcIN3per14PtrThreeSharedENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x010a4d0 _ZNSt3__110__function6__funcIN3per4RunsENS_9allocatorIS3_EEFNS_10shared_ptrINS2_5ClassEEEvEEclEv
// family 0x093e8e0 _ZN3per3setERNSt3__18functionIFvNS_3ArgILi231EEEEEERKNS_10OneWithArgE
// family 0x015e010 _ZNSt3__110__function6__funcIN3per11PtrFuncEvenENS_9allocatorIS3_EEFvvEED2Ev
// family 0x0170640 _ZNKSt3__110__function6__funcIN3per17PtrFunctionSharedENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0033c80 _ZNSt3__110__function6__funcIN3per10SharedColdENS_9allocatorIS3_EEFvvEED2Ev
// family 0x0170430 _ZNSt3__18functionIFvvEEC2IN3per17PtrFunctionSharedEvEET_
// family 0x0170720 _ZNKSt3__110__function6__funcIN3per17PtrFunctionSharedENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0062150 _ZNKSt3__110__function6__funcIN3per14PtrThreeSharedENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x002e040 _ZNKSt3__110__function6__funcIN3per9SharedOutENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0077ab0 _ZNSt3__18functionIFvN3per3ArgILi232EEEEE4swapERS5_
// family 0x015e1d0 _ZNSt3__110__function6__funcIN3per11PtrFuncEvenENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x02c1310 _ZNKSt3__110__function6__funcIN3per7PtrWeakENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x016e150 _ZNKSt3__110__function6__funcIN3per21PtrFunctionSharedColdENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x016df70 _ZNSt3__18functionIFvvEEC2IN3per21PtrFunctionSharedColdEvEET_
// family 0x0163200 _ZNKSt3__110__function6__funcIN3per15PtrFunctionBoolENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0170500 _ZNSt3__110__function6__funcIN3per17PtrFunctionSharedENS_9allocatorIS3_EEFvvEED2Ev
// family 0x016e0b0 _ZNSt3__110__function6__funcIN3per21PtrFunctionSharedColdENS_9allocatorIS3_EEFvvEED0Ev
// family 0x016e010 _ZNSt3__110__function6__funcIN3per21PtrFunctionSharedColdENS_9allocatorIS3_EEFvvEED2Ev
// family 0x005d9a0 _ZNSt3__18functionIFvN3per3ArgILi242EEEEEC2EOS5_
// family 0x01705a0 _ZNSt3__110__function6__funcIN3per17PtrFunctionSharedENS_9allocatorIS3_EEFvvEED0Ev
// family 0x01630c0 _ZNSt3__18functionIFvvEEC2IN3per15PtrFunctionBoolEvEET_
// family 0x0ec14f0 _ZN3per3setILi1EEERNSt3__18functionIFvNS_3ArgILi233EEEEEES7_NS_12NothingAtAllIXT_EEE
// family 0x0186be0 _ZNSt3__110__function6__funcIN3per17SharedSharedRare3ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0060a70 _ZNSt3__18functionIFvvEEC2IN3per14PtrThreeSharedEvEET_
// family 0x01707e0 _ZNSt3__110__function6__funcIN3per18PtrFunctionShared2ENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x016e270 _ZNSt3__110__function6__funcIN3per22PtrFunctionSharedCold2ENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x016e300 _ZNSt3__110__function6__funcIN3per22PtrFunctionSharedCold2ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x08a7e30 _ZN3per7setOnlyERNSt3__18functionIFvNS_3ArgILi231EEEEEERKNS_10OneWithArgE
// family 0x08ba200 _ZNSt3__110__function6__funcIN3per17SharedSharedRare2ENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x08ba2a0 _ZNSt3__110__function6__funcIN3per17SharedSharedRare2ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0170870 _ZNSt3__110__function6__funcIN3per18PtrFunctionShared2ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x07fc0a0 _ZNSt3__110__function6__funcIN3per16SharedSharedRareENS_9allocatorIS3_EEFvvEED2Ev
// family 0x001fcd0 _ZNKSt3__110__function6__funcIN3per8FunctionENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x016e1f0 _ZNKSt3__110__function6__funcIN3per21PtrFunctionSharedColdENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x01632a0 _ZNKSt3__110__function6__funcIN3per15PtrFunctionBoolENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x07fc150 _ZNSt3__110__function6__funcIN3per16SharedSharedRareENS_9allocatorIS3_EEFvvEED0Ev
// family 0x00f1280 _ZNSt3__18functionIFvN3per3ArgILi242EEEEEC2ERKS5_
// family 0x0008530 _ZNSt3__110__function6__funcIN3per9FuncSmallENS_9allocatorIS3_EEFvvEED0Ev
// family 0x02c1370 _ZNKSt3__110__function6__funcIN3per7PtrWeakENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0176000 _ZNSt3__110__function6__funcIN3per9GivesPairENS_9allocatorIS3_EEFNS2_4PairERKPNS2_5ClassESA_EEclESA_SA_
// family 0x02c12d0 _ZNSt3__110__function6__funcIN3per7PtrWeakENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0008630 _ZNSt3__110__function6__funcIN3per9FuncSmallENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0943430 _ZNSt3__110__function6__funcIN3per9SharedOutENS_9allocatorIS3_EEFvvEED0Ev
// family 0x001fd60 _ZNKSt3__110__function6__funcIN3per8FunctionENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x015ef20 _ZNSt3__110__function6__funcIN3per13CallsAndNotesENS_9allocatorIS3_EEFvvEEclEv
// family 0x09433c0 _ZNSt3__110__function6__funcIN3per9SharedOutENS_9allocatorIS3_EEFvvEED2Ev
// family 0x09435e0 _ZNSt3__110__function6__funcIN3per10SharedOut2ENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x02c13c0 _ZNSt3__110__function6__funcIN3per7PtrWeakENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x016e390 _ZNSt3__110__function6__funcIN3per8RunsSelfENS_9allocatorIS3_EEFNS_10shared_ptrINS2_5ClassEEEvEEclEv
// family 0x0943580 _ZNSt3__110__function6__funcIN3per10SharedOut2ENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x08209f0 _ZNSt3__110__function6__funcIN3per9PtrSharedENS_9allocatorIS3_EEFvvEED0Ev
// family 0x001fc30 _ZNSt3__110__function6__funcIN3per9FuncSmallENS_9allocatorIS3_EEFvvEED2Ev
// family 0x0820980 _ZNSt3__110__function6__funcIN3per9PtrSharedENS_9allocatorIS3_EEFvvEED2Ev
// family 0x02c12b0 _ZNSt3__110__function6__funcIN3per7PtrWeakENS_9allocatorIS3_EEFvvEED2Ev
// family 0x001fde0 _ZNSt3__110__function6__funcIN3per9FuncSmallENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x00301a0 _ZNKSt3__110__function6__funcIN3per3TwoENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x08035e0 _ZNKSt3__110__function6__funcIN3per9SharedPtrENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0820a60 _ZNKSt3__110__function6__funcIN3per9PtrSharedENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0820b60 _ZNSt3__110__function6__funcIN3per9PtrSharedENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0820b00 _ZNSt3__110__function6__funcIN3per9PtrSharedENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x07e7a60 _ZNKSt3__110__function6__funcIN3per9SharedIntENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0023f60 _ZNSt3__110__function6__funcIN3per7PtrWeakENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x0803640 _ZNKSt3__110__function6__funcIN3per9SharedPtrENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x09c2800 _ZNSt3__110__function6__funcIN3per17SharedSharedRare2ENS_9allocatorIS3_EEFvvEED0Ev
// family 0x09c2750 _ZNSt3__110__function6__funcIN3per17SharedSharedRare2ENS_9allocatorIS3_EEFvvEED2Ev
// family 0x0012f70 _ZNKSt3__110__function6__funcIN3per3TwoENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00f14a0 _ZNSt3__110__function6__funcIN3per8FuncColdENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0820ac0 _ZNKSt3__110__function6__funcIN3per9PtrSharedENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00f1350 _ZNSt3__110__function6__funcIN3per8FuncColdENS_9allocatorIS3_EEFvvEED2Ev
// family 0x00102c0 _ZNKSt3__110__function6__funcIN3per8FuncEvenENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x03adcf0 _ZNKSt3__110__function6__funcIN3per6OneIntENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x07e7ac0 _ZNKSt3__110__function6__funcIN3per9SharedIntENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00084f0 _ZNSt3__110__function6__funcIN3per8FuncEvenENS_9allocatorIS3_EEFvvEED2Ev
// family 0x0010350 _ZNKSt3__110__function6__funcIN3per8FuncEvenENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x00f1470 _ZNSt3__110__function6__funcIN3per8FuncColdENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x002df10 _ZNSt3__110__function6__funcIN3per12SharedSharedENS_9allocatorIS3_EEFvvEED0Ev
// family 0x002de60 _ZNSt3__110__function6__funcIN3per12SharedSharedENS_9allocatorIS3_EEFvvEED2Ev
// family 0x073ad80 _ZNKSt3__110__function6__funcIN3per7WeakIntENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x05c91a0 _ZNKSt3__110__function6__funcIN3per7WeakPtrENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x002e0a0 _ZNSt3__110__function6__funcIN3per12SharedSharedENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x002e140 _ZNSt3__110__function6__funcIN3per12SharedSharedENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x04051d0 _ZNSt3__110__function6__funcIN3per13WeakFuncEmptyENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0405160 _ZNSt3__110__function6__funcIN3per13WeakFuncEmptyENS_9allocatorIS3_EEFvvEED2Ev
// family 0x08a7b60 _ZNSt3__110__function6__funcIN3per11PtrFuncColdENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0008600 _ZNSt3__110__function6__funcIN3per8FuncEvenENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x002cd50 _ZNKSt3__110__function6__funcIN3per5ThreeENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x01450a0 _ZNKSt3__110__function6__funcIN3per8WeakBoolENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x08033c0 _ZNKSt3__110__function6__funcIN3per10SharedBoolENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x073ade0 _ZNKSt3__110__function6__funcIN3per7WeakIntENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x05c9200 _ZNKSt3__110__function6__funcIN3per7WeakPtrENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0112c50 _ZNSt3__110__function6__funcIN3per13PtrSharedColdENS_9allocatorIS3_EEFvvEED0Ev
// family 0x08a7b20 _ZNSt3__110__function6__funcIN3per12PtrFuncEmptyENS_9allocatorIS3_EEFvvEED2Ev
// family 0x0106f50 _ZNSt3__110__function6__funcIN3per12PtrFuncSmallENS_9allocatorIS3_EEFvvEED2Ev
// family 0x03add30 _ZNKSt3__110__function6__funcIN3per6OneIntENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x002a4e0 _ZNKSt3__110__function6__funcIN3per7OneBoolENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0017a80 _ZNSt3__18functionIFvvEEC2IN3per8FuncEvenEvEET_
// family 0x0058eb0 _ZNSt3__110__function6__funcIN3per9TwoSharedENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x007fba0 _ZNKSt3__110__function6__funcIN3per10SharedWeakENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0982a60 _ZNKSt3__110__function6__funcIN3per10WeakSharedENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0145100 _ZNKSt3__110__function6__funcIN3per8WeakBoolENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0803420 _ZNKSt3__110__function6__funcIN3per10SharedBoolENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x09829e0 _ZNSt3__110__function6__funcIN3per10WeakSharedENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0982960 _ZNSt3__110__function6__funcIN3per10WeakSharedENS_9allocatorIS3_EEFvvEED2Ev
// family 0x08a7ce0 _ZNSt3__110__function6__funcIN3per12PtrFuncEmptyENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x0107110 _ZNSt3__110__function6__funcIN3per12PtrFuncSmallENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x0112da0 _ZNSt3__110__function6__funcIN3per13PtrSharedColdENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x007fb20 _ZNSt3__110__function6__funcIN3per10SharedWeakENS_9allocatorIS3_EEFvvEED0Ev
// family 0x007faa0 _ZNSt3__110__function6__funcIN3per10SharedWeakENS_9allocatorIS3_EEFvvEED2Ev
// family 0x002cd90 _ZNKSt3__110__function6__funcIN3per5ThreeENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x007fc20 _ZNKSt3__110__function6__funcIN3per10SharedWeakENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0982ae0 _ZNKSt3__110__function6__funcIN3per10WeakSharedENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x08055a0 _ZNSt3__110__function6__funcIN3per9TwoSharedENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0106f90 _ZNSt3__110__function6__funcIN3per11PtrFuncEvenENS_9allocatorIS3_EEFvvEED0Ev
// family 0x09681f0 _ZNSt3__110__function6__funcIN3per17SharedSharedRare3ENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0968140 _ZNSt3__110__function6__funcIN3per17SharedSharedRare3ENS_9allocatorIS3_EEFvvEED2Ev
// family 0x07fc2e0 _ZNSt3__110__function6__funcIN3per16SharedSharedRareENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x07fc380 _ZNSt3__110__function6__funcIN3per16SharedSharedRareENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0012910 _ZNKSt3__110__function6__funcIN3per4FourENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0112c30 _ZNSt3__110__function6__funcIN3per13PtrSharedColdENS_9allocatorIS3_EEFvvEED2Ev
// family 0x002a520 _ZNKSt3__110__function6__funcIN3per7OneBoolENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x07fdd80 _ZNSt3__110__function6__funcIN3per7TwoWeakENS_9allocatorIS3_EEFvvEED0Ev
// family 0x0100000 _ZNKSt3__110__function6__funcIN3per8RunsSelfENS_9allocatorIS3_EEFNS_10shared_ptrINS2_5ClassEEEvEE7__cloneEv
// family 0x007fc80 _ZNSt3__110__function6__funcIN3per10SharedWeakENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x007fcf0 _ZNSt3__110__function6__funcIN3per10SharedWeakENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x1023500 _ZNKSt3__110__function6__funcIN3per7TwoWeakENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0fd38f0 _ZNSt3__110__function6__funcIN3per6SharedENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0fa9c40 _ZNSt3__110__function6__funcIN3per9FuncLargeENS_9allocatorIS3_EEFvvEED0Ev
// family 0x07fde90 _ZNSt3__110__function6__funcIN3per7TwoWeakENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0fa9df0 _ZNSt3__110__function6__funcIN3per9FuncLargeENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// family 0x0935480 _ZNKSt3__110__function6__funcIN3per4FiveENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0b9b700 _ZNSt3__110__function6__funcIN3per8WeakWeakENS_9allocatorIS3_EEFvvEED0Ev
// family 0x1023560 _ZNKSt3__110__function6__funcIN3per7TwoWeakENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x0100040 _ZNKSt3__110__function6__funcIN3per8RunsSelfENS_9allocatorIS3_EEFNS_10shared_ptrINS2_5ClassEEEvEE7__cloneEPNS0_6__baseIS9_EE
// family 0x09354d0 _ZNKSt3__110__function6__funcIN3per4FiveENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// family 0x10234a0 _ZNSt3__110__function6__funcIN3per7TwoWeakENS_9allocatorIS3_EEFvvEED2Ev
// family 0x10235a0 _ZNSt3__110__function6__funcIN3per7TwoWeakENS_9allocatorIS3_EEFvvEE7destroyEv
// family 0x0ad8d40 _ZN3per7setOnlyERNSt3__18functionIFvNS_3ArgILi238EEEEEERKNS_11OneWithArg2E
// family 0x016b470 _ZNSt3__18functionIFvN3per3ArgILi248EEEEEC2ERKS5_
// family 0x00999c0 _ZNSt3__18functionIFvN3per3ArgILi238EEEEE4swapERS5_
