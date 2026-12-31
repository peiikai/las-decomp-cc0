// 0x0173b90 _ZNK15DerivedTypeInfoI12Type_1cadfb8E9isDerivedEPK8TypeInfo
// 0x0cc3d00 _ZNK12Type_1cadfb86isTypeEPK8TypeInfo
// 0x0cc3e90 _ZNK12Type_1cadfb88typeInfoEv
// 0x0cc3ef0 _ZN12Type_1cadfb812registerSelfEv
// 0x0cc4960 _Z6lockAsI12Type_1cadfb811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cadfb8 : Type_1cab3e8 {
    Type_1cadfb8();
    TYPE_INFO(Type_1cadfb8, Type_1cab3e8);
    REGISTER_SELF(Type_1cadfb8, NoList)
};

Type_1cadfb8::Type_1cadfb8() {}
