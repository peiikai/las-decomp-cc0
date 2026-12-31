// 0x01aa190 _ZNK12Type_1cae2b06isTypeEPK8TypeInfo
// 0x01aa280 _ZNK12Type_1cae2b08typeInfoEv
// 0x01aa2e0 _ZN12Type_1cae2b012registerSelfEv
// 0x01aa8b0 _Z6lockAsI12Type_1cae2b011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01ab110 _ZNK15DerivedTypeInfoI12Type_1cae2c0E9isDerivedEPK8TypeInfo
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

struct Type_1cae2a0 : Type_1cab400 {
    Type_1cae2a0();
    TYPE_INFO(Type_1cae2a0, Type_1cab400);
};

struct Type_1cae2c0 : Type_1cae2a0 {
    Type_1cae2c0() {}
    TYPE_INFO(Type_1cae2c0, Type_1cae2a0);
};

struct Type_1cae2b0 : Type_1cae2c0 {
    Type_1cae2b0();
    TYPE_INFO(Type_1cae2b0, Type_1cae2c0);
    REGISTER_SELF(Type_1cae2b0, NoList)
};

Type_1cae2b0::Type_1cae2b0() {}
