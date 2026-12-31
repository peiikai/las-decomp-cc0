// 0x0c103d0 _ZNK12Type_1cb95906isTypeEPK8TypeInfo
// 0x0c105c0 _ZNK12Type_1cb95908typeInfoEv
// 0x0c10620 _ZN12Type_1cb959012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cae6a0 : Type_1cab3e8 {
    Type_1cae6a0();
    TYPE_INFO(Type_1cae6a0, Type_1cab3e8);
};

struct Type_1cb9590 : Type_1cae6a0 {
    Type_1cb9590();
    TYPE_INFO(Type_1cb9590, Type_1cae6a0);
    REGISTER_SELF(Type_1cb9590, NoList)
};

Type_1cb9590::Type_1cb9590() {}
