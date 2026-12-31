// 0x08d66e0 _ZNK12Type_1cb2b786isTypeEPK8TypeInfo
// 0x08d6930 _ZNK12Type_1cb2b788typeInfoEv
// 0x08d6990 _ZN12Type_1cb2b7812registerSelfEv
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

struct Type_1cb2b78 : Type_1cb28a8 {
    Type_1cb2b78();
    TYPE_INFO(Type_1cb2b78, Type_1cb28a8);
    REGISTER_SELF(Type_1cb2b78, NoList)
};

Type_1cb2b78::Type_1cb2b78() {}
