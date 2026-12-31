// The type checks of the classes, one copy for every class. The comments give the type object of each class.
// build: lto
#include "actor/TypeInfo.h"

struct ObjectKind { ROOT_TYPE(ObjectKind) };                                    // 0x1cab338
struct NodeKind : ObjectKind { DERIVED_BASE_TYPE(NodeKind, ObjectKind) };            // 0x1cab3c8: Node of Factory.h, Entity of lib/actor.h
struct FieldKind : NodeKind { DERIVED_BASE_TYPE(FieldKind, NodeKind) };              // 0x1cab3e8: FieldEntity of lib/actor.h
struct ActorKind : FieldKind { DERIVED_BASE_TYPE(ActorKind, FieldKind) };            // 0x1cab400
struct PairKind : FieldKind { DERIVED_BASE_TYPE(PairKind, FieldKind) };              // 0x1cab688, two classes; name a guess
struct PartKind : ObjectKind { DERIVED_BASE_TYPE(PartKind, ObjectKind) };            // 0x1cab328

namespace per {
// Classes that were used while the profile was recorded.
struct Field : FieldKind { DERIVED_TYPE(Field, FieldKind) };
struct Actor : ActorKind { DERIVED_TYPE(Actor, ActorKind) };
struct Pair : PairKind { DERIVED_TYPE(Pair, PairKind) };
struct Part : PartKind { DERIVED_TYPE(Part, PartKind) };
// Classes that were not: their type() is not worth inlining.
struct Middle : FieldKind { DERIVED_BASE_TYPE(Middle, FieldKind) };             // ActorKind for 75 of the 98 copies, else one of nine others
struct ColdActor : Middle { DERIVED_TYPE(ColdActor, Middle) };
struct ColdBase : ActorKind { DERIVED_BASE_TYPE(ColdBase, ActorKind) };
struct ColdDerived : ColdBase { DERIVED_TYPE(ColdDerived, ColdBase) };
// Their own subclasses: the check of a class with a subclass stays a function.
struct ActorSub : Actor { DERIVED_TYPE(ActorSub, Actor) };
struct PairSub : Pair { DERIVED_TYPE(PairSub, Pair) };
struct ColdSub : ColdDerived { DERIVED_TYPE(ColdSub, ColdDerived) };
}

// family 0x0064e20 _ZNK3per5Field8isKindOfEPK8TypeInfo
// family 0x017df30 _ZN3per5Actor5checkEPK8TypeInfo
// family 0x0090780 _ZN3per4Pair5checkEPK8TypeInfo
// family 0x003e1f0 _ZNK3per4Part8isKindOfEPK8TypeInfo
// family 0x00370d0 _ZNK3per9ColdActor8isKindOfEPK8TypeInfo
// family 0x0162280 _ZN3per11ColdDerived5checkEPK8TypeInfo
// Somebody who makes each class.
__attribute__((used)) ObjectKind* make(int kind) {
    switch (kind) {
    case 0: return new per::Field;
    case 1: return new per::Actor;
    case 2: return new per::ActorSub;
    case 3: return new per::Part;
    case 4: return new per::ColdActor;
    case 5: return new per::ColdDerived;
    case 6: return new per::ColdSub;
    case 7: return new per::Pair;
    case 8: return new per::PairSub;
    }
    return nullptr;
}
