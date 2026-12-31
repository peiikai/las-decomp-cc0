// 0x023b5f0 _ZNK12Type_1cae8006isTypeEPK8TypeInfo
// 0x023b680 _ZNK12Type_1cae8008typeInfoEv
// 0x023b6e0 _ZN12Type_1cae80012registerSelfEv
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

struct Type_1cae800 : Type_1cae060 {
    Type_1cae800();
    TYPE_INFO(Type_1cae800, Type_1cae060);
    REGISTER_SELF(Type_1cae800, NoList)
};

Type_1cae800::Type_1cae800() {}
