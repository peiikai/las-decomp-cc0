// 0x0190070 _ZNK15DerivedTypeInfoI12Type_1cae230E9isDerivedEPK8TypeInfo
// 0x01900c0 _ZN12Type_1cae23014staticTypeInfoEv
// 0x0507720 _ZNK12Type_1cae2306isTypeEPK8TypeInfo
// 0x05078a0 _ZNK12Type_1cae2308typeInfoEv
// 0x05078c0 _ZN12Type_1cae23012registerSelfEv
// 0x0508260 _Z6lockAsI12Type_1cae23011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0508390 _ZNSt3__110shared_ptrI12Type_1cae230ED2Ev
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

struct Type_1cae230 : Type_1cab400 {
    Type_1cae230();
    TYPE_INFO(Type_1cae230, Type_1cab400);
    REGISTER_SELF(Type_1cae230, NoList)
};

Type_1cae230::Type_1cae230() {}
