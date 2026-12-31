// build: lto manager.cpp base_object.cpp
// Functions that make one object of a kind and hand it out as a shared pointer (lib/create.h): new T, then the shared pointer with its own count, returned as a value.
// The constructors are functions of their own; what they do with their arguments is not known here. Names are guesses.
#include "lib/behavior.h"
#include "engine/FixedString.h"
#include <functional>
#include <string.h>


#define KEEP __attribute__((used))


namespace per {
struct Guest; struct Mark;
// Every maker has a class of its own (its constructor and its shared count differ); Size is what it asks for.
template <int N, int Size> struct Made : BaseObject {
    Made(const Place& place, const void* a);
    Made(const Place& place, const void* a, const void* b);
    Made(const Place& place, const void* a, float b, float c);
    Made(const Place& place);
    Made(const Place& place, const char* name);
    Made(const Place& place, const char* name, unsigned char flag);
    Made(const Place& place, const NameRef& name, const std::shared_ptr<Mark>& mark);
    void v1() override; ~Made() override;
    char _48[Size - 0x48];
};
typedef const BaseObject::Place& Where;
NameRef nameOf(const char* text) { return {text, strlen(text)}; }
struct NameOrNone : NameRef { NameOrNone(const char* t) { text = t; length = t ? strlen(t) : 0; } };       // made in place
struct NameExact : NameRef { NameExact(const char* t) { text = t; length = strlen(t); } };
template <size_t L> NameRef nameOf(const engine::FixedString<L>& text) { return {text.mText, text.mLength}; }

template <class T, class... A> std::shared_ptr<T> made(A... arguments) { return std::shared_ptr<T>(new T(arguments...)); }

// Model and motion names of an actor
template <int N> struct Actor : BaseObject {
    Actor(Where place, const NameRef& model, const NameRef& motion);                                          // 0xf1730
    Actor(Where place, const NameRef& model, const NameRef& motion, const void* a, const void* b);            // 0xf3f20
    Actor(Where place, const NameRef& model, const NameRef& motion, const void* a, std::shared_ptr<Guest> owner);
    void v1() override; ~Actor() override;
    char _48[0x520 - 0x48];
};
std::shared_ptr<Actor<1>> makeAreaAntlion(Where place) { return std::shared_ptr<Actor<1>>(new Actor<1>(place, nameOf("Area"), nameOf("AreaAntlion"))); }                    // 0x3caa0
std::shared_ptr<Actor<2>> makeModel(Where place, const engine::FixedString<16>& name) { return std::shared_ptr<Actor<2>>(new Actor<2>(place, nameOf(name), NameRef{nullptr, 0})); }     // 0x2c6be0
std::shared_ptr<Actor<3>> makeOctorok(Where place, const engine::FixedString<32>& name) { return std::shared_ptr<Actor<3>>(new Actor<3>(place, nameOf("Octorok"), nameOf(name))); }    // 0x557f20
extern const NameRef kModel;
std::shared_ptr<Actor<4>> makeUsual(Where place, const void* a, const void* b) { return std::shared_ptr<Actor<4>>(new Actor<4>(place, kModel, NameRef{nullptr, 0}, a, b)); }    // 0x4da5e0
std::shared_ptr<Actor<5>> makeActor(Where place, const engine::FixedString<16>& name, const void* a, const void* b) { return std::shared_ptr<Actor<5>>(new Actor<5>(place, nameOf(name), NameRef{nullptr, 0}, a, b)); }     // 0x171830, 0x2243f0
std::shared_ptr<Actor<6>> makeNamed(Where place, const char* name, const void* a, const void* b) { return std::shared_ptr<Actor<6>>(new Actor<6>(place, NameOrNone(name), NameRef{nullptr, 0}, a, b)); }     // 0x2071b0

// Names that are fixed for each maker, and none for the motion.
std::shared_ptr<Actor<7>> makeCraneGameButton(Where place) { return std::shared_ptr<Actor<7>>(new Actor<7>(place, nameOf("CraneGameButton"), NameRef{nullptr, 0})); }        // 0xae87f0
std::shared_ptr<Actor<8>> makeDungeonWarpHole(Where place) { return std::shared_ptr<Actor<8>>(new Actor<8>(place, nameOf("DungeonWarpHole"), nameOf("DungeonWarpHole"))); }  // 0xb38f70
std::shared_ptr<Actor<9>> makeDanpei(Where place) { return std::shared_ptr<Actor<9>>(new Actor<9>(place, nameOf("Danpei"), NameRef{nullptr, 0})); }                          // 0xcd3280
std::shared_ptr<Actor<10>> makeFisherman(Where place) { return std::shared_ptr<Actor<10>>(new Actor<10>(place, nameOf("Fisherman"), NameRef{nullptr, 0})); }                 // 0xe1e530
std::shared_ptr<Actor<11>> makeText(Where place, const char* name) { return std::shared_ptr<Actor<11>>(new Actor<11>(place, NameExact(name), NameRef{nullptr, 0})); }           // 0xcf66d0
extern const engine::FixedString<16> cShared;
std::shared_ptr<Actor<12>> makeShared(Where place, const NameRef& motion, const void* a, const void* b) { return std::shared_ptr<Actor<12>>(new Actor<12>(place, nameOf(cShared), motion, a, b)); }     // 0xb6cb90
std::shared_ptr<Actor<13>> makeDoor(Where place, const char* motion, const void* a, const void* b) { return std::shared_ptr<Actor<13>>(new Actor<13>(place, nameOf("Door"), NameOrNone(motion), a, b)); }     // 0xc22d30

struct Layer { Layer(char v) : value(v) {} char value; int _4; };
struct Area : BaseObject {
    Area(Where place, const void* a, const void* b, bool c, const Layer& layer);                              // 0x10bf860
    void v1() override; ~Area() override;
    char _48[0x320 - 0x48];
};
std::shared_ptr<Area> makeLayered(Where place, const void* a, const void* b, char c, char layer) { return std::shared_ptr<Area>(new Area(place, a, b, c != 0, Layer(layer))); }     // 0xad0d20
std::shared_ptr<Area> makeRegion(Where place, const void* a, const void* b, char c) { return std::shared_ptr<Area>(new Area(place, a, b, c != 0, Layer(11))); }     // 0x1a0cf0

// Only here so that the makers are called, by two functions made for size, so that they stay functions.
template <int N> KEEP __attribute__((minsize)) void callers(void** p, Where place, const void* a, const void* b, const char* text, const engine::FixedString<16>& s, const engine::FixedString<32>& l, float u, float v, char flag) {
    #define CALL(x) new (p) auto(x)
    CALL(makeAreaAntlion(place)); CALL(makeModel(place, s)); CALL(makeOctorok(place, l)); CALL(makeUsual(place, a, b)); CALL(makeActor(place, s, a, b)); CALL(makeNamed(place, text, a, b)); CALL(makeRegion(place, a, b, flag));
    CALL((made<Made<1, 0x310>, Where, const void*>(place, a)));                          // 0x4c63a0
    CALL((made<Made<2, 0x320>, Where, const void*, const void*>(place, a, b)));          // 0x494580
    CALL((made<Made<3, 0x1e0>, Where, const void*, float, float>(place, a, u, v)));        // 0x260c30
}
template void callers<0>(void**, Where, const void*, const void*, const char*, const engine::FixedString<16>&, const engine::FixedString<32>&, float, float, char);
template void callers<1>(void**, Where, const void*, const void*, const char*, const engine::FixedString<16>&, const engine::FixedString<32>&, float, float, char);

struct Holder { char _0[0x10]; char mValue[1]; };
template <int N> std::shared_ptr<Made<N, 0x1e0>> makeHeld(Where place, const void* a, const Holder& b) { return std::shared_ptr<Made<N, 0x1e0>>(new Made<N, 0x1e0>(place, a, b.mValue)); }     // 0xbc0a30, 0xc4fe50
std::shared_ptr<Made<6, 0x2f0>> makeEaglesTower(Where place) { return std::shared_ptr<Made<6, 0x2f0>>(new Made<6, 0x2f0>(place, "ObjEaglesTower")); }               // 0xb0a800
std::shared_ptr<Made<7, 0x2f0>> makeFaceShrineGate(Where place) { return std::shared_ptr<Made<7, 0x2f0>>(new Made<7, 0x2f0>(place, "ObjFaceShrineGate")); }         // 0xb0d610
std::shared_ptr<Made<8, 0x350>> makeWorkbench(Where place, unsigned char flag) { return std::shared_ptr<Made<8, 0x350>>(new Made<8, 0x350>(place, "ObjWorkbench", flag)); }   // 0xc80290
std::shared_ptr<Made<9, 0x350>> makeCaveRock(Where place, unsigned char flag) { return std::shared_ptr<Made<9, 0x350>>(new Made<9, 0x350>(place, "ObjCaveRock", flag)); }     // 0xc84200
struct Owner;
struct Prompt : BaseObject {                                 // constructor 0x11cdf0
    Prompt(Where place, const NameRef& name, std::function<void(Owner*)> onEnd, int frames);
    void v1() override; ~Prompt() override;
    char _48[0x150 - 0x48];
};
void answer(Owner* owner);
std::shared_ptr<Prompt> makeLinkPrompt(Where place, Owner* const& owner) { return std::shared_ptr<Prompt>(new Prompt(place, nameOf("Link"), [owner](Owner*) { answer(owner); }, 100)); }     // 0xd4b2f0


template <int N> KEEP __attribute__((minsize)) void moreCallers(void** p, Where place, const void* a, const void* b, const char* text, const NameRef& name, const Holder& h, char flag, unsigned char u, const std::shared_ptr<Guest>& guest, Owner* const& owner) {
    CALL(makeCraneGameButton(place)); CALL(makeDungeonWarpHole(place)); CALL(makeDanpei(place)); CALL(makeFisherman(place)); CALL(makeText(place, text)); CALL(makeShared(place, name, a, b));
    CALL(makeDoor(place, text, a, b)); CALL(makeLayered(place, a, b, flag, flag)); CALL(makeHeld<5>(place, a, h)); CALL(makeEaglesTower(place)); CALL(makeFaceShrineGate(place));
    CALL(makeWorkbench(place, u)); CALL(makeCaveRock(place, u));
    CALL(makeLinkPrompt(place, owner));
    CALL((made<Made<4, 0x310>, Where>(place)));                                              // 0xa63070
    CALL((made<Made<12, 0x350>, Where, const char*, unsigned char>(place, text, u)));        // 0xc84700
}
template void moreCallers<0>(void**, Where, const void*, const void*, const char*, const NameRef&, const Holder&, char, unsigned char, const std::shared_ptr<Guest>&, Owner* const&);
template void moreCallers<1>(void**, Where, const void*, const void*, const char*, const NameRef&, const Holder&, char, unsigned char, const std::shared_ptr<Guest>&, Owner* const&);
}

// Matched against the game (one address of each family):
// family 0x003caa0 _ZN3per15makeAreaAntlionERKN10BaseObject5PlaceE
// family 0x02c6be0 _ZN3per9makeModelERKN10BaseObject5PlaceERKN6engine11FixedStringILm16EEE
// family 0x0557f20 _ZN3per11makeOctorokERKN10BaseObject5PlaceERKN6engine11FixedStringILm32EEE
// family 0x04da5e0 _ZN3per9makeUsualERKN10BaseObject5PlaceEPKvS5_
// family 0x0171830 _ZN3per9makeActorERKN10BaseObject5PlaceERKN6engine11FixedStringILm16EEEPKvSA_
// family 0x04c63a0 _ZN3per4madeINS_4MadeILi1ELi784EEEJRKN10BaseObject5PlaceEPKvEEENSt3__110shared_ptrIT_EEDpT0_
// family 0x0494580 _ZN3per4madeINS_4MadeILi2ELi800EEEJRKN10BaseObject5PlaceEPKvS8_EEENSt3__110shared_ptrIT_EEDpT0_
// family 0x0260c30 _ZN3per4madeINS_4MadeILi3ELi480EEEJRKN10BaseObject5PlaceEPKvffEEENSt3__110shared_ptrIT_EEDpT0_
// family 0x01a0cf0 _ZN3per10makeRegionERKN10BaseObject5PlaceEPKvS5_c
// family 0x02071b0 _ZN3per9makeNamedERKN10BaseObject5PlaceEPKcPKvS7_
// family 0x0ae87f0 _ZN3per19makeCraneGameButtonERKN10BaseObject5PlaceE
// family 0x0b38f70 _ZN3per19makeDungeonWarpHoleERKN10BaseObject5PlaceE
// family 0x0cd3280 _ZN3per10makeDanpeiERKN10BaseObject5PlaceE
// family 0x0e1e530 _ZN3per13makeFishermanERKN10BaseObject5PlaceE
// family 0x0b6cb90 _ZN3per10makeSharedERKN10BaseObject5PlaceERK7NameRefPKvS8_
// family 0x0c22d30 _ZN3per8makeDoorERKN10BaseObject5PlaceEPKcPKvS7_
// family 0x0ad0d20 _ZN3per11makeLayeredERKN10BaseObject5PlaceEPKvS5_cc
// family 0x0bc0a30 _ZN3per8makeHeldILi5EEENSt3__110shared_ptrINS_4MadeIXT_ELi480EEEEERKN10BaseObject5PlaceEPKvRKNS_6HolderE
// family 0x0b0a800 _ZN3per15makeEaglesTowerERKN10BaseObject5PlaceE
// family 0x0b0d610 _ZN3per18makeFaceShrineGateERKN10BaseObject5PlaceE
// family 0x0c80290 _ZN3per13makeWorkbenchERKN10BaseObject5PlaceEh
// family 0x0c84200 _ZN3per12makeCaveRockERKN10BaseObject5PlaceEh
// family 0x0a63070 _ZN3per4madeINS_4MadeILi4ELi784EEEJRKN10BaseObject5PlaceEEEENSt3__110shared_ptrIT_EEDpT0_
// family 0x0c84700 _ZN3per4madeINS_4MadeILi12ELi848EEEJRKN10BaseObject5PlaceEPKchEEENSt3__110shared_ptrIT_EEDpT0_
// family 0x0cf66d0 _ZN3per8makeTextERKN10BaseObject5PlaceEPKc
// family 0x0d4b2f0 _ZN3per14makeLinkPromptERKN10BaseObject5PlaceERKPNS_5OwnerE
