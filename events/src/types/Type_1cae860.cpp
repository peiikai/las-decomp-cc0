// 0x024bef0 _ZNK12Type_1cae8606isTypeEPK8TypeInfo
// 0x024bf00 _ZNK12Type_1cae8608typeInfoEv
// 0x024bf60 _ZN12Type_1cae86012registerSelfEv
// 0x024c900 _Z6lockAsI12Type_1cae86011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x024ca60 _ZNSt3__110shared_ptrI12Type_1cae860ED2Ev
// 0x024cac0 _ZN12Type_1cae8609checkTypeEPK8TypeInfo
// 0x02513b0 _ZNK15DerivedTypeInfoI12Type_1cae860E9isDerivedEPK8TypeInfo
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

struct Type_1cae860 : Type_1cab400 {
    Type_1cae860();
    TYPE_INFO(Type_1cae860, Type_1cab400);
    REGISTER_SELF(Type_1cae860, NoList)
};

Type_1cae860::Type_1cae860() {}
