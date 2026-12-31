// 0x0500140 _ZNK15DerivedTypeInfoI12Type_1cafe80E9isDerivedEPK8TypeInfo
// 0x0500190 _ZN12Type_1cafe8014staticTypeInfoEv
// 0x0504c90 _ZNK12Type_1cafe806isTypeEPK8TypeInfo
// 0x0504e10 _ZNK12Type_1cafe808typeInfoEv
// 0x0504e30 _ZN12Type_1cafe8012registerSelfEv
// 0x0504ee0 _Z6lockAsI12Type_1cafe8011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0505010 _ZNSt3__110shared_ptrI12Type_1cafe80ED2Ev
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

struct Type_1cafe80 : Type_1cab400 {
    Type_1cafe80();
    TYPE_INFO(Type_1cafe80, Type_1cab400);
    REGISTER_SELF(Type_1cafe80, NoList)
};

Type_1cafe80::Type_1cafe80() {}
