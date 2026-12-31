// 0x00de120 _ZNK12Type_1cacba06isTypeEPK8TypeInfo
// 0x00de2f0 _ZNK12Type_1cacba08typeInfoEv
// 0x00de310 _ZN12Type_1cacba012registerSelfEv
// 0x00de420 _Z6lockAsI12Type_1cacba011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x00de550 _ZNSt3__110shared_ptrI12Type_1cacba0ED2Ev
// 0x00de5b0 _ZN12Type_1cacba014staticTypeInfoEv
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

struct Type_1cab3a8 : Type_1cab3b8 {
    Type_1cab3a8();
    TYPE_INFO(Type_1cab3a8, Type_1cab3b8);
};

struct Type_1cacba0 : Type_1cab3a8 {
    Type_1cacba0();
    TYPE_INFO(Type_1cacba0, Type_1cab3a8);
    REGISTER_SELF(Type_1cacba0, NoList)
};

Type_1cacba0::Type_1cacba0() {}
