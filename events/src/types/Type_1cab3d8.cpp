// 0x1054ba0 _ZNK12Type_1cab3d86isTypeEPK8TypeInfo
// 0x1054d30 _ZNK12Type_1cab3d88typeInfoEv
// 0x1054d90 _ZN12Type_1cab3d812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab378 : Type_1cab328 {
    Type_1cab378();
    TYPE_INFO(Type_1cab378, Type_1cab328);
};

struct Type_1cab3d8 : Type_1cab378 {
    Type_1cab3d8();
    TYPE_INFO(Type_1cab3d8, Type_1cab378);
    REGISTER_SELF(Type_1cab3d8, NoList)
};

Type_1cab3d8::Type_1cab3d8() {}
