// 0x03aa5a0 _ZNK12Type_1caf4086isTypeEPK8TypeInfo
// 0x03aa690 _ZNK12Type_1caf4088typeInfoEv
// 0x03aa6f0 _ZN12Type_1caf40812registerSelfEv
// 0x03acfb0 _Z6lockAsI12Type_1caf40811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03ad3b0 _ZNK15DerivedTypeInfoI12Type_1caf418E9isDerivedEPK8TypeInfo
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

struct Type_1caf428 : Type_1cab400 {
    Type_1caf428();
    TYPE_INFO(Type_1caf428, Type_1cab400);
};

struct Type_1caf418 : Type_1caf428 {
    Type_1caf418() {}
    TYPE_INFO(Type_1caf418, Type_1caf428);
};

struct Type_1caf408 : Type_1caf418 {
    Type_1caf408();
    TYPE_INFO(Type_1caf408, Type_1caf418);
    REGISTER_SELF(Type_1caf408, NoList)
};

Type_1caf408::Type_1caf408() {}
