// 0x07a28e0 _ZNSt3__110shared_ptrI12Type_1cb1918ED2Ev
// 0x07aa9f0 _ZNK12Type_1cb19186isTypeEPK8TypeInfo
// 0x07aaa40 _ZNK12Type_1cb19188typeInfoEv
// 0x07aaa60 _ZN12Type_1cb191812registerSelfEv
// 0x07aafa0 _Z6lockAsI12Type_1cb191811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x07ab0d0 _ZN12Type_1cb191814staticTypeInfoEv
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

struct Type_1cb1918 : Type_1cae060 {
    Type_1cb1918();
    TYPE_INFO(Type_1cb1918, Type_1cae060);
    REGISTER_SELF(Type_1cb1918, NoList)
};

Type_1cb1918::Type_1cb1918() {}
