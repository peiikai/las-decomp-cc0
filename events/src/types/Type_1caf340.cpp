// 0x0382970 _ZNSt3__110shared_ptrI12Type_1caf340ED2Ev
// 0x039ce80 _ZNK12Type_1caf3406isTypeEPK8TypeInfo
// 0x039ced0 _ZNK12Type_1caf3408typeInfoEv
// 0x039cef0 _ZN12Type_1caf34012registerSelfEv
// 0x039d430 _Z6lockAsI12Type_1caf34011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x039d560 _ZN12Type_1caf34014staticTypeInfoEv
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

struct Type_1caf340 : Type_1cae060 {
    Type_1caf340();
    TYPE_INFO(Type_1caf340, Type_1cae060);
    REGISTER_SELF(Type_1caf340, NoList)
};

Type_1caf340::Type_1caf340() {}
