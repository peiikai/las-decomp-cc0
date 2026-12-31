// 0x00d4b10 _ZNK12Type_1cab3886isTypeEPK8TypeInfo
// 0x00d4d60 _ZNK12Type_1cab3888typeInfoEv
// 0x00d4dc0 _ZN12Type_1cab38812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cab3b8 : Type_1cab348 {
    Type_1cab3b8() {}
    TYPE_INFO(Type_1cab3b8, Type_1cab348);
};

struct Type_1cab3a8 : Type_1cab3b8 {
    Type_1cab3a8();
    TYPE_INFO(Type_1cab3a8, Type_1cab3b8);
};

struct Type_1cab388 : Type_1cab3a8 {
    Type_1cab388();
    TYPE_INFO(Type_1cab388, Type_1cab3a8);
    REGISTER_SELF(Type_1cab388, NoList)
};

Type_1cab388::Type_1cab388() {}
