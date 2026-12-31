// 0x04afe90 _ZNK12Type_1cafd406isTypeEPK8TypeInfo
// 0x04b0010 _ZNK12Type_1cafd408typeInfoEv
// 0x04b0030 _ZN12Type_1cafd4012registerSelfEv
// 0x04b09d0 _Z6lockAsI12Type_1cafd4011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x04b0b00 _ZNSt3__110shared_ptrI12Type_1cafd40ED2Ev
// 0x04b0b60 _ZN12Type_1cafd4014staticTypeInfoEv
// 0x04bab20 _ZNK15DerivedTypeInfoI12Type_1cafd40E9isDerivedEPK8TypeInfo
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

struct Type_1cafd40 : Type_1cab400 {
    Type_1cafd40();
    TYPE_INFO(Type_1cafd40, Type_1cab400);
    REGISTER_SELF(Type_1cafd40, NoList)
};

Type_1cafd40::Type_1cafd40() {}
