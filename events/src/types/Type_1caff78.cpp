// 0x051c120 _ZNK12Type_1caff786isTypeEPK8TypeInfo
// 0x051c130 _ZNK12Type_1caff788typeInfoEv
// 0x051c190 _ZN12Type_1caff7812registerSelfEv
// 0x051cb30 _Z6lockAsI12Type_1caff7811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x051cc90 _ZNSt3__110shared_ptrI12Type_1caff78ED2Ev
// 0x051ccf0 _ZN12Type_1caff789checkTypeEPK8TypeInfo
// 0x0522f40 _ZNK15DerivedTypeInfoI12Type_1caff78E9isDerivedEPK8TypeInfo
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
    REGISTER_SELF(Type_1caff78, NoList)
};

Type_1caff78::Type_1caff78() {}
