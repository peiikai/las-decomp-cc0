// 0x07ad4c0 _ZNK12Type_1cb19286isTypeEPK8TypeInfo
// 0x07ad4d0 _ZNK12Type_1cb19288typeInfoEv
// 0x07ad530 _ZN12Type_1cb192812registerSelfEv
// 0x07aded0 _Z6lockAsI12Type_1cb192811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x07ae030 _ZNSt3__110shared_ptrI12Type_1cb1928ED2Ev
// 0x07ae090 _ZN12Type_1cb19289checkTypeEPK8TypeInfo
// 0x07b2dc0 _ZNK15DerivedTypeInfoI12Type_1cb1928E9isDerivedEPK8TypeInfo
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

struct Type_1cb1928 : Type_1cab400 {
    Type_1cb1928();
    TYPE_INFO(Type_1cb1928, Type_1cab400);
    REGISTER_SELF(Type_1cb1928, NoList)
};

Type_1cb1928::Type_1cb1928() {}
