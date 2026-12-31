// 0x032d840 _ZNSt3__110shared_ptrI12Type_1caef68ED2Ev
// 0x032e050 _ZNK12Type_1caef686isTypeEPK8TypeInfo
// 0x032e0a0 _ZNK12Type_1caef688typeInfoEv
// 0x032e0c0 _ZN12Type_1caef6812registerSelfEv
// 0x032e600 _Z6lockAsI12Type_1caef6811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x032e730 _ZN12Type_1caef6814staticTypeInfoEv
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

struct Type_1caef68 : Type_1cae060 {
    Type_1caef68();
    TYPE_INFO(Type_1caef68, Type_1cae060);
    REGISTER_SELF(Type_1caef68, NoList)
};

Type_1caef68::Type_1caef68() {}
