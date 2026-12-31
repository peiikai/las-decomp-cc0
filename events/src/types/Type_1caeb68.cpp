// 0x0264a20 _ZNSt3__110shared_ptrI12Type_1caeb68ED2Ev
// 0x0277430 _ZNK12Type_1caeb686isTypeEPK8TypeInfo
// 0x0277480 _ZNK12Type_1caeb688typeInfoEv
// 0x02774a0 _ZN12Type_1caeb6812registerSelfEv
// 0x02779e0 _Z6lockAsI12Type_1caeb6811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0277b10 _ZN12Type_1caeb6814staticTypeInfoEv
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

struct Type_1caeb68 : Type_1cae060 {
    Type_1caeb68();
    TYPE_INFO(Type_1caeb68, Type_1cae060);
    REGISTER_SELF(Type_1caeb68, NoList)
};

Type_1caeb68::Type_1caeb68() {}
