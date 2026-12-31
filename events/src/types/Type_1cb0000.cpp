// 0x0534880 _ZNK12Type_1cb00006isTypeEPK8TypeInfo
// 0x0534970 _ZNK12Type_1cb00008typeInfoEv
// 0x05349d0 _ZN12Type_1cb000012registerSelfEv
// 0x05359b0 _Z6lockAsI12Type_1cb000011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0536380 _ZNK15DerivedTypeInfoI12Type_1cb0010E9isDerivedEPK8TypeInfo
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

struct Type_1cafff0 : Type_1cab400 {
    Type_1cafff0();
    TYPE_INFO(Type_1cafff0, Type_1cab400);
};

struct Type_1cb0010 : Type_1cafff0 {
    Type_1cb0010() {}
    TYPE_INFO(Type_1cb0010, Type_1cafff0);
};

struct Type_1cb0000 : Type_1cb0010 {
    Type_1cb0000();
    TYPE_INFO(Type_1cb0000, Type_1cb0010);
    REGISTER_SELF(Type_1cb0000, NoList)
};

Type_1cb0000::Type_1cb0000() {}
