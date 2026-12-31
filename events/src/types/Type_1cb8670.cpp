// 0x0a29390 _ZNK12Type_1cb86706isTypeEPK8TypeInfo
// 0x0a29520 _ZNK12Type_1cb86708typeInfoEv
// 0x0a29580 _ZN12Type_1cb867012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb8670 : Type_1cab3e8 {
    Type_1cb8670();
    TYPE_INFO(Type_1cb8670, Type_1cab3e8);
    REGISTER_SELF(Type_1cb8670, NoList)
};

Type_1cb8670::Type_1cb8670() {}
