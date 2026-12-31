// 0x09accf0 _ZNK12Type_1cb83d06isTypeEPK8TypeInfo
// 0x09acde0 _ZNK12Type_1cb83d08typeInfoEv
// 0x09ace40 _ZN12Type_1cb83d012registerSelfEv
// 0x09ad120 _Z6lockAsI12Type_1cb83d011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09ad9a0 _ZNK15DerivedTypeInfoI12Type_1cb83e0E9isDerivedEPK8TypeInfo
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
};

struct Type_1cb83e0 : Type_1cb83c0 {
    Type_1cb83e0() {}
    TYPE_INFO(Type_1cb83e0, Type_1cb83c0);
};

struct Type_1cb83d0 : Type_1cb83e0 {
    Type_1cb83d0();
    TYPE_INFO(Type_1cb83d0, Type_1cb83e0);
    REGISTER_SELF(Type_1cb83d0, NoList)
};

Type_1cb83d0::Type_1cb83d0() {}
