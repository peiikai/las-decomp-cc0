// 0x041bef0 _ZNSt3__110shared_ptrI12Type_1caf7f8ED2Ev
// 0x041cf10 _ZNK12Type_1caf7f86isTypeEPK8TypeInfo
// 0x041cf60 _ZNK12Type_1caf7f88typeInfoEv
// 0x041cf80 _ZN12Type_1caf7f812registerSelfEv
// 0x041d4c0 _Z6lockAsI12Type_1caf7f811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x041d5f0 _ZN12Type_1caf7f814staticTypeInfoEv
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

struct Type_1caf7f8 : Type_1cae060 {
    Type_1caf7f8();
    TYPE_INFO(Type_1caf7f8, Type_1cae060);
    REGISTER_SELF(Type_1caf7f8, NoList)
};

Type_1caf7f8::Type_1caf7f8() {}
