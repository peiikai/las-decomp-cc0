// 0x0aaf700 _ZNK12Type_1cb8b306isTypeEPK8TypeInfo
// 0x0aaf890 _ZNK12Type_1cb8b308typeInfoEv
// 0x0aaf8f0 _ZN12Type_1cb8b3012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb8b30 : Type_1cab3e8 {
    Type_1cb8b30();
    TYPE_INFO(Type_1cb8b30, Type_1cab3e8);
    REGISTER_SELF(Type_1cb8b30, NoList)
};

Type_1cb8b30::Type_1cb8b30() {}
