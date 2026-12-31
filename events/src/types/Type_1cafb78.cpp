// 0x0464260 _ZNSt3__110shared_ptrI12Type_1cafb78ED2Ev
// 0x046c940 _ZNK12Type_1cafb786isTypeEPK8TypeInfo
// 0x046c990 _ZNK12Type_1cafb788typeInfoEv
// 0x046c9b0 _ZN12Type_1cafb7812registerSelfEv
// 0x046cef0 _Z6lockAsI12Type_1cafb7811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x046d020 _ZN12Type_1cafb7814staticTypeInfoEv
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

struct Type_1cafb78 : Type_1cae060 {
    Type_1cafb78();
    TYPE_INFO(Type_1cafb78, Type_1cae060);
    REGISTER_SELF(Type_1cafb78, NoList)
};

Type_1cafb78::Type_1cafb78() {}
