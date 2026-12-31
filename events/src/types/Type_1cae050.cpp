// 0x015a310 _ZNSt3__110shared_ptrI12Type_1cae050ED2Ev
// 0x0179990 _ZNK12Type_1cae0506isTypeEPK8TypeInfo
// 0x01799e0 _ZNK12Type_1cae0508typeInfoEv
// 0x0179a00 _ZN12Type_1cae05012registerSelfEv
// 0x0179fc0 _Z6lockAsI12Type_1cae05011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x017a0f0 _ZN12Type_1cae05014staticTypeInfoEv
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

struct Type_1cae050 : Type_1cae060 {
    Type_1cae050();
    TYPE_INFO(Type_1cae050, Type_1cae060);
    REGISTER_SELF(Type_1cae050, NoList)
};

Type_1cae050::Type_1cae050() {}
