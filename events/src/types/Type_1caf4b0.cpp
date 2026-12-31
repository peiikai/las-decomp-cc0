// 0x03c1e20 _ZNSt3__110shared_ptrI12Type_1caf4b0ED2Ev
// 0x03cf450 _ZNK12Type_1caf4b06isTypeEPK8TypeInfo
// 0x03cf4a0 _ZNK12Type_1caf4b08typeInfoEv
// 0x03cf4c0 _ZN12Type_1caf4b012registerSelfEv
// 0x03cfa00 _Z6lockAsI12Type_1caf4b011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03cfb30 _ZN12Type_1caf4b014staticTypeInfoEv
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

struct Type_1caf4b0 : Type_1cae060 {
    Type_1caf4b0();
    TYPE_INFO(Type_1caf4b0, Type_1cae060);
    REGISTER_SELF(Type_1caf4b0, NoList)
};

Type_1caf4b0::Type_1caf4b0() {}
