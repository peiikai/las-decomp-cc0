// 0x04971e0 _ZNK12Type_1cafc806isTypeEPK8TypeInfo
// 0x04971f0 _ZNK12Type_1cafc808typeInfoEv
// 0x0497250 _ZN12Type_1cafc8012registerSelfEv
// 0x0497bf0 _Z6lockAsI12Type_1cafc8011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0497d50 _ZNSt3__110shared_ptrI12Type_1cafc80ED2Ev
// 0x0497db0 _ZN12Type_1cafc809checkTypeEPK8TypeInfo
// 0x049c500 _ZNK15DerivedTypeInfoI12Type_1cafc80E9isDerivedEPK8TypeInfo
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
    REGISTER_SELF(Type_1cafc80, NoList)
};

Type_1cafc80::Type_1cafc80() {}
