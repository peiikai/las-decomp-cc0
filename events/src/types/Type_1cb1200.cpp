// 0x06d7ad0 _ZNSt3__110shared_ptrI12Type_1cb1200ED2Ev
// 0x06e05a0 _ZNK12Type_1cb12006isTypeEPK8TypeInfo
// 0x06e05f0 _ZNK12Type_1cb12008typeInfoEv
// 0x06e0610 _ZN12Type_1cb120012registerSelfEv
// 0x06e0b50 _Z6lockAsI12Type_1cb120011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06e0c80 _ZN12Type_1cb120014staticTypeInfoEv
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

struct Type_1cb1200 : Type_1cae060 {
    Type_1cb1200();
    TYPE_INFO(Type_1cb1200, Type_1cae060);
    REGISTER_SELF(Type_1cb1200, NoList)
};

Type_1cb1200::Type_1cb1200() {}
