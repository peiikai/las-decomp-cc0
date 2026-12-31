// 0x020e4e0 _ZNK12Type_1cae7106isTypeEPK8TypeInfo
// 0x020e660 _ZNK12Type_1cae7108typeInfoEv
// 0x020e680 _ZN12Type_1cae71012registerSelfEv
// 0x020f020 _Z6lockAsI12Type_1cae71011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x020f150 _ZNSt3__110shared_ptrI12Type_1cae710ED2Ev
// 0x020f1b0 _ZN12Type_1cae71014staticTypeInfoEv
// 0x02136d0 _ZNK15DerivedTypeInfoI12Type_1cae710E9isDerivedEPK8TypeInfo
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

struct Type_1cae710 : Type_1cab400 {
    Type_1cae710();
    TYPE_INFO(Type_1cae710, Type_1cab400);
    REGISTER_SELF(Type_1cae710, NoList)
};

Type_1cae710::Type_1cae710() {}
