// 0x0226790 _ZNK15DerivedTypeInfoI12Type_1cae780E9isDerivedEPK8TypeInfo
// 0x02267e0 _ZN12Type_1cae78014staticTypeInfoEv
// 0x0226aa0 _ZNK12Type_1cae7806isTypeEPK8TypeInfo
// 0x0226c70 _ZNK12Type_1cae7808typeInfoEv
// 0x0226c90 _ZN12Type_1cae78012registerSelfEv
// 0x0226e70 _Z6lockAsI12Type_1cae78011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0226fa0 _ZNSt3__110shared_ptrI12Type_1cae780ED2Ev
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

struct Type_1cab4a0 : Type_1cab3b8 {
    Type_1cab4a0();
    TYPE_INFO(Type_1cab4a0, Type_1cab3b8);
};

struct Type_1cae780 : Type_1cab4a0 {
    Type_1cae780();
    TYPE_INFO(Type_1cae780, Type_1cab4a0);
    REGISTER_SELF(Type_1cae780, NoList)
};

Type_1cae780::Type_1cae780() {}
