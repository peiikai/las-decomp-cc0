// 0x0e29f90 _ZNK12Type_1cc1a706isTypeEPK8TypeInfo
// 0x0e2a120 _ZNK12Type_1cc1a708typeInfoEv
// 0x0e2a180 _ZN12Type_1cc1a7012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cc1a70 : Type_1cab3e8 {
    Type_1cc1a70();
    TYPE_INFO(Type_1cc1a70, Type_1cab3e8);
    REGISTER_SELF(Type_1cc1a70, NoList)
};

Type_1cc1a70::Type_1cc1a70() {}
