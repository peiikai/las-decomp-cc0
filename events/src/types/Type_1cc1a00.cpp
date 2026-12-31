// 0x0e0bf60 _ZNK12Type_1cc1a006isTypeEPK8TypeInfo
// 0x0e0c0f0 _ZNK12Type_1cc1a008typeInfoEv
// 0x0e0c150 _ZN12Type_1cc1a0012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cc1a00 : Type_1cab3e8 {
    Type_1cc1a00();
    TYPE_INFO(Type_1cc1a00, Type_1cab3e8);
    REGISTER_SELF(Type_1cc1a00, NoList)
};

Type_1cc1a00::Type_1cc1a00() {}
