// 0x08b0c00 _ZNK12Type_1cb2a506isTypeEPK8TypeInfo
// 0x08b0e50 _ZNK12Type_1cb2a508typeInfoEv
// 0x08b0eb0 _ZN12Type_1cb2a5012registerSelfEv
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

struct Type_1cb28a8 : Type_1cb28b8 {
    Type_1cb28a8();
    TYPE_INFO(Type_1cb28a8, Type_1cb28b8);
};

struct Type_1cb2a50 : Type_1cb28a8 {
    Type_1cb2a50();
    TYPE_INFO(Type_1cb2a50, Type_1cb28a8);
    REGISTER_SELF(Type_1cb2a50, NoList)
};

Type_1cb2a50::Type_1cb2a50() {}
