// 0x0543b80 _ZNK12Type_1cb00306isTypeEPK8TypeInfo
// 0x0543d00 _ZNK12Type_1cb00308typeInfoEv
// 0x0543d20 _ZN12Type_1cb003012registerSelfEv
// 0x05446c0 _Z6lockAsI12Type_1cb003011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05447f0 _ZNSt3__110shared_ptrI12Type_1cb0030ED2Ev
// 0x0544850 _ZN12Type_1cb003014staticTypeInfoEv
// 0x0548870 _ZNK15DerivedTypeInfoI12Type_1cb0030E9isDerivedEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab400 : Type_1cab3e8 {
    Type_1cab400() {}
    TYPE_INFO(Type_1cab400, Type_1cab3e8);
};

struct Type_1cb0030 : Type_1cab400 {
    Type_1cb0030();
    TYPE_INFO(Type_1cb0030, Type_1cab400);
    REGISTER_SELF(Type_1cb0030, NoList)
};

Type_1cb0030::Type_1cb0030() {}
