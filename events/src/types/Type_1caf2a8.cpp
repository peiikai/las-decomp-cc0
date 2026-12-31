// 0x037c650 _ZNSt3__110shared_ptrI12Type_1caf2a8ED2Ev
// 0x037fb30 _ZNK12Type_1caf2a86isTypeEPK8TypeInfo
// 0x037fb80 _ZNK12Type_1caf2a88typeInfoEv
// 0x037fba0 _ZN12Type_1caf2a812registerSelfEv
// 0x03800e0 _Z6lockAsI12Type_1caf2a811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0380210 _ZN12Type_1caf2a814staticTypeInfoEv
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

struct Type_1caf2a8 : Type_1cae060 {
    Type_1caf2a8();
    TYPE_INFO(Type_1caf2a8, Type_1cae060);
    REGISTER_SELF(Type_1caf2a8, NoList)
};

Type_1caf2a8::Type_1caf2a8() {}
