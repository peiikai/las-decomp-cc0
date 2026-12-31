// 0x0ac7340 _ZNK12Type_1cb8c686isTypeEPK8TypeInfo
// 0x0ac74d0 _ZNK12Type_1cb8c688typeInfoEv
// 0x0ac7530 _ZN12Type_1cb8c6812registerSelfEv
// 0x0ac7630 _Z6lockAsI12Type_1cb8c6811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb8c68 : Type_1cab3e8 {
    Type_1cb8c68();
    TYPE_INFO(Type_1cb8c68, Type_1cab3e8);
    REGISTER_SELF(Type_1cb8c68, NoList)
};

Type_1cb8c68::Type_1cb8c68() {}
