// 0x0a0a810 _ZNK12Type_1cb85a06isTypeEPK8TypeInfo
// 0x0a0a9a0 _ZNK12Type_1cb85a08typeInfoEv
// 0x0a0aa00 _ZN12Type_1cb85a012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb85a0 : Type_1cab3e8 {
    Type_1cb85a0();
    TYPE_INFO(Type_1cb85a0, Type_1cab3e8);
    REGISTER_SELF(Type_1cb85a0, NoList)
};

Type_1cb85a0::Type_1cb85a0() {}
