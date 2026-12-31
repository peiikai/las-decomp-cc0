// 0x012b150 _ZNK12Type_1cacd986isTypeEPK8TypeInfo
// 0x012b2e0 _ZNK12Type_1cacd988typeInfoEv
// 0x012b340 _ZN12Type_1cacd9812registerSelfEv
// 0x012b420 _Z6lockAsI12Type_1cacd9811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cacd98 : Type_1cab348 {
    Type_1cacd98();
    TYPE_INFO(Type_1cacd98, Type_1cab348);
    REGISTER_SELF(Type_1cacd98, NoList)
};

Type_1cacd98::Type_1cacd98() {}
