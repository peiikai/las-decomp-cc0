// 0x0517910 _ZNK15DerivedTypeInfoI12Type_1caff68E9isDerivedEPK8TypeInfo
// 0x05179a0 _ZN12Type_1caff689checkTypeEPK8TypeInfo
// 0x05192b0 _ZNK12Type_1caff686isTypeEPK8TypeInfo
// 0x05192c0 _ZNK12Type_1caff688typeInfoEv
// 0x0519320 _ZN12Type_1caff6812registerSelfEv
// 0x05193d0 _Z6lockAsI12Type_1caff6811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0519530 _ZNSt3__110shared_ptrI12Type_1caff68ED2Ev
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

struct Type_1caff68 : Type_1cab400 {
    Type_1caff68();
    TYPE_INFO(Type_1caff68, Type_1cab400);
    REGISTER_SELF(Type_1caff68, NoList)
};

Type_1caff68::Type_1caff68() {}
