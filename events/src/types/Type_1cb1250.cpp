// 0x06ed0e0 _ZNSt3__110shared_ptrI12Type_1cb1250ED2Ev
// 0x06ed980 _ZNK12Type_1cb12506isTypeEPK8TypeInfo
// 0x06ed9d0 _ZNK12Type_1cb12508typeInfoEv
// 0x06ed9f0 _ZN12Type_1cb125012registerSelfEv
// 0x06edf30 _Z6lockAsI12Type_1cb125011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06ee060 _ZN12Type_1cb125014staticTypeInfoEv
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

struct Type_1cb1250 : Type_1cae060 {
    Type_1cb1250();
    TYPE_INFO(Type_1cb1250, Type_1cae060);
    REGISTER_SELF(Type_1cb1250, NoList)
};

Type_1cb1250::Type_1cb1250() {}
