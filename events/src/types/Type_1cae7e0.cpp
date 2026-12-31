// 0x0237c80 _ZNK12Type_1cae7e06isTypeEPK8TypeInfo
// 0x0237d70 _ZNK12Type_1cae7e08typeInfoEv
// 0x0237dd0 _ZN12Type_1cae7e012registerSelfEv
// 0x0238990 _Z6lockAsI12Type_1cae7e011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0239270 _ZNK15DerivedTypeInfoI12Type_1cae7f0E9isDerivedEPK8TypeInfo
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

struct Type_1cae7d0 : Type_1cab400 {
    Type_1cae7d0();
    TYPE_INFO(Type_1cae7d0, Type_1cab400);
};

struct Type_1cae7f0 : Type_1cae7d0 {
    Type_1cae7f0() {}
    TYPE_INFO(Type_1cae7f0, Type_1cae7d0);
};

struct Type_1cae7e0 : Type_1cae7f0 {
    Type_1cae7e0();
    TYPE_INFO(Type_1cae7e0, Type_1cae7f0);
    REGISTER_SELF(Type_1cae7e0, NoList)
};

Type_1cae7e0::Type_1cae7e0() {}
