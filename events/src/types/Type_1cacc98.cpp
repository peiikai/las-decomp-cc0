// 0x00e8e90 _Z6lockAsI12Type_1cacc9811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x00e9dd0 _ZNK12Type_1cacc986isTypeEPK8TypeInfo
// 0x00e9f60 _ZNK12Type_1cacc988typeInfoEv
// 0x00e9fc0 _ZN12Type_1cacc9812registerSelfEv
// 0x0c03850 _ZNK15DerivedTypeInfoI12Type_1cacc98E9isDerivedEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cacc98 : Type_1cab348 {
    Type_1cacc98();
    TYPE_INFO(Type_1cacc98, Type_1cab348);
    REGISTER_SELF(Type_1cacc98, NoList)
};

Type_1cacc98::Type_1cacc98() {}
