// 0x04e4470 _ZNK12Type_1cafe206isTypeEPK8TypeInfo
// 0x04e45f0 _ZNK12Type_1cafe208typeInfoEv
// 0x04e4610 _ZN12Type_1cafe2012registerSelfEv
// 0x04e4fb0 _Z6lockAsI12Type_1cafe2011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x04e50e0 _ZNSt3__110shared_ptrI12Type_1cafe20ED2Ev
// 0x04e5140 _ZN12Type_1cafe2014staticTypeInfoEv
// 0x04edaa0 _ZNK15DerivedTypeInfoI12Type_1cafe20E9isDerivedEPK8TypeInfo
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

struct Type_1cafe20 : Type_1cab400 {
    Type_1cafe20();
    TYPE_INFO(Type_1cafe20, Type_1cab400);
    REGISTER_SELF(Type_1cafe20, NoList)
};

Type_1cafe20::Type_1cafe20() {}
