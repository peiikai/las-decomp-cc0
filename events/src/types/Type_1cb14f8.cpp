// 0x0724dd0 _ZNK15DerivedTypeInfoI12Type_1cb14f8E9isDerivedEPK8TypeInfo
// 0x0724e60 _ZN12Type_1cb14f89checkTypeEPK8TypeInfo
// 0x0727190 _ZNK12Type_1cb14f86isTypeEPK8TypeInfo
// 0x07271a0 _ZNK12Type_1cb14f88typeInfoEv
// 0x0727200 _ZN12Type_1cb14f812registerSelfEv
// 0x07272b0 _Z6lockAsI12Type_1cb14f811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0727410 _ZNSt3__110shared_ptrI12Type_1cb14f8ED2Ev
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

struct Type_1cb14f8 : Type_1cab400 {
    Type_1cb14f8();
    TYPE_INFO(Type_1cb14f8, Type_1cab400);
    REGISTER_SELF(Type_1cb14f8, NoList)
};

Type_1cb14f8::Type_1cb14f8() {}
