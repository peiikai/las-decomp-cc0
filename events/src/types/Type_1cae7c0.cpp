// 0x022cc50 _ZNSt3__110shared_ptrI12Type_1cae7c0ED2Ev
// 0x022f100 _ZNK12Type_1cae7c06isTypeEPK8TypeInfo
// 0x022f150 _ZNK12Type_1cae7c08typeInfoEv
// 0x022f170 _ZN12Type_1cae7c012registerSelfEv
// 0x022f6b0 _Z6lockAsI12Type_1cae7c011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x022f7e0 _ZN12Type_1cae7c014staticTypeInfoEv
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

struct Type_1cae7c0 : Type_1cae060 {
    Type_1cae7c0();
    TYPE_INFO(Type_1cae7c0, Type_1cae060);
    REGISTER_SELF(Type_1cae7c0, NoList)
};

Type_1cae7c0::Type_1cae7c0() {}
