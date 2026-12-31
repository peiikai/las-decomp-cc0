// 0x0b50870 _ZNK12Type_1cb90306isTypeEPK8TypeInfo
// 0x0b50a00 _ZNK12Type_1cb90308typeInfoEv
// 0x0b50a60 _ZN12Type_1cb903012registerSelfEv
// 0x0b50b60 _Z6lockAsI12Type_1cb903011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb9030 : Type_1cab3e8 {
    Type_1cb9030();
    TYPE_INFO(Type_1cb9030, Type_1cab3e8);
    REGISTER_SELF(Type_1cb9030, NoList)
};

Type_1cb9030::Type_1cb9030() {}
