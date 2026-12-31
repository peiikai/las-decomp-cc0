// 0x089e3a0 _ZNK12Type_1cb29b06isTypeEPK8TypeInfo
// 0x089e590 _ZNK12Type_1cb29b08typeInfoEv
// 0x089e5f0 _ZN12Type_1cb29b012registerSelfEv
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

struct Type_1cb29b0 : Type_1cb28b8 {
    Type_1cb29b0();
    TYPE_INFO(Type_1cb29b0, Type_1cb28b8);
    REGISTER_SELF(Type_1cb29b0, NoList)
};

Type_1cb29b0::Type_1cb29b0() {}
