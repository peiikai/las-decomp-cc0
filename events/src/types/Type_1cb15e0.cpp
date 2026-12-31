// 0x075d2a0 _ZNK12Type_1cb15e06isTypeEPK8TypeInfo
// 0x075d420 _ZNK12Type_1cb15e08typeInfoEv
// 0x075d440 _ZN12Type_1cb15e012registerSelfEv
// 0x075dde0 _Z6lockAsI12Type_1cb15e011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x075df10 _ZNSt3__110shared_ptrI12Type_1cb15e0ED2Ev
// 0x075df70 _ZN12Type_1cb15e014staticTypeInfoEv
// 0x0761ca0 _ZNK15DerivedTypeInfoI12Type_1cb15e0E9isDerivedEPK8TypeInfo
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

struct Type_1cb15e0 : Type_1cab400 {
    Type_1cb15e0();
    TYPE_INFO(Type_1cb15e0, Type_1cab400);
    REGISTER_SELF(Type_1cb15e0, NoList)
};

Type_1cb15e0::Type_1cb15e0() {}
