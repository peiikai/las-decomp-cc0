// 0x0723650 _ZNK12Type_1cb14d86isTypeEPK8TypeInfo
// 0x0723740 _ZNK12Type_1cb14d88typeInfoEv
// 0x07237a0 _ZN12Type_1cb14d812registerSelfEv
// 0x07244d0 _Z6lockAsI12Type_1cb14d811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0724d40 _ZNK15DerivedTypeInfoI12Type_1cb14e8E9isDerivedEPK8TypeInfo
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

struct Type_1cb14f8 : Type_1cab400 {
    Type_1cb14f8();
    TYPE_INFO(Type_1cb14f8, Type_1cab400);
};

struct Type_1cb14e8 : Type_1cb14f8 {
    Type_1cb14e8() {}
    TYPE_INFO(Type_1cb14e8, Type_1cb14f8);
};

struct Type_1cb14d8 : Type_1cb14e8 {
    Type_1cb14d8();
    TYPE_INFO(Type_1cb14d8, Type_1cb14e8);
    REGISTER_SELF(Type_1cb14d8, NoList)
};

Type_1cb14d8::Type_1cb14d8() {}
