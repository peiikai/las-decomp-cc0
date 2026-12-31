// 0x02a3d40 _ZNK15DerivedTypeInfoI12Type_1caecb8E9isDerivedEPK8TypeInfo
// 0x02a3d90 _ZN12Type_1caecb814staticTypeInfoEv
// 0x02b5920 _ZNK12Type_1caecb86isTypeEPK8TypeInfo
// 0x02b5aa0 _ZNK12Type_1caecb88typeInfoEv
// 0x02b5ac0 _ZN12Type_1caecb812registerSelfEv
// 0x02b5b70 _Z6lockAsI12Type_1caecb811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x02b5ca0 _ZNSt3__110shared_ptrI12Type_1caecb8ED2Ev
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

struct Type_1caecb8 : Type_1cab400 {
    Type_1caecb8();
    TYPE_INFO(Type_1caecb8, Type_1cab400);
    REGISTER_SELF(Type_1caecb8, NoList)
};

Type_1caecb8::Type_1caecb8() {}
