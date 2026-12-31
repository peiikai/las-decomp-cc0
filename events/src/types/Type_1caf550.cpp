// 0x03de9a0 _ZNK12Type_1caf5506isTypeEPK8TypeInfo
// 0x03deb20 _ZNK12Type_1caf5508typeInfoEv
// 0x03deb40 _ZN12Type_1caf55012registerSelfEv
// 0x03df4e0 _Z6lockAsI12Type_1caf55011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03df610 _ZNSt3__110shared_ptrI12Type_1caf550ED2Ev
// 0x03df670 _ZN12Type_1caf55014staticTypeInfoEv
// 0x03e68f0 _ZNK15DerivedTypeInfoI12Type_1caf550E9isDerivedEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab400 : Type_1cab3e8 {
    Type_1cab400() {}
    TYPE_INFO(Type_1cab400, Type_1cab3e8);
};

struct Type_1caf550 : Type_1cab400 {
    Type_1caf550();
    TYPE_INFO(Type_1caf550, Type_1cab400);
    REGISTER_SELF(Type_1caf550, NoList)
};

Type_1caf550::Type_1caf550() {}
