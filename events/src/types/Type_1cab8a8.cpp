// 0x0093df0 _ZNK15DerivedTypeInfoI12Type_1cab8a8E9isDerivedEPK8TypeInfo
// 0x07bdd90 _ZN12Type_1cab8a89checkTypeEPK8TypeInfo
// 0x07c1c30 _ZNK12Type_1cab8a86isTypeEPK8TypeInfo
// 0x07c1c40 _ZNK12Type_1cab8a88typeInfoEv
// 0x07c1ca0 _ZN12Type_1cab8a812registerSelfEv
// 0x07c1d50 _Z6lockAsI12Type_1cab8a811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x07c1eb0 _ZNSt3__110shared_ptrI12Type_1cab8a8ED2Ev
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

struct Type_1cab8a8 : Type_1cab400 {
    Type_1cab8a8();
    TYPE_INFO(Type_1cab8a8, Type_1cab400);
    REGISTER_SELF(Type_1cab8a8, NoList)
};

Type_1cab8a8::Type_1cab8a8() {}
