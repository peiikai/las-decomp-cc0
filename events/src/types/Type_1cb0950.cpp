// 0x0618cb0 _ZNK12Type_1cb09506isTypeEPK8TypeInfo
// 0x0618e30 _ZNK12Type_1cb09508typeInfoEv
// 0x0618e50 _ZN12Type_1cb095012registerSelfEv
// 0x06197f0 _Z6lockAsI12Type_1cb095011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0619920 _ZNSt3__110shared_ptrI12Type_1cb0950ED2Ev
// 0x0619980 _ZN12Type_1cb095014staticTypeInfoEv
// 0x0620330 _ZNK15DerivedTypeInfoI12Type_1cb0950E9isDerivedEPK8TypeInfo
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

struct Type_1cb0950 : Type_1cab400 {
    Type_1cb0950();
    TYPE_INFO(Type_1cb0950, Type_1cab400);
    REGISTER_SELF(Type_1cb0950, NoList)
};

Type_1cb0950::Type_1cb0950() {}
