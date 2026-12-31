// 0x0708820 _ZNSt3__110shared_ptrI12Type_1cb1320ED2Ev
// 0x0713040 _ZNK12Type_1cb13206isTypeEPK8TypeInfo
// 0x0713090 _ZNK12Type_1cb13208typeInfoEv
// 0x07130b0 _ZN12Type_1cb132012registerSelfEv
// 0x07135f0 _Z6lockAsI12Type_1cb132011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0713720 _ZN12Type_1cb132014staticTypeInfoEv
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

struct Type_1cb1320 : Type_1cae060 {
    Type_1cb1320();
    TYPE_INFO(Type_1cb1320, Type_1cae060);
    REGISTER_SELF(Type_1cb1320, NoList)
};

Type_1cb1320::Type_1cb1320() {}
