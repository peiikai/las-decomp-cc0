// 0x0699de0 _ZNSt3__110shared_ptrI12Type_1cb0fa0ED2Ev
// 0x06a1780 _ZNK12Type_1cb0fa06isTypeEPK8TypeInfo
// 0x06a17d0 _ZNK12Type_1cb0fa08typeInfoEv
// 0x06a17f0 _ZN12Type_1cb0fa012registerSelfEv
// 0x06a1d30 _Z6lockAsI12Type_1cb0fa011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06a1e60 _ZN12Type_1cb0fa014staticTypeInfoEv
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

struct Type_1cb0fa0 : Type_1cae060 {
    Type_1cb0fa0();
    TYPE_INFO(Type_1cb0fa0, Type_1cae060);
    REGISTER_SELF(Type_1cb0fa0, NoList)
};

Type_1cb0fa0::Type_1cb0fa0() {}
