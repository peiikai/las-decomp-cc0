// 0x09c7310 _ZNK12Type_1cb84706isTypeEPK8TypeInfo
// 0x09c74a0 _ZNK12Type_1cb84708typeInfoEv
// 0x09c7500 _ZN12Type_1cb847012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb8470 : Type_1cab3e8 {
    Type_1cb8470();
    TYPE_INFO(Type_1cb8470, Type_1cab3e8);
    REGISTER_SELF(Type_1cb8470, NoList)
};

Type_1cb8470::Type_1cb8470() {}
