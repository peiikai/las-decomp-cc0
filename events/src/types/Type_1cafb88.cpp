// 0x046f5b0 _ZNK12Type_1cafb886isTypeEPK8TypeInfo
// 0x046f730 _ZNK12Type_1cafb888typeInfoEv
// 0x046f750 _ZN12Type_1cafb8812registerSelfEv
// 0x04700f0 _Z6lockAsI12Type_1cafb8811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0470220 _ZNSt3__110shared_ptrI12Type_1cafb88ED2Ev
// 0x0470280 _ZN12Type_1cafb8814staticTypeInfoEv
// 0x04731d0 _ZNK15DerivedTypeInfoI12Type_1cafb88E9isDerivedEPK8TypeInfo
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

struct Type_1cafb88 : Type_1cab400 {
    Type_1cafb88();
    TYPE_INFO(Type_1cafb88, Type_1cab400);
    REGISTER_SELF(Type_1cafb88, NoList)
};

Type_1cafb88::Type_1cafb88() {}
