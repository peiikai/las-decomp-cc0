// 0x05b7610 _ZNK12Type_1cb03486isTypeEPK8TypeInfo
// 0x05b7700 _ZNK12Type_1cb03488typeInfoEv
// 0x05b7760 _ZN12Type_1cb034812registerSelfEv
// 0x05b8090 _Z6lockAsI12Type_1cb034811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05b8d40 _ZNK15DerivedTypeInfoI12Type_1cb0358E9isDerivedEPK8TypeInfo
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

struct Type_1cb0320 : Type_1cab400 {
    Type_1cb0320();
    TYPE_INFO(Type_1cb0320, Type_1cab400);
};

struct Type_1cb0358 : Type_1cb0320 {
    Type_1cb0358() {}
    TYPE_INFO(Type_1cb0358, Type_1cb0320);
};

struct Type_1cb0348 : Type_1cb0358 {
    Type_1cb0348();
    TYPE_INFO(Type_1cb0348, Type_1cb0358);
    REGISTER_SELF(Type_1cb0348, NoList)
};

Type_1cb0348::Type_1cb0348() {}
