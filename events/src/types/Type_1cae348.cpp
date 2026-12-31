// 0x01b4e10 _ZNK15DerivedTypeInfoI12Type_1cae348E9isDerivedEPK8TypeInfo
// 0x01b4e60 _ZN12Type_1cae34814staticTypeInfoEv
// 0x01b8a60 _ZNK12Type_1cae3486isTypeEPK8TypeInfo
// 0x01b8be0 _ZNK12Type_1cae3488typeInfoEv
// 0x01b8c00 _ZN12Type_1cae34812registerSelfEv
// 0x01b8cb0 _Z6lockAsI12Type_1cae34811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01b8de0 _ZNSt3__110shared_ptrI12Type_1cae348ED2Ev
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

struct Type_1cae348 : Type_1cab400 {
    Type_1cae348();
    TYPE_INFO(Type_1cae348, Type_1cab400);
    REGISTER_SELF(Type_1cae348, NoList)
};

Type_1cae348::Type_1cae348() {}
