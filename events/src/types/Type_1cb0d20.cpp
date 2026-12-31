// 0x0650ee0 _ZNSt3__110shared_ptrI12Type_1cb0d20ED2Ev
// 0x0661030 _ZNK12Type_1cb0d206isTypeEPK8TypeInfo
// 0x0661080 _ZNK12Type_1cb0d208typeInfoEv
// 0x06610a0 _ZN12Type_1cb0d2012registerSelfEv
// 0x06615e0 _Z6lockAsI12Type_1cb0d2011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0661710 _ZN12Type_1cb0d2014staticTypeInfoEv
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

struct Type_1cb0d20 : Type_1cae060 {
    Type_1cb0d20();
    TYPE_INFO(Type_1cb0d20, Type_1cae060);
    REGISTER_SELF(Type_1cb0d20, NoList)
};

Type_1cb0d20::Type_1cb0d20() {}
