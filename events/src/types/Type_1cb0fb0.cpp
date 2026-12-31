// 0x06a5180 _ZNK12Type_1cb0fb06isTypeEPK8TypeInfo
// 0x06a5300 _ZNK12Type_1cb0fb08typeInfoEv
// 0x06a5320 _ZN12Type_1cb0fb012registerSelfEv
// 0x06a5cc0 _Z6lockAsI12Type_1cb0fb011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06a5df0 _ZNSt3__110shared_ptrI12Type_1cb0fb0ED2Ev
// 0x06a5e50 _ZN12Type_1cb0fb014staticTypeInfoEv
// 0x06a90f0 _ZNK15DerivedTypeInfoI12Type_1cb0fb0E9isDerivedEPK8TypeInfo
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

struct Type_1cb0fb0 : Type_1cab400 {
    Type_1cb0fb0();
    TYPE_INFO(Type_1cb0fb0, Type_1cab400);
    REGISTER_SELF(Type_1cb0fb0, NoList)
};

Type_1cb0fb0::Type_1cb0fb0() {}
