// 0x060d0a0 _ZNK12Type_1cb08b06isTypeEPK8TypeInfo
// 0x060d220 _ZNK12Type_1cb08b08typeInfoEv
// 0x060d240 _ZN12Type_1cb08b012registerSelfEv
// 0x060dbe0 _Z6lockAsI12Type_1cb08b011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x060dd10 _ZNSt3__110shared_ptrI12Type_1cb08b0ED2Ev
// 0x060dd70 _ZN12Type_1cb08b014staticTypeInfoEv
// 0x060f9a0 _ZNK15DerivedTypeInfoI12Type_1cb08b0E9isDerivedEPK8TypeInfo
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

struct Type_1cb08b0 : Type_1cab400 {
    Type_1cb08b0();
    TYPE_INFO(Type_1cb08b0, Type_1cab400);
    REGISTER_SELF(Type_1cb08b0, NoList)
};

Type_1cb08b0::Type_1cb08b0() {}
