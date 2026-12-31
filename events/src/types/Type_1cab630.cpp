// 0x005b980 _ZNK15DerivedTypeInfoI12Type_1cab630E9isDerivedEPK8TypeInfo
// 0x0067b40 _ZNK12Type_1cab6306isTypeEPK8TypeInfo
// 0x0067d30 _ZNK12Type_1cab6308typeInfoEv
// 0x0067d90 _ZN12Type_1cab63012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab640 : Type_1cab3e8 {
    Type_1cab640();
    TYPE_INFO(Type_1cab640, Type_1cab3e8);
};

struct Type_1cab630 : Type_1cab640 {
    Type_1cab630();
    TYPE_INFO(Type_1cab630, Type_1cab640);
    REGISTER_SELF(Type_1cab630, NoList)
};

Type_1cab630::Type_1cab630() {}
