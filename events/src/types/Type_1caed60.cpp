// 0x02bce50 _ZNK15DerivedTypeInfoI12Type_1caed60E9isDerivedEPK8TypeInfo
// 0x02bcea0 _ZN12Type_1caed6014staticTypeInfoEv
// 0x02f7e40 _ZNK12Type_1caed606isTypeEPK8TypeInfo
// 0x02f7fc0 _ZNK12Type_1caed608typeInfoEv
// 0x02f7fe0 _ZN12Type_1caed6012registerSelfEv
// 0x02f8470 _Z6lockAsI12Type_1caed6011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x02f85a0 _ZNSt3__110shared_ptrI12Type_1caed60ED2Ev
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

struct Type_1caed60 : Type_1cab400 {
    Type_1caed60();
    TYPE_INFO(Type_1caed60, Type_1cab400);
    REGISTER_SELF(Type_1caed60, NoList)
};

Type_1caed60::Type_1caed60() {}
