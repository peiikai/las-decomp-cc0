// 0x055c480 _ZNK12Type_1cb00f86isTypeEPK8TypeInfo
// 0x055c600 _ZNK12Type_1cb00f88typeInfoEv
// 0x055c620 _ZN12Type_1cb00f812registerSelfEv
// 0x055cfc0 _Z6lockAsI12Type_1cb00f811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x055d0f0 _ZNSt3__110shared_ptrI12Type_1cb00f8ED2Ev
// 0x055d150 _ZN12Type_1cb00f814staticTypeInfoEv
// 0x055e7d0 _ZNK15DerivedTypeInfoI12Type_1cb00f8E9isDerivedEPK8TypeInfo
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

struct Type_1cb00f8 : Type_1cab400 {
    Type_1cb00f8();
    TYPE_INFO(Type_1cb00f8, Type_1cab400);
    REGISTER_SELF(Type_1cb00f8, NoList)
};

Type_1cb00f8::Type_1cb00f8() {}
