// 0x02bcfe0 _ZNK15DerivedTypeInfoI12Type_1caed90E9isDerivedEPK8TypeInfo
// 0x02bd030 _ZN12Type_1caed9014staticTypeInfoEv
// 0x02c83e0 _ZNK12Type_1caed906isTypeEPK8TypeInfo
// 0x02c8560 _ZNK12Type_1caed908typeInfoEv
// 0x02c8580 _ZN12Type_1caed9012registerSelfEv
// 0x02c8630 _Z6lockAsI12Type_1caed9011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x02c8760 _ZNSt3__110shared_ptrI12Type_1caed90ED2Ev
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

struct Type_1caed90 : Type_1cab400 {
    Type_1caed90();
    TYPE_INFO(Type_1caed90, Type_1cab400);
    REGISTER_SELF(Type_1caed90, NoList)
};

Type_1caed90::Type_1caed90() {}
