// build: lto manager.cpp base_object.cpp
// Behaviors (lib/behavior.h) that each hang below one object, with what they hold; 17 classes, seen from the end of each. The members were read
// from what the destructors destroy: members are called after their offsets, gaps and all names are not known. The numbers of Held, Told and Known only
// say how often such a member was set (config/profile.csv).
#include "lib/behavior.h"
#include "engine/Signal.h"
#include <functional>
#include <unordered_map>
#include <vector>

#define KEEP __attribute__((used))

namespace nn { namespace util {
struct alignas(16) Vector3f { long a, b; __attribute__((visibility("default"))) static const Vector3f ConstantOne, ConstantZero; };
struct alignas(16) Quaternion { long a, b; __attribute__((visibility("default"))) static const Quaternion ConstantIdentity; };
}}

namespace per {
template <int Use> struct Told; template <int Use> struct Held; template <int Use> struct Known; template <int Use> struct Item;
template <int Use> struct Owned { ~Owned(); long _0; };
struct Quiet; struct Busy; struct Loud; struct Entry { long _0; }; struct Tail { ~Tail(); long _0; };
template <int Use> struct Two { std::weak_ptr<BaseObject> a, b; Tail c; };
struct Marks { float a = -1; short b = 0, c = -1; };
struct Hit {
    nn::util::Vector3f m0; Marks m10; short m18 = 0, m1a, m1c = 0, m1e[6], m2a[2] = {0, 0}; bool m2e = true, m2f = true; float m30 = -1; char m34 = 0; signed char m35 = -1;
    void clear() { for (short& x : m1e) x = -1; m1a = -1; m0 = nn::util::Vector3f::ConstantZero; }
};
extern const char kTable[];             // 0x1701a80
struct Follower : Behavior { using Behavior::Behavior; ~Follower() override {} std::weak_ptr<BaseObject> mTarget; };      // 0xc9220 in object_end.cpp

struct Job_8d9af0 : Follower {                                             // 0x8d9af0
    KEEP Job_8d9af0(const Place& place) : Follower(place) {}
    ~Job_8d9af0() override {}
    std::shared_ptr<Held<0>> m68;
};

struct Job_123740 : Behavior {                                             // 0x123740
    KEEP Job_123740(const Place& place) : Behavior(place) {}
    ~Job_123740() override {}
    std::shared_ptr<Held<0>> m58;
    char _68[0x8];
    std::function<void(Told<1>)> m70;
};

struct Job_124070 : Behavior {                                             // 0x124070
    KEEP Job_124070(const Place& place) : Behavior(place) {}
    ~Job_124070() override = default;
    char _58[0x48];
    std::function<void(Told<1>)> ma0;
};

struct Job_c9750 : Follower {                                              // 0xc9750
    KEEP Job_c9750(const Place& place) : Follower(place) {}
    ~Job_c9750() override {}
    char _68[0x8];
    std::shared_ptr<Held<0>> m70;
    char _80[0x8];
    std::shared_ptr<Held<0>> m88;
    char _98[0x10];
    std::weak_ptr<BaseObject> ma8;
};

struct Job_12dfe0 : Behavior {                                             // 0x12dfe0
    KEEP Job_12dfe0(const Place& place) : Behavior(place) {}
    ~Job_12dfe0() override {}
    char _58[0x38];
    std::shared_ptr<Held<0>> m90;
    std::function<void(Told<2>)> ma0;
    std::function<void(Told<3>)> md0;
};

struct Job_f00d0 : Behavior {                                              // 0xf00d0
    KEEP Job_f00d0(const Place& place, const std::shared_ptr<Held<0>>& a) : Behavior(place), m58(a) {}
    ~Job_f00d0() override {}
    std::shared_ptr<Held<0>> m58;
    std::shared_ptr<Held<1>> m68;
    Marks m78;
};

struct Job_131fb0 : Behavior {                                             // 0x131fb0
    Job_131fb0(const Place& place, const std::shared_ptr<Held<4>>& a, const char* name);
    ~Job_131fb0() override = default;
    std::shared_ptr<Held<2>> m58;
    std::shared_ptr<Held<3>> m68;
    std::shared_ptr<Held<4>> m78;
    const char* m88;
    std::shared_ptr<Held<5>> m90;
    std::shared_ptr<Held<6>> ma0;
    nn::util::Vector3f mb0 = nn::util::Vector3f::ConstantOne; nn::util::Quaternion mc0 = nn::util::Quaternion::ConstantIdentity; nn::util::Vector3f md0 = nn::util::Vector3f::ConstantZero;
    const char* me0 = kTable; bool me8 = true, me9 = false, mea = true;
};
KEEP Job_131fb0::Job_131fb0(const Place& place, const std::shared_ptr<Held<4>>& a, const char* name) : Behavior(place), m78(a), m88(name) {}         // 0x134da0: not in the class, so the callers know what it does with its arguments

struct Job_11c330 : Behavior {                                             // 0x11c330
    KEEP Job_11c330(const Place& place) : Behavior(place) {}
    ~Job_11c330() override {}
    char _58[0x10];
    engine::Signal<void(Busy*)> m68;
};

struct Job_12d710 : Behavior {                                             // 0x12d710
    KEEP Job_12d710(const Place& place) : Behavior(place) {}
    ~Job_12d710() override {}
    std::weak_ptr<BaseObject> m58;
    int m68 = 0; char m6c = 0;
    engine::Signal<void(Quiet*)> m70;
    engine::Signal<void(Quiet*)> mc8;
    std::function<void(Told<0>)> m120;
};

struct Job_1293d0 : Behavior {                                             // 0x1293d0
    KEEP Job_1293d0(const Place& place) : Behavior(place) {}
    ~Job_1293d0() override {}
    char _58[0x8];
    std::function<void(Told<0>)> m60;
    char _90[0x18];
    engine::Signal<void(Busy*)> ma8;
};

struct Job_13b720 : Behavior {                                             // 0x13b720
    KEEP Job_13b720(const Place& place) : Behavior(place) {}
    ~Job_13b720() override = default;
    engine::Signal<void(Busy*)> m58;
    engine::Signal<void(Loud*)> mb0;
    char _108[0x8];
    std::function<void(Told<0>)> m110;
};

struct Job_eb410 : Behavior {                                              // 0xeb410
    KEEP Job_eb410(const Place& place) : Behavior(place) { mb0.clear(); }
    ~Job_eb410() override {}
    std::shared_ptr<Held<3>> m58;
    std::unique_ptr<Two<1>> m68;
    int m70 = -1;
    std::function<void(Told<4>)> m80 = [](Told<4>&&) {};
    Hit mb0;
    nn::util::Vector3f mf0 = nn::util::Vector3f::ConstantZero; nn::util::Quaternion m100 = nn::util::Quaternion::ConstantIdentity; nn::util::Vector3f m110 = nn::util::Vector3f::ConstantOne; bool m120 = false, m121 = true;
    std::function<void(Told<5>)> m130;
};

struct Job_d8940 : Behavior {                                              // 0xd8940
    KEEP Job_d8940(const Place& place) : Behavior(place) {}
    ~Job_d8940() override = default;
    std::weak_ptr<BaseObject> m58;
    engine::Signal<void(Busy*)> m68;
    engine::Signal<void(Busy*)> mc0;
    engine::Signal<void(Busy*)> m118;
    engine::Signal<void(Busy*)> m170;
    engine::Signal<void(Busy*)> m1c8;
    std::function<void(Told<0>)> m220;
    char m250 = 0, m251 = 3;
    nn::util::Vector3f m260 = nn::util::Vector3f::ConstantZero; nn::util::Quaternion m270 = nn::util::Quaternion::ConstantIdentity; nn::util::Vector3f m280 = nn::util::Vector3f::ConstantOne; bool m290 = false, m291 = true, m292 = true; int m294 = 0;
};

struct Job_1229c0 : Behavior {                                             // 0x1229c0
    KEEP Job_1229c0(const Place& place) : Behavior(place) {}
    ~Job_1229c0() override = default;
    std::weak_ptr<BaseObject> m58;
    engine::Signal<void(Busy*)> m68;
    engine::Signal<void(Busy*)> mc0;
    engine::Signal<void(Busy*)> m118;
    engine::Signal<void(Busy*)> m170;
    engine::Signal<void(Busy*)> m1c8;
    engine::Signal<void(Busy*)> m220;
    char _278[0x8];
    std::function<void(Told<0>)> m280;
    char m2b0 = 0, m2b1 = 0, m2b2 = 3;
};

struct Job_a9270 : Behavior {                                              // 0xa9270
    KEEP Job_a9270(const Place& place) : Behavior(place) {}
    ~Job_a9270() override {}
    std::weak_ptr<Known<1>> m58;
    std::vector<std::shared_ptr<Item<0>>> m68;
    char _80[0x68];
    engine::Signal<void(Busy*)> me8;
    std::unique_ptr<Owned<0>> m140;
};

struct Job_11d200 : Behavior {                                             // 0x11d200
    KEEP Job_11d200(const Place& place) : Behavior(place) {}
    ~Job_11d200() override {}
    char _58[0x8];
    std::function<void(Told<6>)> m60;
    std::function<void(Told<7>)> m90;
    std::shared_ptr<Held<12>> mc0;
    std::shared_ptr<Held<13>> md0;
    std::shared_ptr<Held<7>> me0;
    char _f0[0x8];
    std::unordered_map<unsigned long, Entry> mf8;
    char _120[0x8];
    std::vector<Entry> m128;
};

struct Job_f1d50 : Behavior {                                              // 0xf1d50
    KEEP Job_f1d50(const Place& place) : Behavior(place) {}
    ~Job_f1d50() override {}
    char _58[0x8];
    std::function<void(Told<8>)> m60;
    std::function<void(Told<9>)> m90;
    std::function<void(Told<10>)> mc0;
    std::function<void(Told<11>)> mf0;
    std::function<void(Told<12>)> m120;
    std::function<void(Told<13>)> m150;
    std::function<void(Told<14>)> m180;
    std::function<void(Told<15>)> m1b0;
    std::function<void(Told<16>)> m1e0;
    std::function<void(Told<12>)> m210;
    std::function<void(Told<17>)> m240;
    std::function<void(Told<18>)> m270;
    std::function<void(Told<19>)> m2a0;
    char _2d0[0xd8];
    engine::Signal<void(Busy*)> m3a8;
    std::function<void(Told<20>)> m400;
    std::function<void(Told<21>)> m430;
    std::function<void(Told<22>)> m460;
    char _490[0x10];
    std::function<void(Told<23>)> m4a0;
    std::function<void(Told<24>)> m4d0;
};

// The shadow under some objects is made without its object, by a function for each kind (lib/create.h). Two callers made for size, so that it stays a function.
template <int N> std::shared_ptr<Job_131fb0> makeShadow(const Behavior::Place& place) { return std::shared_ptr<Job_131fb0>(new Job_131fb0(place, nullptr, N ? "FakeShadowCircle" : "FakeShadowDeguZol")); }       // 0x2f1cb0, 0x2f2240
template <int N> KEEP __attribute__((minsize)) void callers(void** p, const Behavior::Place& place) { new (p) auto(makeShadow<0>(place)); new (p) auto(makeShadow<1>(place)); }
template void callers<0>(void**, const Behavior::Place&);
template void callers<1>(void**, const Behavior::Place&);
}

// Matched against the game (one address of each family):
// family 0x08d9af0 _ZN3per10Job_8d9af0D0Ev
// family 0x0123740 _ZN3per10Job_123740D0Ev
// family 0x0124070 _ZN3per10Job_124070D2Ev
// family 0x00c9750 _ZN3per9Job_c9750D2Ev
// family 0x012dfe0 _ZN3per10Job_12dfe0D0Ev
// family 0x00f00d0 _ZN3per9Job_f00d0D2Ev
// family 0x0131fb0 _ZN3per10Job_131fb0D2Ev
// family 0x011c330 _ZN3per10Job_11c330D2Ev
// family 0x012d710 _ZN3per10Job_12d710D0Ev
// family 0x01293d0 _ZN3per10Job_1293d0D0Ev
// family 0x013b720 _ZN3per10Job_13b720D2Ev
// family 0x00eb410 _ZN3per9Job_eb410D2Ev
// family 0x00d8940 _ZN3per9Job_d8940D2Ev
// family 0x01229c0 _ZN3per10Job_1229c0D2Ev
// family 0x00a9270 _ZN3per9Job_a9270D2Ev
// family 0x011d200 _ZN3per10Job_11d200D2Ev
// family 0x00f1d50 _ZN3per9Job_f1d50D2Ev
// family 0x00effe0 _ZN3per9Job_f00d0C2ERKN8Behavior5PlaceERKNSt3__110shared_ptrINS_4HeldILi0EEEEE
// family 0x0134da0 _ZN3per10Job_131fb0C2ERKN8Behavior5PlaceERKNSt3__110shared_ptrINS_4HeldILi4EEEEEPKc
// family 0x012c740 _ZN3per10Job_12d710C2ERKN8Behavior5PlaceE
// family 0x012fae0 _ZN3per9Job_eb410C2ERKN8Behavior5PlaceE
// family 0x00d7730 _ZN3per9Job_d8940C2ERKN8Behavior5PlaceE
// family 0x0122590 _ZN3per10Job_1229c0C2ERKN8Behavior5PlaceE
// family 0x02f1cb0 _ZN3per10makeShadowILi0EEENSt3__110shared_ptrINS_10Job_131fb0EEERKN8Behavior5PlaceE
// family 0x02f2240 _ZN3per10makeShadowILi1EEENSt3__110shared_ptrINS_10Job_131fb0EEERKN8Behavior5PlaceE
