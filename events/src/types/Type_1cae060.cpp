// 0x017a140 _ZNK15DerivedTypeInfoI12Type_1cae060E9isDerivedEPK8TypeInfo
// 0x017a260 _ZN12Type_1cae0609checkTypeEPK8TypeInfo
// 0x017a570 _ZNK12Type_1cae0606isTypeEPK8TypeInfo
// 0x017a580 _ZNK12Type_1cae0608typeInfoEv
// 0x017a5e0 _ZN12Type_1cae06012registerSelfEv
// 0x017a6d0 _Z6lockAsI12Type_1cae06011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x017a830 _ZNSt3__110shared_ptrI12Type_1cae060ED2Ev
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
    REGISTER_SELF(Type_1cae060, NoList)
};

Type_1cae060::Type_1cae060() {}
