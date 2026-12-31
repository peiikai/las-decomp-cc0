// 0x0559020 _ZNK12Type_1cb00e86isTypeEPK8TypeInfo
// 0x05590b0 _ZNK12Type_1cb00e88typeInfoEv
// 0x0559110 _ZN12Type_1cb00e812registerSelfEv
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

struct Type_1cb00e8 : Type_1cae060 {
    Type_1cb00e8();
    TYPE_INFO(Type_1cb00e8, Type_1cae060);
    REGISTER_SELF(Type_1cb00e8, NoList)
};

Type_1cb00e8::Type_1cb00e8() {}
