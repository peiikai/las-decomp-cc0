// 0x04736e0 _ZNSt3__110shared_ptrI12Type_1cafbc8ED2Ev
// 0x0476d50 _ZNK12Type_1cafbc86isTypeEPK8TypeInfo
// 0x0476da0 _ZNK12Type_1cafbc88typeInfoEv
// 0x0476dc0 _ZN12Type_1cafbc812registerSelfEv
// 0x0477300 _Z6lockAsI12Type_1cafbc811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0477430 _ZN12Type_1cafbc814staticTypeInfoEv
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

struct Type_1cafbc8 : Type_1cae060 {
    Type_1cafbc8();
    TYPE_INFO(Type_1cafbc8, Type_1cae060);
    REGISTER_SELF(Type_1cafbc8, NoList)
};

Type_1cafbc8::Type_1cafbc8() {}
