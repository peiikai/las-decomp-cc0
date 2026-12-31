// 0x0701410 _ZNK12Type_1cb12a06isTypeEPK8TypeInfo
// 0x0701500 _ZNK12Type_1cb12a08typeInfoEv
// 0x0701560 _ZN12Type_1cb12a012registerSelfEv
// 0x0702300 _Z6lockAsI12Type_1cb12a011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0703270 _ZNK15DerivedTypeInfoI12Type_1cb12b0E9isDerivedEPK8TypeInfo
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

struct Type_1cb12c0 : Type_1cab400 {
    Type_1cb12c0();
    TYPE_INFO(Type_1cb12c0, Type_1cab400);
};

struct Type_1cb12b0 : Type_1cb12c0 {
    Type_1cb12b0() {}
    TYPE_INFO(Type_1cb12b0, Type_1cb12c0);
};

struct Type_1cb12a0 : Type_1cb12b0 {
    Type_1cb12a0();
    TYPE_INFO(Type_1cb12a0, Type_1cb12b0);
    REGISTER_SELF(Type_1cb12a0, NoList)
};

Type_1cb12a0::Type_1cb12a0() {}
