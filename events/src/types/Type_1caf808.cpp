// 0x0420190 _ZNK12Type_1caf8086isTypeEPK8TypeInfo
// 0x0420310 _ZNK12Type_1caf8088typeInfoEv
// 0x0420330 _ZN12Type_1caf80812registerSelfEv
// 0x0420cd0 _Z6lockAsI12Type_1caf80811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0420e00 _ZNSt3__110shared_ptrI12Type_1caf808ED2Ev
// 0x0420e60 _ZN12Type_1caf80814staticTypeInfoEv
// 0x04232e0 _ZNK15DerivedTypeInfoI12Type_1caf808E9isDerivedEPK8TypeInfo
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

struct Type_1caf808 : Type_1cab400 {
    Type_1caf808();
    TYPE_INFO(Type_1caf808, Type_1cab400);
    REGISTER_SELF(Type_1caf808, NoList)
};

Type_1caf808::Type_1caf808() {}
