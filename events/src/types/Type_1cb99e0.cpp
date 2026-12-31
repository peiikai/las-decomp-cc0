// 0x0c73f30 _ZNK12Type_1cb99e06isTypeEPK8TypeInfo
// 0x0c74120 _ZNK12Type_1cb99e08typeInfoEv
// 0x0c74180 _ZN12Type_1cb99e012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cae6a0 : Type_1cab3e8 {
    Type_1cae6a0();
    TYPE_INFO(Type_1cae6a0, Type_1cab3e8);
};

struct Type_1cb99e0 : Type_1cae6a0 {
    Type_1cb99e0();
    TYPE_INFO(Type_1cb99e0, Type_1cae6a0);
    REGISTER_SELF(Type_1cb99e0, NoList)
};

Type_1cb99e0::Type_1cb99e0() {}
