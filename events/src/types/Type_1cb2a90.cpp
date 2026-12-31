// 0x08c92b0 _ZNK12Type_1cb2a906isTypeEPK8TypeInfo
// 0x08c94a0 _ZNK12Type_1cb2a908typeInfoEv
// 0x08c9500 _ZN12Type_1cb2a9012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb28b8 : Type_1cab3e8 {
    Type_1cb28b8();
    TYPE_INFO(Type_1cb28b8, Type_1cab3e8);
};

struct Type_1cb2a90 : Type_1cb28b8 {
    Type_1cb2a90();
    TYPE_INFO(Type_1cb2a90, Type_1cb28b8);
    REGISTER_SELF(Type_1cb2a90, NoList)
};

Type_1cb2a90::Type_1cb2a90() {}
