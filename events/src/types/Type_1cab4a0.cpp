// 0x0020c80 _ZNK15DerivedTypeInfoI12Type_1cab3b8E9isDerivedEPK8TypeInfo
// 0x00ee240 _ZNK15DerivedTypeInfoI12Type_1cab4a0E9isDerivedEPK8TypeInfo
// 0x10b58a0 _ZNK12Type_1cab4a06isTypeEPK8TypeInfo
// 0x10b5a90 _ZNK12Type_1cab4a08typeInfoEv
// 0x10b5af0 _ZN12Type_1cab4a012registerSelfEv
// 0x10b6a40 _Z6lockAsI12Type_1cab4a011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cab3b8 : Type_1cab348 {
    Type_1cab3b8() {}
    TYPE_INFO(Type_1cab3b8, Type_1cab348);
};

struct Type_1cab4a0 : Type_1cab3b8 {
    Type_1cab4a0();
    TYPE_INFO(Type_1cab4a0, Type_1cab3b8);
    REGISTER_SELF(Type_1cab4a0, NoList)
};

Type_1cab4a0::Type_1cab4a0() {}
