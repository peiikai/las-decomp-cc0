// 0x03de510 _ZNSt3__110shared_ptrI12Type_1caf6b0ED2Ev
// 0x03f2770 _ZNK12Type_1caf6b06isTypeEPK8TypeInfo
// 0x03f27c0 _ZNK12Type_1caf6b08typeInfoEv
// 0x03f27e0 _ZN12Type_1caf6b012registerSelfEv
// 0x03f2d20 _Z6lockAsI12Type_1caf6b011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03f2e50 _ZN12Type_1caf6b014staticTypeInfoEv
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

struct Type_1caf6b0 : Type_1cae060 {
    Type_1caf6b0();
    TYPE_INFO(Type_1caf6b0, Type_1cae060);
    REGISTER_SELF(Type_1caf6b0, NoList)
};

Type_1caf6b0::Type_1caf6b0() {}
