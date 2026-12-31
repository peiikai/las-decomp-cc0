// 0x04afa00 _ZNSt3__110shared_ptrI12Type_1cafd80ED2Ev
// 0x04ca200 _ZNK12Type_1cafd806isTypeEPK8TypeInfo
// 0x04ca250 _ZNK12Type_1cafd808typeInfoEv
// 0x04ca270 _ZN12Type_1cafd8012registerSelfEv
// 0x04ca7b0 _Z6lockAsI12Type_1cafd8011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x04ca8e0 _ZN12Type_1cafd8014staticTypeInfoEv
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

struct Type_1cafd80 : Type_1cae060 {
    Type_1cafd80();
    TYPE_INFO(Type_1cafd80, Type_1cae060);
    REGISTER_SELF(Type_1cafd80, NoList)
};

Type_1cafd80::Type_1cafd80() {}
