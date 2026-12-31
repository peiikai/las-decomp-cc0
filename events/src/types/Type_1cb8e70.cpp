// 0x0b107d0 _ZNK12Type_1cb8e706isTypeEPK8TypeInfo
// 0x0b10960 _ZNK12Type_1cb8e708typeInfoEv
// 0x0b109c0 _ZN12Type_1cb8e7012registerSelfEv
// 0x0b10fc0 _Z6lockAsI12Type_1cb8e7011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb8e70 : Type_1cab3e8 {
    Type_1cb8e70();
    TYPE_INFO(Type_1cb8e70, Type_1cab3e8);
    REGISTER_SELF(Type_1cb8e70, NoList)
};

Type_1cb8e70::Type_1cb8e70() {}
