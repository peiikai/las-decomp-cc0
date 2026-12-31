// build: lto area.cpp shape.cpp manager.cpp base_object.cpp
// flags: -g
// Functions that make an area of the level (lib/area.h) and hand it out as a shared pointer, as in makers.cpp, but with the constructor of the area inlined.
// Names are guesses.
#include "lib/area.h"

#define KEEP __attribute__((used))

namespace per {
typedef const std::weak_ptr<Seen>& Owner;
typedef Area<Sphere> Ball; typedef Area<Capsule> Pill; typedef Area<Box> Block;

std::shared_ptr<Block> makeBox(Where place, Owner owner, const Lanes& half, char on) { return std::shared_ptr<Block>(new Block(place, owner, half, on != 0, Layer(11))); }                    // 0x5cb30
std::shared_ptr<Block> makeBoxIn(Where place, Owner owner, const Lanes& half, char on, char layer) { return std::shared_ptr<Block>(new Block(place, owner, half, on != 0, Layer(layer))); }  // 0x61c80
std::shared_ptr<Block> makeBoxAt(Where place, Owner owner, const Shape& like, const Transform& at, char on) { return std::shared_ptr<Block>(new Block(place, owner, like, at, on != 0, Layer(11))); }    // 0x7c750
std::shared_ptr<Block> makeBoxAtIn(Where place, Owner owner, const Shape& like, const Transform& at, char on, char layer) { return std::shared_ptr<Block>(new Block(place, owner, like, at, on != 0, Layer(layer))); }    // 0xa20d50
std::shared_ptr<Block> makeBoxLike(Where place, Owner owner, const Shape& like, char on) { return std::shared_ptr<Block>(new Block(place, owner, like, on != 0, Layer(11))); }               // 0x39c560, 0xb54a10
std::shared_ptr<Pill> makeCapsule(Where place, Owner owner, float height, char on) { return std::shared_ptr<Pill>(new Pill(place, owner, 0.5f, height, on != 0, Layer(11))); }               // 0x2ec1f0
std::shared_ptr<Pill> makeCapsuleIn(Where place, Owner owner, const Shape& like, char on, char layer) { return std::shared_ptr<Pill>(new Pill(place, owner, like, on != 0, Layer(layer))); }   // 0x32c810
std::shared_ptr<Pill> makeCapsuleAt(Where place, Owner owner, const Shape& like, const Transform& at, char on) { return std::shared_ptr<Pill>(new Pill(place, owner, like, at, on != 0, Layer(11))); }   // 0xb4a470
std::shared_ptr<Pill> makeCapsuleAtIn(Where place, Owner owner, const Shape& like, const Transform& at, char on, char layer) { return std::shared_ptr<Pill>(new Pill(place, owner, like, at, on != 0, Layer(layer))); }   // 0xc98690
std::shared_ptr<Ball> makeSphere(Where place, Owner owner, float radius, char on) { return std::shared_ptr<Ball>(new Ball(place, owner, radius, on != 0, Layer(11))); }                      // 0x1444b0, 0xd4e380
std::shared_ptr<Ball> makeSphereIn(Where place, Owner owner, float radius, char on, char layer) { return std::shared_ptr<Ball>(new Ball(place, owner, radius, on != 0, Layer(layer))); }     // 0x6ca70

template <int N> KEEP __attribute__((minsize)) void callers(void** p, Where place, Owner owner, const Lanes& half, const Shape& like, const Transform& at, float size, char on, char layer) {
#define CALL(x) new (p) auto(x)
    CALL(makeBox(place, owner, half, on)); CALL(makeBoxIn(place, owner, half, on, layer)); CALL(makeBoxAt(place, owner, like, at, on)); CALL(makeBoxAtIn(place, owner, like, at, on, layer)); CALL(makeBoxLike(place, owner, like, on));
    CALL(makeCapsule(place, owner, size, on)); CALL(makeCapsuleIn(place, owner, like, on, layer)); CALL(makeCapsuleAt(place, owner, like, at, on)); CALL(makeCapsuleAtIn(place, owner, like, at, on, layer));
    CALL(makeSphere(place, owner, size, on)); CALL(makeSphereIn(place, owner, size, on, layer));
}
template void callers<0>(void**, Where, Owner, const Lanes&, const Shape&, const Transform&, float, char, char);
template void callers<1>(void**, Where, Owner, const Lanes&, const Shape&, const Transform&, float, char, char);
}

// Matched against the game (one address of each family):
// family 0x02ec1f0 _ZN3per11makeCapsuleERKN10BaseObject5PlaceERKNSt3__18weak_ptrINS_4SeenEEEfc
// family 0x039c560 _ZN3per11makeBoxLikeERKN10BaseObject5PlaceERKNSt3__18weak_ptrINS_4SeenEEERKNS_5ShapeEc
// family 0x032c810 _ZN3per13makeCapsuleInERKN10BaseObject5PlaceERKNSt3__18weak_ptrINS_4SeenEEERKNS_5ShapeEcc
// family 0x0b4a470 _ZN3per13makeCapsuleAtERKN10BaseObject5PlaceERKNSt3__18weak_ptrINS_4SeenEEERKNS_5ShapeERKNS_9TransformEc
// family 0x0c98690 _ZN3per15makeCapsuleAtInERKN10BaseObject5PlaceERKNSt3__18weak_ptrINS_4SeenEEERKNS_5ShapeERKNS_9TransformEcc
// family 0x01444b0 _ZN3per10makeSphereERKN10BaseObject5PlaceERKNSt3__18weak_ptrINS_4SeenEEEfc
// family 0x006ca70 _ZN3per12makeSphereInERKN10BaseObject5PlaceERKNSt3__18weak_ptrINS_4SeenEEEfcc
// family 0x007c750 _ZN3per9makeBoxAtERKN10BaseObject5PlaceERKNSt3__18weak_ptrINS_4SeenEEERKNS_5ShapeERKNS_9TransformEc
// family 0x0a20d50 _ZN3per11makeBoxAtInERKN10BaseObject5PlaceERKNSt3__18weak_ptrINS_4SeenEEERKNS_5ShapeERKNS_9TransformEcc
// family 0x005cb30 _ZN3per7makeBoxERKN10BaseObject5PlaceERKNSt3__18weak_ptrINS_4SeenEEERK13__Float32x4_tc
// family 0x0061c80 _ZN3per9makeBoxInERKN10BaseObject5PlaceERKNSt3__18weak_ptrINS_4SeenEEERK13__Float32x4_tcc
