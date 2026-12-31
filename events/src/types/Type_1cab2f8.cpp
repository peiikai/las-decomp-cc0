// 0x1050880 _ZNK15DerivedTypeInfoI12Type_1cab2f8E9isDerivedEPK8TypeInfo
// 0x105b2d0 _ZNK12Type_1cab2f86isTypeEPK8TypeInfo
// 0x105b460 _ZNK12Type_1cab2f88typeInfoEv
// 0x105b4c0 _ZN12Type_1cab2f812registerSelfEv
// 0x105ba00 _Z6lockAsI12Type_1cab2f811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cab2f8 : Type_1cab348 {
    Type_1cab2f8();
    TYPE_INFO(Type_1cab2f8, Type_1cab348);
    REGISTER_SELF(Type_1cab2f8, NoList)
};

Type_1cab2f8::Type_1cab2f8() {}
