// 0x01c11b0 _ZNSt3__110shared_ptrI12Type_1cae398ED2Ev
// 0x01c4960 _ZNK12Type_1cae3986isTypeEPK8TypeInfo
// 0x01c49b0 _ZNK12Type_1cae3988typeInfoEv
// 0x01c49d0 _ZN12Type_1cae39812registerSelfEv
// 0x01c4f10 _Z6lockAsI12Type_1cae39811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01c5040 _ZN12Type_1cae39814staticTypeInfoEv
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

struct Type_1cae398 : Type_1cae060 {
    Type_1cae398();
    TYPE_INFO(Type_1cae398, Type_1cae060);
    REGISTER_SELF(Type_1cae398, NoList)
};

Type_1cae398::Type_1cae398() {}
