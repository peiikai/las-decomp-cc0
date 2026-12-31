// 0x0302cf0 _ZNSt3__110shared_ptrI12Type_1caee60ED2Ev
// 0x03115b0 _ZNK12Type_1caee606isTypeEPK8TypeInfo
// 0x0311600 _ZNK12Type_1caee608typeInfoEv
// 0x0311620 _ZN12Type_1caee6012registerSelfEv
// 0x0311b60 _Z6lockAsI12Type_1caee6011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0311c90 _ZN12Type_1caee6014staticTypeInfoEv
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

struct Type_1caee60 : Type_1cae060 {
    Type_1caee60();
    TYPE_INFO(Type_1caee60, Type_1cae060);
    REGISTER_SELF(Type_1caee60, NoList)
};

Type_1caee60::Type_1caee60() {}
