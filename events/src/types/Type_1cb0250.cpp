// 0x05869c0 _ZNSt3__110shared_ptrI12Type_1cb0250ED2Ev
// 0x0589990 _ZNK12Type_1cb02506isTypeEPK8TypeInfo
// 0x05899a0 _ZNK12Type_1cb02508typeInfoEv
// 0x05899c0 _ZN12Type_1cb025012registerSelfEv
// 0x0589ff0 _Z6lockAsI12Type_1cb025011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x058a120 _ZN12Type_1cb025014staticTypeInfoEv
// 0x058a170 _ZN12Type_1cb02509checkTypeEPK8TypeInfo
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

struct Type_1cb0250 : Type_1cae780 {
    Type_1cb0250();
    TYPE_INFO(Type_1cb0250, Type_1cae780);
    REGISTER_SELF(Type_1cb0250, NoList)
};

Type_1cb0250::Type_1cb0250() {}
