// 0x0064e20 _ZNK12Type_1cab6906isTypeEPK8TypeInfo
// 0x0064fb0 _ZNK12Type_1cab6908typeInfoEv
// 0x0065010 _ZN12Type_1cab69012registerSelfEv
// 0x00650f0 _Z6lockAsI12Type_1cab69011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x00906f0 _ZNK15DerivedTypeInfoI12Type_1cab690E9isDerivedEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab690 : Type_1cab3e8 {
    Type_1cab690();
    TYPE_INFO(Type_1cab690, Type_1cab3e8);
    REGISTER_SELF(Type_1cab690, NoList)
};

Type_1cab690::Type_1cab690() {}
