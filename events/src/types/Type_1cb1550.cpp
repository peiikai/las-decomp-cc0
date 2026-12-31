// 0x072a440 _ZNK12Type_1cb15506isTypeEPK8TypeInfo
// 0x072a450 _ZNK12Type_1cb15508typeInfoEv
// 0x072a4b0 _ZN12Type_1cb155012registerSelfEv
// 0x072ae50 _Z6lockAsI12Type_1cb155011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x072afb0 _ZNSt3__110shared_ptrI12Type_1cb1550ED2Ev
// 0x072b010 _ZN12Type_1cb15509checkTypeEPK8TypeInfo
// 0x0733ff0 _ZNK15DerivedTypeInfoI12Type_1cb1550E9isDerivedEPK8TypeInfo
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

struct Type_1cb1550 : Type_1cab400 {
    Type_1cb1550();
    TYPE_INFO(Type_1cb1550, Type_1cab400);
    REGISTER_SELF(Type_1cb1550, NoList)
};

Type_1cb1550::Type_1cb1550() {}
