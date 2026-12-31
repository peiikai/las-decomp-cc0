// 0x10bf2c0 _ZNK12Type_1cb25006isTypeEPK8TypeInfo
// 0x10bf510 _ZNK12Type_1cb25008typeInfoEv
// 0x10bf570 _ZN12Type_1cb250012registerSelfEv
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

struct Type_1cb2500 : Type_1cab3a8 {
    Type_1cb2500();
    TYPE_INFO(Type_1cb2500, Type_1cab3a8);
    REGISTER_SELF(Type_1cb2500, NoList)
};

Type_1cb2500::Type_1cb2500() {}
