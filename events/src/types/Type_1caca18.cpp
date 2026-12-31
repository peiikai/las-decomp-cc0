// 0x00bbac0 _ZNK15DerivedTypeInfoI12Type_1caca18E9isDerivedEPK8TypeInfo
// 0x00bcf50 _ZNK12Type_1caca186isTypeEPK8TypeInfo
// 0x00bd0e0 _ZNK12Type_1caca188typeInfoEv
// 0x00bd140 _ZN12Type_1caca1812registerSelfEv
// 0x00bd220 _Z6lockAsI12Type_1caca1811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1caca18 : Type_1cab348 {
    Type_1caca18();
    TYPE_INFO(Type_1caca18, Type_1cab348);
    REGISTER_SELF(Type_1caca18, NoList)
};

Type_1caca18::Type_1caca18() {}
