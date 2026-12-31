// 0x01b5370 _ZNSt3__110shared_ptrI12Type_1cae358ED2Ev
// 0x01b7f30 _ZNK12Type_1cae3586isTypeEPK8TypeInfo
// 0x01b7f80 _ZNK12Type_1cae3588typeInfoEv
// 0x01b7fa0 _ZN12Type_1cae35812registerSelfEv
// 0x01b84e0 _Z6lockAsI12Type_1cae35811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01b8610 _ZN12Type_1cae35814staticTypeInfoEv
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

struct Type_1cae358 : Type_1cae060 {
    Type_1cae358();
    TYPE_INFO(Type_1cae358, Type_1cae060);
    REGISTER_SELF(Type_1cae358, NoList)
};

Type_1cae358::Type_1cae358() {}
