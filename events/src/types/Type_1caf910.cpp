// 0x043fbd0 _ZNK12Type_1caf9106isTypeEPK8TypeInfo
// 0x043fd50 _ZNK12Type_1caf9108typeInfoEv
// 0x043fd70 _ZN12Type_1caf91012registerSelfEv
// 0x0440710 _Z6lockAsI12Type_1caf91011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0440840 _ZNSt3__110shared_ptrI12Type_1caf910ED2Ev
// 0x04408a0 _ZN12Type_1caf91014staticTypeInfoEv
// 0x0442c20 _ZNK15DerivedTypeInfoI12Type_1caf910E9isDerivedEPK8TypeInfo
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

struct Type_1caf910 : Type_1cab400 {
    Type_1caf910();
    TYPE_INFO(Type_1caf910, Type_1cab400);
    REGISTER_SELF(Type_1caf910, NoList)
};

Type_1caf910::Type_1caf910() {}
