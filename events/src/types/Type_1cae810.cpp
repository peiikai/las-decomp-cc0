// 0x023ea70 _ZNK12Type_1cae8106isTypeEPK8TypeInfo
// 0x023ea80 _ZNK12Type_1cae8108typeInfoEv
// 0x023eae0 _ZN12Type_1cae81012registerSelfEv
// 0x023f480 _Z6lockAsI12Type_1cae81011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x023f5e0 _ZNSt3__110shared_ptrI12Type_1cae810ED2Ev
// 0x023f640 _ZN12Type_1cae8109checkTypeEPK8TypeInfo
// 0x0244b50 _ZNK15DerivedTypeInfoI12Type_1cae810E9isDerivedEPK8TypeInfo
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

struct Type_1cae810 : Type_1cab400 {
    Type_1cae810();
    TYPE_INFO(Type_1cae810, Type_1cab400);
    REGISTER_SELF(Type_1cae810, NoList)
};

Type_1cae810::Type_1cae810() {}
