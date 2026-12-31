// 0x0651510 _ZNK12Type_1cb0cf06isTypeEPK8TypeInfo
// 0x0651690 _ZNK12Type_1cb0cf08typeInfoEv
// 0x06516b0 _ZN12Type_1cb0cf012registerSelfEv
// 0x0652050 _Z6lockAsI12Type_1cb0cf011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0652180 _ZNSt3__110shared_ptrI12Type_1cb0cf0ED2Ev
// 0x06521e0 _ZN12Type_1cb0cf014staticTypeInfoEv
// 0x0656e80 _ZNK15DerivedTypeInfoI12Type_1cb0cf0E9isDerivedEPK8TypeInfo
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

struct Type_1cb0cf0 : Type_1cab400 {
    Type_1cb0cf0();
    TYPE_INFO(Type_1cb0cf0, Type_1cab400);
    REGISTER_SELF(Type_1cb0cf0, NoList)
};

Type_1cb0cf0::Type_1cb0cf0() {}
