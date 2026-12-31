// 0x0507290 _ZNSt3__110shared_ptrI12Type_1caff38ED2Ev
// 0x05105c0 _ZNK12Type_1caff386isTypeEPK8TypeInfo
// 0x0510610 _ZNK12Type_1caff388typeInfoEv
// 0x0510630 _ZN12Type_1caff3812registerSelfEv
// 0x0510b70 _Z6lockAsI12Type_1caff3811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0510ca0 _ZN12Type_1caff3814staticTypeInfoEv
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

struct Type_1caff38 : Type_1cae060 {
    Type_1caff38();
    TYPE_INFO(Type_1caff38, Type_1cae060);
    REGISTER_SELF(Type_1caff38, NoList)
};

Type_1caff38::Type_1caff38() {}
