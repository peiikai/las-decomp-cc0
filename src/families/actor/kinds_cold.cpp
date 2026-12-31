// build: lto
// The type check of a class with one class between it and FieldKind, in classes that did not run: as 0x370d0 of kinds.cpp, but the
// class between them has a type() that is a function of its own as well. Names are guesses.
#include "actor/TypeInfo.h"

struct ObjectKind { ROOT_TYPE(ObjectKind) };                                    // 0x1cab338
struct NodeKind : ObjectKind { DERIVED_BASE_TYPE(NodeKind, ObjectKind) };       // 0x1cab3c8
struct FieldKind : NodeKind { DERIVED_BASE_TYPE(FieldKind, NodeKind) };         // 0x1cab3e8

namespace per {
struct Shelf : FieldKind { DERIVED_BASE_TYPE(Shelf, FieldKind) };
struct ColdShelf : Shelf { DERIVED_TYPE(ColdShelf, Shelf) };
}
// family 0x0ac5f20 _ZN3per9ColdShelf5checkEPK8TypeInfo
__attribute__((used)) bool isShelf(const TypeInfo* t) { return per::ColdShelf::check(t); }
__attribute__((used)) ObjectKind* make(int n) { if (n) return new per::ColdShelf; return new per::Shelf; }
