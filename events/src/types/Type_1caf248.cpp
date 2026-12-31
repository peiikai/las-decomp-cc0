// 0x0377f70 _ZNK12Type_1caf2486isTypeEPK8TypeInfo
// 0x03780f0 _ZNK12Type_1caf2488typeInfoEv
// 0x0378110 _ZN12Type_1caf24812registerSelfEv
// 0x0378ab0 _Z6lockAsI12Type_1caf24811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0378be0 _ZNSt3__110shared_ptrI12Type_1caf248ED2Ev
// 0x0378c40 _ZN12Type_1caf24814staticTypeInfoEv
// 0x037c140 _ZNK15DerivedTypeInfoI12Type_1caf248E9isDerivedEPK8TypeInfo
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

struct Type_1caf248 : Type_1cab400 {
    Type_1caf248();
    TYPE_INFO(Type_1caf248, Type_1cab400);
    REGISTER_SELF(Type_1caf248, NoList)
};

Type_1caf248::Type_1caf248() {}
