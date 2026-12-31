// 0x0c11e90 _ZNK12Type_1cb95a06isTypeEPK8TypeInfo
// 0x0c12080 _ZNK12Type_1cb95a08typeInfoEv
// 0x0c120e0 _ZN12Type_1cb95a012registerSelfEv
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

struct Type_1cb95a0 : Type_1cae6a0 {
    Type_1cb95a0();
    TYPE_INFO(Type_1cb95a0, Type_1cae6a0);
    REGISTER_SELF(Type_1cb95a0, NoList)
};

Type_1cb95a0::Type_1cb95a0() {}
