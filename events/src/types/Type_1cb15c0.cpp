// 0x0756410 _ZNK15DerivedTypeInfoI12Type_1cb15c0E9isDerivedEPK8TypeInfo
// 0x0756460 _ZN12Type_1cb15c014staticTypeInfoEv
// 0x075a870 _ZNK12Type_1cb15c06isTypeEPK8TypeInfo
// 0x075a9f0 _ZNK12Type_1cb15c08typeInfoEv
// 0x075aa10 _ZN12Type_1cb15c012registerSelfEv
// 0x075aac0 _Z6lockAsI12Type_1cb15c011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x075abf0 _ZNSt3__110shared_ptrI12Type_1cb15c0ED2Ev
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

struct Type_1cb15c0 : Type_1cab400 {
    Type_1cb15c0();
    TYPE_INFO(Type_1cb15c0, Type_1cab400);
    REGISTER_SELF(Type_1cb15c0, NoList)
};

Type_1cb15c0::Type_1cb15c0() {}
