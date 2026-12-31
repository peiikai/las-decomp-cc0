// 0x047e090 _ZNK15DerivedTypeInfoI12Type_1cafc30E9isDerivedEPK8TypeInfo
// 0x047e0e0 _ZN12Type_1cafc3014staticTypeInfoEv
// 0x0494ae0 _ZNK12Type_1cafc306isTypeEPK8TypeInfo
// 0x0494c60 _ZNK12Type_1cafc308typeInfoEv
// 0x0494c80 _ZN12Type_1cafc3012registerSelfEv
// 0x0494d30 _Z6lockAsI12Type_1cafc3011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0494e60 _ZNSt3__110shared_ptrI12Type_1cafc30ED2Ev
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

struct Type_1cafc30 : Type_1cab400 {
    Type_1cafc30();
    TYPE_INFO(Type_1cafc30, Type_1cab400);
    REGISTER_SELF(Type_1cafc30, NoList)
};

Type_1cafc30::Type_1cafc30() {}
