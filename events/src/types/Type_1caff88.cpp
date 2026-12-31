// 0x0522010 _ZNK12Type_1caff886isTypeEPK8TypeInfo
// 0x0522100 _ZNK12Type_1caff888typeInfoEv
// 0x0522160 _ZN12Type_1caff8812registerSelfEv
// 0x05225e0 _Z6lockAsI12Type_1caff8811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0522eb0 _ZNK15DerivedTypeInfoI12Type_1caff98E9isDerivedEPK8TypeInfo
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

struct Type_1caff78 : Type_1cab400 {
    Type_1caff78();
    TYPE_INFO(Type_1caff78, Type_1cab400);
};

struct Type_1caff98 : Type_1caff78 {
    Type_1caff98() {}
    TYPE_INFO(Type_1caff98, Type_1caff78);
};

struct Type_1caff88 : Type_1caff98 {
    Type_1caff88();
    TYPE_INFO(Type_1caff88, Type_1caff98);
    REGISTER_SELF(Type_1caff88, NoList)
};

Type_1caff88::Type_1caff88() {}
