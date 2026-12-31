// 0x0690d90 _ZNK15DerivedTypeInfoI12Type_1cb0e20E9isDerivedEPK8TypeInfo
// 0x0690de0 _ZN12Type_1cb0e2014staticTypeInfoEv
// 0x06978d0 _ZNK12Type_1cb0e206isTypeEPK8TypeInfo
// 0x0697a50 _ZNK12Type_1cb0e208typeInfoEv
// 0x0697a70 _ZN12Type_1cb0e2012registerSelfEv
// 0x0697b20 _Z6lockAsI12Type_1cb0e2011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0697c50 _ZNSt3__110shared_ptrI12Type_1cb0e20ED2Ev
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

struct Type_1cb0e20 : Type_1cab400 {
    Type_1cb0e20();
    TYPE_INFO(Type_1cb0e20, Type_1cab400);
    REGISTER_SELF(Type_1cb0e20, NoList)
};

Type_1cb0e20::Type_1cb0e20() {}
