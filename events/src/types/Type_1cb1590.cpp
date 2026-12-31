// 0x10b4560 _ZNK12Type_1cb15906isTypeEPK8TypeInfo
// 0x10b47b0 _ZNK12Type_1cb15908typeInfoEv
// 0x10b4810 _ZN12Type_1cb159012registerSelfEv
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

struct Type_1cb1590 : Type_1cab3a8 {
    Type_1cb1590();
    TYPE_INFO(Type_1cb1590, Type_1cab3a8);
    REGISTER_SELF(Type_1cb1590, NoList)
};

Type_1cb1590::Type_1cb1590() {}
