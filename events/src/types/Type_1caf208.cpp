// 0x0371920 _ZNK15DerivedTypeInfoI12Type_1caf208E9isDerivedEPK8TypeInfo
// 0x0371970 _ZN12Type_1caf20814staticTypeInfoEv
// 0x03755f0 _ZNK12Type_1caf2086isTypeEPK8TypeInfo
// 0x0375770 _ZNK12Type_1caf2088typeInfoEv
// 0x0375790 _ZN12Type_1caf20812registerSelfEv
// 0x0375840 _Z6lockAsI12Type_1caf20811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0375970 _ZNSt3__110shared_ptrI12Type_1caf208ED2Ev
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

struct Type_1caf208 : Type_1cab400 {
    Type_1caf208();
    TYPE_INFO(Type_1caf208, Type_1cab400);
    REGISTER_SELF(Type_1caf208, NoList)
};

Type_1caf208::Type_1caf208() {}
