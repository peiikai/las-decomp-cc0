// build: lto
// More lambdas and the functions that store them (see captures.cpp), in a file of their own to keep each build short.
#include "lib/captures.h"

namespace per {
// Storing a lambda that holds one shared_ptr (0x9c89c0; 0x98ec30 for a class that never ran).
template <int N> struct OnlyShared { std::shared_ptr<Type<N>> a; void operator()(Arg<301>) const { body(this); } };
template <int N> KEEP std::function<void(Arg<301>)>& store(std::function<void(Arg<301>)>& f, OnlyShared<N>&& c) { return f = std::move(c); }
template std::function<void(Arg<301>)>& store(std::function<void(Arg<301>)>&, OnlyShared<301>&&);
template std::function<void(Arg<301>)>& store(std::function<void(Arg<301>)>&, OnlyShared<302>&&);

// The same with a weak_ptr (0x405630): captured from a const reference, so it is copied twice.
struct OnlyWeak { const std::weak_ptr<Class> a; void operator()(Arg<301>) const { body(this); } };
KEEP void storeOnly(std::function<void(Arg<301>)>& f, const std::weak_ptr<Class>& w) { f = OnlyWeak{w}; }

// A lambda with a shared_ptr that was nearly always empty when it was destroyed (0x12b5f0, 0x12b760, 0xf5150).
template <int N> struct RareShared { std::shared_ptr<Type<N>> a; void operator()(Arg<301>) const { body(this); } };
template <class C> KEEP std::function<void(Arg<301>)> make2(const C& c) { return c; }
template std::function<void(Arg<301>)> make2(const RareShared<303>&);
template std::function<void(Arg<301>)> make2(const RareShared<304>&);

// A job that uses all it captured and has no follow-up (0x10a9b0).
struct RunsAll { Class* p; Class* q; std::shared_ptr<Class> operator()() const { body(this); return std::shared_ptr<Class>(); } };
KEEP std::function<std::shared_ptr<Class>()> makeRunsAll(const RunsAll& c) { return c; }
}

// Matched against the game (one address of each family):
// family 0x098ec30 _ZN3per5storeILi302EEERNSt3__18functionIFvNS_3ArgILi301EEEEEES7_ONS_10OnlySharedIXT_EEE
// family 0x00f5150 _ZNSt3__110__function6__funcIN3per10RareSharedILi303EEENS_9allocatorIS4_EEFvNS2_3ArgILi301EEEEED2Ev
// family 0x09c89c0 _ZN3per5storeILi301EEERNSt3__18functionIFvNS_3ArgILi301EEEEEES7_ONS_10OnlySharedIXT_EEE
// family 0x012b5f0 _ZNSt3__110__function6__funcIN3per10RareSharedILi304EEENS_9allocatorIS4_EEFvNS2_3ArgILi301EEEEED0Ev
// family 0x010a9b0 _ZNSt3__110__function6__funcIN3per7RunsAllENS_9allocatorIS3_EEFNS_10shared_ptrINS2_5ClassEEEvEEclEv
// family 0x012b760 _ZNSt3__110__function6__funcIN3per10RareSharedILi304EEENS_9allocatorIS4_EEFvNS2_3ArgILi301EEEEE18destroy_deallocateEv
// family 0x00f51c0 _ZNSt3__110__function6__funcIN3per10RareSharedILi303EEENS_9allocatorIS4_EEFvNS2_3ArgILi301EEEEED0Ev
// family 0x0fd38f0 _ZNSt3__110__function6__funcIN3per10OnlySharedILi301EEENS_9allocatorIS4_EEFvNS2_3ArgILi301EEEEE18destroy_deallocateEv
