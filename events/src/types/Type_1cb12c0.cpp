// 0x0703300 _ZNK15DerivedTypeInfoI12Type_1cb12c0E9isDerivedEPK8TypeInfo
// 0x0703390 _ZN12Type_1cb12c09checkTypeEPK8TypeInfo
// 0x0705dc0 _ZNK12Type_1cb12c06isTypeEPK8TypeInfo
// 0x0705dd0 _ZNK12Type_1cb12c08typeInfoEv
// 0x0705e30 _ZN12Type_1cb12c012registerSelfEv
// 0x0705ee0 _Z6lockAsI12Type_1cb12c011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0706040 _ZNSt3__110shared_ptrI12Type_1cb12c0ED2Ev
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

struct Type_1cb12c0 : Type_1cab400 {
    Type_1cb12c0();
    TYPE_INFO(Type_1cb12c0, Type_1cab400);
    REGISTER_SELF(Type_1cb12c0, NoList)
};

Type_1cb12c0::Type_1cb12c0() {}
