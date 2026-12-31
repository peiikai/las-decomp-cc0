// 0x0254da0 _ZNK12Type_1cae8906isTypeEPK8TypeInfo
// 0x0254e30 _ZNK12Type_1cae8908typeInfoEv
// 0x0254e90 _ZN12Type_1cae89012registerSelfEv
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

struct Type_1cae890 : Type_1cae060 {
    Type_1cae890();
    TYPE_INFO(Type_1cae890, Type_1cae060);
    REGISTER_SELF(Type_1cae890, NoList)
};

Type_1cae890::Type_1cae890() {}
