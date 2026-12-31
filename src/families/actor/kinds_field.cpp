// build: lto
// The type check of a class with one class between it and FieldKind, in classes that ran: all five type objects are set up in one
// function (0x370d0 of kinds.cpp is the same check in classes that did not run). Names are guesses.
#include "actor/TypeInfo.h"

struct ObjectKind { ROOT_TYPE(ObjectKind) };                                    // 0x1cab338
struct NodeKind : ObjectKind { DERIVED_BASE_TYPE(NodeKind, ObjectKind) };       // 0x1cab3c8
struct FieldKind : NodeKind { DERIVED_BASE_TYPE(FieldKind, NodeKind) };         // 0x1cab3e8

namespace per {
struct Prop : FieldKind { DERIVED_BASE_TYPE(Prop, FieldKind) };
struct Fixture : Prop { DERIVED_TYPE(Fixture, Prop) };
}
// family 0x0034de0 _ZNK3per7Fixture8isKindOfEPK8TypeInfo
__attribute__((used)) ObjectKind* make() { return new per::Fixture; }
// The copies 0x97ae60 and 0x9b1040 are the same below 0x1cab3f8 and 0x1cab328; the tools give one set of addresses to a family, so they are not counted.
