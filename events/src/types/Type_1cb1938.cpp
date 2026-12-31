// 0x07b1f90 _ZNK12Type_1cb19386isTypeEPK8TypeInfo
// 0x07b2080 _ZNK12Type_1cb19388typeInfoEv
// 0x07b20e0 _ZN12Type_1cb193812registerSelfEv
// 0x07b2740 _Z6lockAsI12Type_1cb193811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x07b2d30 _ZNK15DerivedTypeInfoI12Type_1cb1948E9isDerivedEPK8TypeInfo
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

struct Type_1cb1928 : Type_1cab400 {
    Type_1cb1928();
    TYPE_INFO(Type_1cb1928, Type_1cab400);
};

struct Type_1cb1948 : Type_1cb1928 {
    Type_1cb1948() {}
    TYPE_INFO(Type_1cb1948, Type_1cb1928);
};

struct Type_1cb1938 : Type_1cb1948 {
    Type_1cb1938();
    TYPE_INFO(Type_1cb1938, Type_1cb1948);
    REGISTER_SELF(Type_1cb1938, NoList)
};

Type_1cb1938::Type_1cb1938() {}
