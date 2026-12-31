// 0x0566a80 _ZNK12Type_1cb01286isTypeEPK8TypeInfo
// 0x0566c00 _ZNK12Type_1cb01288typeInfoEv
// 0x0566c20 _ZN12Type_1cb012812registerSelfEv
// 0x05675c0 _Z6lockAsI12Type_1cb012811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05676f0 _ZNSt3__110shared_ptrI12Type_1cb0128ED2Ev
// 0x0567750 _ZN12Type_1cb012814staticTypeInfoEv
// 0x056a1b0 _ZNK15DerivedTypeInfoI12Type_1cb0128E9isDerivedEPK8TypeInfo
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

struct Type_1cb0128 : Type_1cab400 {
    Type_1cb0128();
    TYPE_INFO(Type_1cb0128, Type_1cab400);
    REGISTER_SELF(Type_1cb0128, NoList)
};

Type_1cb0128::Type_1cb0128() {}
