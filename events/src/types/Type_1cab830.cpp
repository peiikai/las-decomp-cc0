// 0x0091e30 _ZNK15DerivedTypeInfoI12Type_1cab830E9isDerivedEPK8TypeInfo
// 0x0091e80 _ZN12Type_1cab83014staticTypeInfoEv
// 0x07a2d70 _ZNK12Type_1cab8306isTypeEPK8TypeInfo
// 0x07a2ef0 _ZNK12Type_1cab8308typeInfoEv
// 0x07a2f10 _ZN12Type_1cab83012registerSelfEv
// 0x07a38b0 _Z6lockAsI12Type_1cab83011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x07a39e0 _ZNSt3__110shared_ptrI12Type_1cab830ED2Ev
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

struct Type_1cab830 : Type_1cab400 {
    Type_1cab830();
    TYPE_INFO(Type_1cab830, Type_1cab400);
    REGISTER_SELF(Type_1cab830, NoList)
};

Type_1cab830::Type_1cab830() {}
