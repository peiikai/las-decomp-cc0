// 0x0756970 _ZNSt3__110shared_ptrI12Type_1cb15d0ED2Ev
// 0x0759d40 _ZNK12Type_1cb15d06isTypeEPK8TypeInfo
// 0x0759d90 _ZNK12Type_1cb15d08typeInfoEv
// 0x0759db0 _ZN12Type_1cb15d012registerSelfEv
// 0x075a2f0 _Z6lockAsI12Type_1cb15d011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x075a420 _ZN12Type_1cb15d014staticTypeInfoEv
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

struct Type_1cb15d0 : Type_1cae060 {
    Type_1cb15d0();
    TYPE_INFO(Type_1cb15d0, Type_1cae060);
    REGISTER_SELF(Type_1cb15d0, NoList)
};

Type_1cb15d0::Type_1cb15d0() {}
