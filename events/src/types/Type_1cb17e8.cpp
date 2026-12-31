// 0x079afc0 _ZNK12Type_1cb17e86isTypeEPK8TypeInfo
// 0x079b0b0 _ZNK12Type_1cb17e88typeInfoEv
// 0x079b110 _ZN12Type_1cb17e812registerSelfEv
// 0x079c840 _Z6lockAsI12Type_1cb17e811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x079c9a0 _ZNK15DerivedTypeInfoI12Type_1cb17f8E9isDerivedEPK8TypeInfo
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

struct Type_1cb17a8 : Type_1cab400 {
    Type_1cb17a8();
    TYPE_INFO(Type_1cb17a8, Type_1cab400);
};

struct Type_1cb17f8 : Type_1cb17a8 {
    Type_1cb17f8() {}
    TYPE_INFO(Type_1cb17f8, Type_1cb17a8);
};

struct Type_1cb17e8 : Type_1cb17f8 {
    Type_1cb17e8();
    TYPE_INFO(Type_1cb17e8, Type_1cb17f8);
    REGISTER_SELF(Type_1cb17e8, NoList)
};

Type_1cb17e8::Type_1cb17e8() {}
