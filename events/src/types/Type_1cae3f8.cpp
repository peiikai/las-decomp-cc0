// 0x01d66c0 _ZNK12Type_1cae3f86isTypeEPK8TypeInfo
// 0x01d67b0 _ZNK12Type_1cae3f88typeInfoEv
// 0x01d6810 _ZN12Type_1cae3f812registerSelfEv
// 0x01d7080 _Z6lockAsI12Type_1cae3f811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01d7a10 _ZNK15DerivedTypeInfoI12Type_1cae408E9isDerivedEPK8TypeInfo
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

struct Type_1cae3e8 : Type_1cab400 {
    Type_1cae3e8();
    TYPE_INFO(Type_1cae3e8, Type_1cab400);
};

struct Type_1cae408 : Type_1cae3e8 {
    Type_1cae408() {}
    TYPE_INFO(Type_1cae408, Type_1cae3e8);
};

struct Type_1cae3f8 : Type_1cae408 {
    Type_1cae3f8();
    TYPE_INFO(Type_1cae3f8, Type_1cae408);
    REGISTER_SELF(Type_1cae3f8, NoList)
};

Type_1cae3f8::Type_1cae3f8() {}
