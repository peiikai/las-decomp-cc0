// 0x0500ce0 _ZNSt3__110shared_ptrI12Type_1cafef8ED2Ev
// 0x0503930 _ZNK12Type_1cafef86isTypeEPK8TypeInfo
// 0x0503980 _ZNK12Type_1cafef88typeInfoEv
// 0x05039a0 _ZN12Type_1cafef812registerSelfEv
// 0x0503ee0 _Z6lockAsI12Type_1cafef811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0504010 _ZN12Type_1cafef814staticTypeInfoEv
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

struct Type_1cafef8 : Type_1cae060 {
    Type_1cafef8();
    TYPE_INFO(Type_1cafef8, Type_1cae060);
    REGISTER_SELF(Type_1cafef8, NoList)
};

Type_1cafef8::Type_1cafef8() {}
