// 0x0516470 _ZNK12Type_1caff486isTypeEPK8TypeInfo
// 0x0516560 _ZNK12Type_1caff488typeInfoEv
// 0x05165c0 _ZN12Type_1caff4812registerSelfEv
// 0x0517310 _Z6lockAsI12Type_1caff4811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0517880 _ZNK15DerivedTypeInfoI12Type_1caff58E9isDerivedEPK8TypeInfo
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

struct Type_1caff68 : Type_1cab400 {
    Type_1caff68();
    TYPE_INFO(Type_1caff68, Type_1cab400);
};

struct Type_1caff58 : Type_1caff68 {
    Type_1caff58() {}
    TYPE_INFO(Type_1caff58, Type_1caff68);
};

struct Type_1caff48 : Type_1caff58 {
    Type_1caff48();
    TYPE_INFO(Type_1caff48, Type_1caff58);
    REGISTER_SELF(Type_1caff48, NoList)
};

Type_1caff48::Type_1caff48() {}
