// 0x02c78f0 _ZNK15DerivedTypeInfoI12Type_1caedb0E9isDerivedEPK8TypeInfo
// 0x078eea0 _ZNK12Type_1caeda06isTypeEPK8TypeInfo
// 0x078ef90 _ZNK12Type_1caeda08typeInfoEv
// 0x078eff0 _ZN12Type_1caeda012registerSelfEv
// 0x078f700 _Z6lockAsI12Type_1caeda011SceneObjectENSt3__110shared_ptrIT_EERT0_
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

struct Type_1caedc0 : Type_1cab400 {
    Type_1caedc0();
    TYPE_INFO(Type_1caedc0, Type_1cab400);
};

struct Type_1caedb0 : Type_1caedc0 {
    Type_1caedb0() {}
    TYPE_INFO(Type_1caedb0, Type_1caedc0);
};

struct Type_1caeda0 : Type_1caedb0 {
    Type_1caeda0();
    TYPE_INFO(Type_1caeda0, Type_1caedb0);
    REGISTER_SELF(Type_1caeda0, NoList)
};

Type_1caeda0::Type_1caeda0() {}
