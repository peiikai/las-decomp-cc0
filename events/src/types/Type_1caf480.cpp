// 0x03b8f80 _ZNK12Type_1caf4806isTypeEPK8TypeInfo
// 0x03b9100 _ZNK12Type_1caf4808typeInfoEv
// 0x03b9120 _ZN12Type_1caf48012registerSelfEv
// 0x03b9ac0 _Z6lockAsI12Type_1caf48011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03b9bf0 _ZNSt3__110shared_ptrI12Type_1caf480ED2Ev
// 0x03b9c50 _ZN12Type_1caf48014staticTypeInfoEv
// 0x03c1390 _ZNK15DerivedTypeInfoI12Type_1caf480E9isDerivedEPK8TypeInfo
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

struct Type_1caf480 : Type_1cab400 {
    Type_1caf480();
    TYPE_INFO(Type_1caf480, Type_1cab400);
    REGISTER_SELF(Type_1caf480, NoList)
};

Type_1caf480::Type_1caf480() {}
