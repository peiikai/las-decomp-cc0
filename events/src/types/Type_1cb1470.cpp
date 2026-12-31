// 0x0715a00 _ZNSt3__110shared_ptrI12Type_1cb1470ED2Ev
// 0x071cfb0 _ZNK12Type_1cb14706isTypeEPK8TypeInfo
// 0x071d000 _ZNK12Type_1cb14708typeInfoEv
// 0x071d020 _ZN12Type_1cb147012registerSelfEv
// 0x071d560 _Z6lockAsI12Type_1cb147011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x071d690 _ZN12Type_1cb147014staticTypeInfoEv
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

struct Type_1cb1470 : Type_1cae060 {
    Type_1cb1470();
    TYPE_INFO(Type_1cb1470, Type_1cae060);
    REGISTER_SELF(Type_1cb1470, NoList)
};

Type_1cb1470::Type_1cb1470() {}
