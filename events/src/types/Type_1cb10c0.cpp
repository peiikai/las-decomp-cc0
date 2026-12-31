// 0x06d6170 _ZNK15DerivedTypeInfoI12Type_1cb10c0E9isDerivedEPK8TypeInfo
// 0x06d61c0 _ZN12Type_1cb10c014staticTypeInfoEv
// 0x06e2620 _ZNK12Type_1cb10c06isTypeEPK8TypeInfo
// 0x06e27a0 _ZNK12Type_1cb10c08typeInfoEv
// 0x06e27c0 _ZN12Type_1cb10c012registerSelfEv
// 0x06e2a90 _Z6lockAsI12Type_1cb10c011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06e2bc0 _ZNSt3__110shared_ptrI12Type_1cb10c0ED2Ev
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

struct Type_1cb10c0 : Type_1cab400 {
    Type_1cb10c0();
    TYPE_INFO(Type_1cb10c0, Type_1cab400);
    REGISTER_SELF(Type_1cb10c0, NoList)
};

Type_1cb10c0::Type_1cb10c0() {}
