// 0x08b35f0 _ZNK12Type_1cb2a706isTypeEPK8TypeInfo
// 0x08b37e0 _ZNK12Type_1cb2a708typeInfoEv
// 0x08b3840 _ZN12Type_1cb2a7012registerSelfEv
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

struct Type_1cb2a70 : Type_1cb28b8 {
    Type_1cb2a70();
    TYPE_INFO(Type_1cb2a70, Type_1cb28b8);
    REGISTER_SELF(Type_1cb2a70, NoList)
};

Type_1cb2a70::Type_1cb2a70() {}
