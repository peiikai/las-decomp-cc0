// 0x0888bc0 _ZNK12Type_1cb28986isTypeEPK8TypeInfo
// 0x0888e10 _ZNK12Type_1cb28988typeInfoEv
// 0x0888e70 _ZN12Type_1cb289812registerSelfEv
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

struct Type_1cb2898 : Type_1cb28a8 {
    Type_1cb2898();
    TYPE_INFO(Type_1cb2898, Type_1cb28a8);
    REGISTER_SELF(Type_1cb2898, NoList)
};

Type_1cb2898::Type_1cb2898() {}
