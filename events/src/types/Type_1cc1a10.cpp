// 0x0e0f170 _ZNK12Type_1cc1a106isTypeEPK8TypeInfo
// 0x0e0f300 _ZNK12Type_1cc1a108typeInfoEv
// 0x0e0f360 _ZN12Type_1cc1a1012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cc1a10 : Type_1cab3e8 {
    Type_1cc1a10();
    TYPE_INFO(Type_1cc1a10, Type_1cab3e8);
    REGISTER_SELF(Type_1cc1a10, NoList)
};

Type_1cc1a10::Type_1cc1a10() {}
