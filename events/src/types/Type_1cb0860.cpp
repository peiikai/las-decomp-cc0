// 0x05d94f0 _ZNSt3__110shared_ptrI12Type_1cb0860ED2Ev
// 0x05f9590 _ZNK12Type_1cb08606isTypeEPK8TypeInfo
// 0x05f95e0 _ZNK12Type_1cb08608typeInfoEv
// 0x05f9600 _ZN12Type_1cb086012registerSelfEv
// 0x05f9b40 _Z6lockAsI12Type_1cb086011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05f9c70 _ZN12Type_1cb086014staticTypeInfoEv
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

struct Type_1cb0860 : Type_1cae060 {
    Type_1cb0860();
    TYPE_INFO(Type_1cb0860, Type_1cae060);
    REGISTER_SELF(Type_1cb0860, NoList)
};

Type_1cb0860::Type_1cb0860() {}
