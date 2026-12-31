// 0x006dba0 _ZNK12Type_1cab6c06isTypeEPK8TypeInfo
// 0x006dd90 _ZNK12Type_1cab6c08typeInfoEv
// 0x006ddf0 _ZN12Type_1cab6c012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab640 : Type_1cab3e8 {
    Type_1cab640();
    TYPE_INFO(Type_1cab640, Type_1cab3e8);
};

struct Type_1cab6c0 : Type_1cab640 {
    Type_1cab6c0();
    TYPE_INFO(Type_1cab6c0, Type_1cab640);
    REGISTER_SELF(Type_1cab6c0, NoList)
};

Type_1cab6c0::Type_1cab6c0() {}
