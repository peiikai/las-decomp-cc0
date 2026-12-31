// 0x0d08bc0 _ZNK12Type_1cbae486isTypeEPK8TypeInfo
// 0x0d08d40 _ZNK12Type_1cbae488typeInfoEv
// 0x0d08d60 _ZN12Type_1cbae4812registerSelfEv
// 0x0d09700 _Z6lockAsI12Type_1cbae4811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0d09830 _ZNSt3__110shared_ptrI12Type_1cbae48ED2Ev
// 0x0d09890 _ZN12Type_1cbae4814staticTypeInfoEv
// 0x0d0b560 _ZNK15DerivedTypeInfoI12Type_1cbae48E9isDerivedEPK8TypeInfo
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

struct Type_1cbae48 : Type_1cab400 {
    Type_1cbae48();
    TYPE_INFO(Type_1cbae48, Type_1cab400);
    REGISTER_SELF(Type_1cbae48, NoList)
};

Type_1cbae48::Type_1cbae48() {}
