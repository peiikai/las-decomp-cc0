// 0x0354d80 _ZNK12Type_1caf0d86isTypeEPK8TypeInfo
// 0x0354e10 _ZNK12Type_1caf0d88typeInfoEv
// 0x0354e70 _ZN12Type_1caf0d812registerSelfEv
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

struct Type_1cab4a0 : Type_1cab3b8 {
    Type_1cab4a0();
    TYPE_INFO(Type_1cab4a0, Type_1cab3b8);
};

struct Type_1caccd8 : Type_1cab4a0 {
    Type_1caccd8();
    TYPE_INFO(Type_1caccd8, Type_1cab4a0);
};

struct Type_1cae060 : Type_1caccd8 {
    Type_1cae060();
    TYPE_INFO(Type_1cae060, Type_1caccd8);
};

struct Type_1caf0d8 : Type_1cae060 {
    Type_1caf0d8();
    TYPE_INFO(Type_1caf0d8, Type_1cae060);
    REGISTER_SELF(Type_1caf0d8, NoList)
};

Type_1caf0d8::Type_1caf0d8() {}
