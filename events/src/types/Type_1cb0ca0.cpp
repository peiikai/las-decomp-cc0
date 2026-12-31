// 0x064d480 _ZNSt3__110shared_ptrI12Type_1cb0ca0ED2Ev
// 0x064dd20 _ZNK12Type_1cb0ca06isTypeEPK8TypeInfo
// 0x064dd70 _ZNK12Type_1cb0ca08typeInfoEv
// 0x064dd90 _ZN12Type_1cb0ca012registerSelfEv
// 0x064e2d0 _Z6lockAsI12Type_1cb0ca011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x064e400 _ZN12Type_1cb0ca014staticTypeInfoEv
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

struct Type_1cb0ca0 : Type_1cae060 {
    Type_1cb0ca0();
    TYPE_INFO(Type_1cb0ca0, Type_1cae060);
    REGISTER_SELF(Type_1cb0ca0, NoList)
};

Type_1cb0ca0::Type_1cb0ca0() {}
