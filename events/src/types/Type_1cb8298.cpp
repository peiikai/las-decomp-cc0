// 0x0986300 _ZNK12Type_1cb82986isTypeEPK8TypeInfo
// 0x0986490 _ZNK12Type_1cb82988typeInfoEv
// 0x09864f0 _ZN12Type_1cb829812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb8298 : Type_1cab3e8 {
    Type_1cb8298();
    TYPE_INFO(Type_1cb8298, Type_1cab3e8);
    REGISTER_SELF(Type_1cb8298, NoList)
};

Type_1cb8298::Type_1cb8298() {}
