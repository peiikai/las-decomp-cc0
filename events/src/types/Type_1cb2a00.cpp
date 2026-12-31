// 0x08a9190 _ZNK12Type_1cb2a006isTypeEPK8TypeInfo
// 0x08a9380 _ZNK12Type_1cb2a008typeInfoEv
// 0x08a93e0 _ZN12Type_1cb2a0012registerSelfEv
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

struct Type_1cb2a00 : Type_1cb28b8 {
    Type_1cb2a00();
    TYPE_INFO(Type_1cb2a00, Type_1cb28b8);
    REGISTER_SELF(Type_1cb2a00, NoList)
};

Type_1cb2a00::Type_1cb2a00() {}
