// 0x05a26d0 _ZNK12Type_1cb02e06isTypeEPK8TypeInfo
// 0x05a27c0 _ZNK12Type_1cb02e08typeInfoEv
// 0x05a2820 _ZN12Type_1cb02e012registerSelfEv
// 0x05a39b0 _Z6lockAsI12Type_1cb02e011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05a59c0 _ZNK15DerivedTypeInfoI12Type_1cb02f0E9isDerivedEPK8TypeInfo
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

struct Type_1cb02d0 : Type_1cab400 {
    Type_1cb02d0();
    TYPE_INFO(Type_1cb02d0, Type_1cab400);
};

struct Type_1cb02f0 : Type_1cb02d0 {
    Type_1cb02f0() {}
    TYPE_INFO(Type_1cb02f0, Type_1cb02d0);
};

struct Type_1cb02e0 : Type_1cb02f0 {
    Type_1cb02e0();
    TYPE_INFO(Type_1cb02e0, Type_1cb02f0);
    REGISTER_SELF(Type_1cb02e0, NoList)
};

Type_1cb02e0::Type_1cb02e0() {}
