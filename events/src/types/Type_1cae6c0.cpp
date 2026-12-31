// 0x01fe110 _ZNSt3__110shared_ptrI12Type_1cae6c0ED2Ev
// 0x020b4e0 _ZNK12Type_1cae6c06isTypeEPK8TypeInfo
// 0x020b530 _ZNK12Type_1cae6c08typeInfoEv
// 0x020b550 _ZN12Type_1cae6c012registerSelfEv
// 0x020ba90 _Z6lockAsI12Type_1cae6c011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x020bbc0 _ZN12Type_1cae6c014staticTypeInfoEv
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

struct Type_1cae6c0 : Type_1cae060 {
    Type_1cae6c0();
    TYPE_INFO(Type_1cae6c0, Type_1cae060);
    REGISTER_SELF(Type_1cae6c0, NoList)
};

Type_1cae6c0::Type_1cae6c0() {}
