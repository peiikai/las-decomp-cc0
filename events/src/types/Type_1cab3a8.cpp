// 0x0020bf0 _ZNK15DerivedTypeInfoI12Type_1cab3a8E9isDerivedEPK8TypeInfo
// 0x10bb440 _ZNK12Type_1cab3a86isTypeEPK8TypeInfo
// 0x10bb630 _ZNK12Type_1cab3a88typeInfoEv
// 0x10bb690 _ZN12Type_1cab3a812registerSelfEv
// 0x10bc7c0 _Z6lockAsI12Type_1cab3a811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cab3b8 : Type_1cab348 {
    Type_1cab3b8() {}
    TYPE_INFO(Type_1cab3b8, Type_1cab348);
};

struct Type_1cab3a8 : Type_1cab3b8 {
    Type_1cab3a8();
    TYPE_INFO(Type_1cab3a8, Type_1cab3b8);
    REGISTER_SELF(Type_1cab3a8, NoList)
};

Type_1cab3a8::Type_1cab3a8() {}
