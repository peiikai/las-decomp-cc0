// 0x001fa00 _ZNK15DerivedTypeInfoI12Type_1cab348E9isDerivedEPK8TypeInfo
// 0x0fab300 _Z6lockAsI12Type_1cab34811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0fb6160 _ZNK12Type_1cab3486isTypeEPK8TypeInfo
// 0x0fb62a0 _ZNK12Type_1cab3488typeInfoEv
// 0x0fb6300 _ZN12Type_1cab34812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
    REGISTER_SELF(Type_1cab348, NoList)
};

Type_1cab348::Type_1cab348() {}
