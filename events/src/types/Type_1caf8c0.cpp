// 0x04296f0 _ZNK12Type_1caf8c06isTypeEPK8TypeInfo
// 0x0429870 _ZNK12Type_1caf8c08typeInfoEv
// 0x0429890 _ZN12Type_1caf8c012registerSelfEv
// 0x042a230 _Z6lockAsI12Type_1caf8c011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x042a360 _ZNSt3__110shared_ptrI12Type_1caf8c0ED2Ev
// 0x042a3c0 _ZN12Type_1caf8c014staticTypeInfoEv
// 0x04311f0 _ZNK15DerivedTypeInfoI12Type_1caf8c0E9isDerivedEPK8TypeInfo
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

struct Type_1caf8c0 : Type_1cab400 {
    Type_1caf8c0();
    TYPE_INFO(Type_1caf8c0, Type_1cab400);
    REGISTER_SELF(Type_1caf8c0, NoList)
};

Type_1caf8c0::Type_1caf8c0() {}
