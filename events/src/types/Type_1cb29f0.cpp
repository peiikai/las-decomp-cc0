// 0x08a61f0 _ZNK12Type_1cb29f06isTypeEPK8TypeInfo
// 0x08a63e0 _ZNK12Type_1cb29f08typeInfoEv
// 0x08a6440 _ZN12Type_1cb29f012registerSelfEv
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

struct Type_1cb29f0 : Type_1cb28b8 {
    Type_1cb29f0();
    TYPE_INFO(Type_1cb29f0, Type_1cb28b8);
    REGISTER_SELF(Type_1cb29f0, NoList)
};

Type_1cb29f0::Type_1cb29f0() {}
