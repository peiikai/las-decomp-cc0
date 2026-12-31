// 0x05ce8b0 _ZNK12Type_1cb07186isTypeEPK8TypeInfo
// 0x05cea30 _ZNK12Type_1cb07188typeInfoEv
// 0x05cea50 _ZN12Type_1cb071812registerSelfEv
// 0x05cf3f0 _Z6lockAsI12Type_1cb071811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05cf520 _ZNSt3__110shared_ptrI12Type_1cb0718ED2Ev
// 0x05cf580 _ZN12Type_1cb071814staticTypeInfoEv
// 0x05d2790 _ZNK15DerivedTypeInfoI12Type_1cb0718E9isDerivedEPK8TypeInfo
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

struct Type_1cb0718 : Type_1cab400 {
    Type_1cb0718();
    TYPE_INFO(Type_1cb0718, Type_1cab400);
    REGISTER_SELF(Type_1cb0718, NoList)
};

Type_1cb0718::Type_1cb0718() {}
