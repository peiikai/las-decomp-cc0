// 0x0e37670 _ZNK12Type_1cc1ad06isTypeEPK8TypeInfo
// 0x0e37800 _ZNK12Type_1cc1ad08typeInfoEv
// 0x0e37860 _ZN12Type_1cc1ad012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cc1ad0 : Type_1cab3e8 {
    Type_1cc1ad0();
    TYPE_INFO(Type_1cc1ad0, Type_1cab3e8);
    REGISTER_SELF(Type_1cc1ad0, NoList)
};

Type_1cc1ad0::Type_1cc1ad0() {}
