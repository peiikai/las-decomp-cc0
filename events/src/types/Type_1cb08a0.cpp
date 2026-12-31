// 0x05fbf10 _ZNSt3__110shared_ptrI12Type_1cb08a0ED2Ev
// 0x060a200 _ZNK12Type_1cb08a06isTypeEPK8TypeInfo
// 0x060a250 _ZNK12Type_1cb08a08typeInfoEv
// 0x060a270 _ZN12Type_1cb08a012registerSelfEv
// 0x060a7b0 _Z6lockAsI12Type_1cb08a011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x060a8e0 _ZN12Type_1cb08a014staticTypeInfoEv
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

struct Type_1cb08a0 : Type_1cae060 {
    Type_1cb08a0();
    TYPE_INFO(Type_1cb08a0, Type_1cae060);
    REGISTER_SELF(Type_1cb08a0, NoList)
};

Type_1cb08a0::Type_1cb08a0() {}
