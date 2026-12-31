// 0x0631ed0 _ZNSt3__110shared_ptrI12Type_1cb0ab8ED2Ev
// 0x06348c0 _ZNK12Type_1cb0ab86isTypeEPK8TypeInfo
// 0x0634910 _ZNK12Type_1cb0ab88typeInfoEv
// 0x0634930 _ZN12Type_1cb0ab812registerSelfEv
// 0x0634e70 _Z6lockAsI12Type_1cb0ab811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0634fa0 _ZN12Type_1cb0ab814staticTypeInfoEv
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

struct Type_1cb0ab8 : Type_1cae060 {
    Type_1cb0ab8();
    TYPE_INFO(Type_1cb0ab8, Type_1cae060);
    REGISTER_SELF(Type_1cb0ab8, NoList)
};

Type_1cb0ab8::Type_1cb0ab8() {}
