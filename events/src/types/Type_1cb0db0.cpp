// 0x0663cb0 _ZNSt3__110shared_ptrI12Type_1cb0db0ED2Ev
// 0x067d1c0 _ZNK12Type_1cb0db06isTypeEPK8TypeInfo
// 0x067d210 _ZNK12Type_1cb0db08typeInfoEv
// 0x067d230 _ZN12Type_1cb0db012registerSelfEv
// 0x067d770 _Z6lockAsI12Type_1cb0db011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x067d8a0 _ZN12Type_1cb0db014staticTypeInfoEv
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

struct Type_1cb0db0 : Type_1cae060 {
    Type_1cb0db0();
    TYPE_INFO(Type_1cb0db0, Type_1cae060);
    REGISTER_SELF(Type_1cb0db0, NoList)
};

Type_1cb0db0::Type_1cb0db0() {}
