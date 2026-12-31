// 0x0cbba10 _ZNK12Type_1cb9c106isTypeEPK8TypeInfo
// 0x0cbbba0 _ZNK12Type_1cb9c108typeInfoEv
// 0x0cbbc00 _ZN12Type_1cb9c1012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb9c10 : Type_1cab3e8 {
    Type_1cb9c10();
    TYPE_INFO(Type_1cb9c10, Type_1cab3e8);
    REGISTER_SELF(Type_1cb9c10, NoList)
};

Type_1cb9c10::Type_1cb9c10() {}
