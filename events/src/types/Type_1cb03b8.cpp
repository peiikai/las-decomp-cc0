// 0x05c03e0 _ZNK12Type_1cb03b86isTypeEPK8TypeInfo
// 0x05c0560 _ZNK12Type_1cb03b88typeInfoEv
// 0x05c0580 _ZN12Type_1cb03b812registerSelfEv
// 0x05c0f20 _Z6lockAsI12Type_1cb03b811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05c1050 _ZNSt3__110shared_ptrI12Type_1cb03b8ED2Ev
// 0x05c10b0 _ZN12Type_1cb03b814staticTypeInfoEv
// 0x05c4420 _ZNK15DerivedTypeInfoI12Type_1cb03b8E9isDerivedEPK8TypeInfo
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

struct Type_1cb03b8 : Type_1cab400 {
    Type_1cb03b8();
    TYPE_INFO(Type_1cb03b8, Type_1cab400);
    REGISTER_SELF(Type_1cb03b8, NoList)
};

Type_1cb03b8::Type_1cb03b8() {}
