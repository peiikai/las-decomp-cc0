// 0x0138e40 _ZNK12Type_1cace306isTypeEPK8TypeInfo
// 0x0138e50 _ZNK12Type_1cace308typeInfoEv
// 0x0138e70 _ZN12Type_1cace3012registerSelfEv
// 0x0139910 _Z6lockAsI12Type_1cace3011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0139a40 _ZNSt3__110shared_ptrI12Type_1cace30ED2Ev
// 0x0139aa0 _ZN12Type_1cace3014staticTypeInfoEv
// 0x0139af0 _ZN12Type_1cace309checkTypeEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cace10 : Type_1cab348 {
    Type_1cace10();
    TYPE_INFO(Type_1cace10, Type_1cab348);
};

struct Type_1cace30 : Type_1cace10 {
    Type_1cace30();
    TYPE_INFO(Type_1cace30, Type_1cace10);
    REGISTER_SELF(Type_1cace30, NoList)
};

Type_1cace30::Type_1cace30() {}
