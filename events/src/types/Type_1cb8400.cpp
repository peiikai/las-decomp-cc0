// 0x09b2dd0 _ZNK12Type_1cb84006isTypeEPK8TypeInfo
// 0x09b2e60 _ZNK12Type_1cb84008typeInfoEv
// 0x09b2ec0 _ZN12Type_1cb840012registerSelfEv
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

struct Type_1cb8400 : Type_1cae060 {
    Type_1cb8400();
    TYPE_INFO(Type_1cb8400, Type_1cae060);
    REGISTER_SELF(Type_1cb8400, NoList)
};

Type_1cb8400::Type_1cb8400() {}
