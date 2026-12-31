// 0x0640850 _ZNSt3__110shared_ptrI12Type_1cb0af8ED2Ev
// 0x06416a0 _ZNK12Type_1cb0af86isTypeEPK8TypeInfo
// 0x06416f0 _ZNK12Type_1cb0af88typeInfoEv
// 0x0641710 _ZN12Type_1cb0af812registerSelfEv
// 0x0641c50 _Z6lockAsI12Type_1cb0af811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0641d80 _ZN12Type_1cb0af814staticTypeInfoEv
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

struct Type_1cb0af8 : Type_1cae060 {
    Type_1cb0af8();
    TYPE_INFO(Type_1cb0af8, Type_1cae060);
    REGISTER_SELF(Type_1cb0af8, NoList)
};

Type_1cb0af8::Type_1cb0af8() {}
