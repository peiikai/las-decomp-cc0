// 0x09a4860 _ZNK12Type_1cb83c06isTypeEPK8TypeInfo
// 0x09a4870 _ZNK12Type_1cb83c08typeInfoEv
// 0x09a48d0 _ZN12Type_1cb83c012registerSelfEv
// 0x09a5270 _Z6lockAsI12Type_1cb83c011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09a53d0 _ZNSt3__110shared_ptrI12Type_1cb83c0ED2Ev
// 0x09a5430 _ZN12Type_1cb83c09checkTypeEPK8TypeInfo
// 0x09ada30 _ZNK15DerivedTypeInfoI12Type_1cb83c0E9isDerivedEPK8TypeInfo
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

struct Type_1cb83c0 : Type_1cab400 {
    Type_1cb83c0();
    TYPE_INFO(Type_1cb83c0, Type_1cab400);
    REGISTER_SELF(Type_1cb83c0, NoList)
};

Type_1cb83c0::Type_1cb83c0() {}
