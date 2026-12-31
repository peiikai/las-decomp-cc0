// 0x0bda550 _ZNK12Type_1cb93686isTypeEPK8TypeInfo
// 0x0bda6e0 _ZNK12Type_1cb93688typeInfoEv
// 0x0bda740 _ZN12Type_1cb936812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb9368 : Type_1cab3e8 {
    Type_1cb9368();
    TYPE_INFO(Type_1cb9368, Type_1cab3e8);
    REGISTER_SELF(Type_1cb9368, NoList)
};

Type_1cb9368::Type_1cb9368() {}
