// 0x063a6c0 _ZNK15DerivedTypeInfoI12Type_1cb0ae8E9isDerivedEPK8TypeInfo
// 0x063a710 _ZN12Type_1cb0ae814staticTypeInfoEv
// 0x06421d0 _ZNK12Type_1cb0ae86isTypeEPK8TypeInfo
// 0x0642350 _ZNK12Type_1cb0ae88typeInfoEv
// 0x0642370 _ZN12Type_1cb0ae812registerSelfEv
// 0x0642420 _Z6lockAsI12Type_1cb0ae811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0642550 _ZNSt3__110shared_ptrI12Type_1cb0ae8ED2Ev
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

struct Type_1cb0ae8 : Type_1cab400 {
    Type_1cb0ae8();
    TYPE_INFO(Type_1cb0ae8, Type_1cab400);
    REGISTER_SELF(Type_1cb0ae8, NoList)
};

Type_1cb0ae8::Type_1cb0ae8() {}
