// 0x03a36b0 _ZNSt3__110shared_ptrI12Type_1caf3b8ED2Ev
// 0x03a6530 _ZNK12Type_1caf3b86isTypeEPK8TypeInfo
// 0x03a6580 _ZNK12Type_1caf3b88typeInfoEv
// 0x03a65a0 _ZN12Type_1caf3b812registerSelfEv
// 0x03a6ae0 _Z6lockAsI12Type_1caf3b811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03a6c10 _ZN12Type_1caf3b814staticTypeInfoEv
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

struct Type_1caf3b8 : Type_1cae060 {
    Type_1caf3b8();
    TYPE_INFO(Type_1caf3b8, Type_1cae060);
    REGISTER_SELF(Type_1caf3b8, NoList)
};

Type_1caf3b8::Type_1caf3b8() {}
