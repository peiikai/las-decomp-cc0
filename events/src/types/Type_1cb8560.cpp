// 0x09fc5e0 _ZNK12Type_1cb85606isTypeEPK8TypeInfo
// 0x09fc770 _ZNK12Type_1cb85608typeInfoEv
// 0x09fc7d0 _ZN12Type_1cb856012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb8560 : Type_1cab3e8 {
    Type_1cb8560();
    TYPE_INFO(Type_1cb8560, Type_1cab3e8);
    REGISTER_SELF(Type_1cb8560, NoList)
};

Type_1cb8560::Type_1cb8560() {}
