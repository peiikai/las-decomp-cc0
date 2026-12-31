// 0x0715e90 _ZNK12Type_1cb13306isTypeEPK8TypeInfo
// 0x0716010 _ZNK12Type_1cb13308typeInfoEv
// 0x0716030 _ZN12Type_1cb133012registerSelfEv
// 0x07169d0 _Z6lockAsI12Type_1cb133011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0716b00 _ZNSt3__110shared_ptrI12Type_1cb1330ED2Ev
// 0x0716b60 _ZN12Type_1cb133014staticTypeInfoEv
// 0x0719820 _ZNK15DerivedTypeInfoI12Type_1cb1330E9isDerivedEPK8TypeInfo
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

struct Type_1cb1330 : Type_1cab400 {
    Type_1cb1330();
    TYPE_INFO(Type_1cb1330, Type_1cab400);
    REGISTER_SELF(Type_1cb1330, NoList)
};

Type_1cb1330::Type_1cb1330() {}
