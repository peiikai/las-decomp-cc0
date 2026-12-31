// 0x013ce60 _ZNK12Type_1cace506isTypeEPK8TypeInfo
// 0x013d0b0 _ZNK12Type_1cace508typeInfoEv
// 0x013d110 _ZN12Type_1cace5012registerSelfEv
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

struct Type_1cace50 : Type_1cab3a8 {
    Type_1cace50();
    TYPE_INFO(Type_1cace50, Type_1cab3a8);
    REGISTER_SELF(Type_1cace50, NoList)
};

Type_1cace50::Type_1cace50() {}
