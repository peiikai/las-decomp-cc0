// 0x05bff50 _ZNSt3__110shared_ptrI12Type_1cb0708ED2Ev
// 0x05cb760 _ZNK12Type_1cb07086isTypeEPK8TypeInfo
// 0x05cb7b0 _ZNK12Type_1cb07088typeInfoEv
// 0x05cb7d0 _ZN12Type_1cb070812registerSelfEv
// 0x05cbd10 _Z6lockAsI12Type_1cb070811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05cbe40 _ZN12Type_1cb070814staticTypeInfoEv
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

struct Type_1cb0708 : Type_1cae060 {
    Type_1cb0708();
    TYPE_INFO(Type_1cb0708, Type_1cae060);
    REGISTER_SELF(Type_1cb0708, NoList)
};

Type_1cb0708::Type_1cb0708() {}
