// 0x049b8a0 _ZNK12Type_1cafc906isTypeEPK8TypeInfo
// 0x049b990 _ZNK12Type_1cafc908typeInfoEv
// 0x049b9f0 _ZN12Type_1cafc9012registerSelfEv
// 0x049bec0 _Z6lockAsI12Type_1cafc9011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x049c470 _ZNK15DerivedTypeInfoI12Type_1cafca0E9isDerivedEPK8TypeInfo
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

struct Type_1cafc80 : Type_1cab400 {
    Type_1cafc80();
    TYPE_INFO(Type_1cafc80, Type_1cab400);
};

struct Type_1cafca0 : Type_1cafc80 {
    Type_1cafca0() {}
    TYPE_INFO(Type_1cafca0, Type_1cafc80);
};

struct Type_1cafc90 : Type_1cafca0 {
    Type_1cafc90();
    TYPE_INFO(Type_1cafc90, Type_1cafca0);
    REGISTER_SELF(Type_1cafc90, NoList)
};

Type_1cafc90::Type_1cafc90() {}
