// 0x02bc5f0 _ZNK15DerivedTypeInfoI12Type_1caed30E9isDerivedEPK8TypeInfo
// 0x02bc640 _ZN12Type_1caed3014staticTypeInfoEv
// 0x03120e0 _ZNK12Type_1caed306isTypeEPK8TypeInfo
// 0x0312260 _ZNK12Type_1caed308typeInfoEv
// 0x0312280 _ZN12Type_1caed3012registerSelfEv
// 0x03124f0 _Z6lockAsI12Type_1caed3011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0312620 _ZNSt3__110shared_ptrI12Type_1caed30ED2Ev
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

struct Type_1caed30 : Type_1cab400 {
    Type_1caed30();
    TYPE_INFO(Type_1caed30, Type_1cab400);
    REGISTER_SELF(Type_1caed30, NoList)
};

Type_1caed30::Type_1caed30() {}
