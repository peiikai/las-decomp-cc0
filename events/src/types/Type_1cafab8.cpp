// 0x044c550 _ZNK12Type_1cafab86isTypeEPK8TypeInfo
// 0x044c6d0 _ZNK12Type_1cafab88typeInfoEv
// 0x044c6f0 _ZN12Type_1cafab812registerSelfEv
// 0x044d090 _Z6lockAsI12Type_1cafab811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x044d1c0 _ZNSt3__110shared_ptrI12Type_1cafab8ED2Ev
// 0x044d220 _ZN12Type_1cafab814staticTypeInfoEv
// 0x044fbf0 _ZNK15DerivedTypeInfoI12Type_1cafab8E9isDerivedEPK8TypeInfo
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

struct Type_1cafab8 : Type_1cab400 {
    Type_1cafab8();
    TYPE_INFO(Type_1cafab8, Type_1cab400);
    REGISTER_SELF(Type_1cafab8, NoList)
};

Type_1cafab8::Type_1cafab8() {}
