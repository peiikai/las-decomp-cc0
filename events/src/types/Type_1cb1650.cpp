// 0x07632f0 _ZNSt3__110shared_ptrI12Type_1cb1650ED2Ev
// 0x076ff40 _ZNK12Type_1cb16506isTypeEPK8TypeInfo
// 0x076ff50 _ZNK12Type_1cb16508typeInfoEv
// 0x076ff70 _ZN12Type_1cb165012registerSelfEv
// 0x07705a0 _Z6lockAsI12Type_1cb165011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x07706d0 _ZN12Type_1cb165014staticTypeInfoEv
// 0x0770720 _ZN12Type_1cb16509checkTypeEPK8TypeInfo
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

struct Type_1cae780 : Type_1cab4a0 {
    Type_1cae780();
    TYPE_INFO(Type_1cae780, Type_1cab4a0);
};

struct Type_1cb1650 : Type_1cae780 {
    Type_1cb1650();
    TYPE_INFO(Type_1cb1650, Type_1cae780);
    REGISTER_SELF(Type_1cb1650, NoList)
};

Type_1cb1650::Type_1cb1650() {}
