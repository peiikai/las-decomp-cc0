// 0x03d21a0 _ZNK12Type_1caf4c06isTypeEPK8TypeInfo
// 0x03d2320 _ZNK12Type_1caf4c08typeInfoEv
// 0x03d2340 _ZN12Type_1caf4c012registerSelfEv
// 0x03d2ce0 _Z6lockAsI12Type_1caf4c011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03d2e10 _ZNSt3__110shared_ptrI12Type_1caf4c0ED2Ev
// 0x03d2e70 _ZN12Type_1caf4c014staticTypeInfoEv
// 0x03d4cc0 _ZNK15DerivedTypeInfoI12Type_1caf4c0E9isDerivedEPK8TypeInfo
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

struct Type_1caf4c0 : Type_1cab400 {
    Type_1caf4c0();
    TYPE_INFO(Type_1caf4c0, Type_1cab400);
    REGISTER_SELF(Type_1caf4c0, NoList)
};

Type_1caf4c0::Type_1caf4c0() {}
