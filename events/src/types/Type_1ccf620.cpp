// 0x0058730 _ZNSt3__110shared_ptrI12Type_1ccf620ED2Ev
// 0x10bfd90 _ZNK12Type_1ccf6206isTypeEPK8TypeInfo
// 0x10bff60 _ZNK12Type_1ccf6208typeInfoEv
// 0x10bff80 _ZN12Type_1ccf62012registerSelfEv
// 0x10c0070 _Z6lockAsI12Type_1ccf62011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x10c01a0 _ZN12Type_1ccf62014staticTypeInfoEv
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

struct Type_1ccf620 : Type_1cab3a8 {
    Type_1ccf620();
    TYPE_INFO(Type_1ccf620, Type_1cab3a8);
    REGISTER_SELF(Type_1ccf620, NoList)
};

Type_1ccf620::Type_1ccf620() {}
