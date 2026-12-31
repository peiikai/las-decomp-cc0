// 0x05b13a0 _ZNK12Type_1cb03006isTypeEPK8TypeInfo
// 0x05b1530 _ZNK12Type_1cb03008typeInfoEv
// 0x05b1590 _ZN12Type_1cb030012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb0300 : Type_1cab3e8 {
    Type_1cb0300();
    TYPE_INFO(Type_1cb0300, Type_1cab3e8);
    REGISTER_SELF(Type_1cb0300, NoList)
};

Type_1cb0300::Type_1cb0300() {}
