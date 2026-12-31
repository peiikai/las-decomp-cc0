// 0x025f090 _ZNK15DerivedTypeInfoI12Type_1cae940E9isDerivedEPK8TypeInfo
// 0x025f0e0 _ZN12Type_1cae94014staticTypeInfoEv
// 0x0261f00 _ZNK12Type_1cae9406isTypeEPK8TypeInfo
// 0x0262080 _ZNK12Type_1cae9408typeInfoEv
// 0x02620a0 _ZN12Type_1cae94012registerSelfEv
// 0x0262370 _Z6lockAsI12Type_1cae94011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x02624a0 _ZNSt3__110shared_ptrI12Type_1cae940ED2Ev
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

struct Type_1cae940 : Type_1cab400 {
    Type_1cae940();
    TYPE_INFO(Type_1cae940, Type_1cab400);
    REGISTER_SELF(Type_1cae940, NoList)
};

Type_1cae940::Type_1cae940() {}
