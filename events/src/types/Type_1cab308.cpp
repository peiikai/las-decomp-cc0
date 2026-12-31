// 0x0e3bf80 _ZNK12Type_1cab3086isTypeEPK8TypeInfo
// 0x0e3c0c0 _ZNK12Type_1cab3088typeInfoEv
// 0x0e3c120 _ZN12Type_1cab30812registerSelfEv
// 0x0e3c390 _Z6lockAsI12Type_1cab30811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab308 : Type_1cab328 {
    Type_1cab308();
    TYPE_INFO(Type_1cab308, Type_1cab328);
    REGISTER_SELF(Type_1cab308, NoList)
};

Type_1cab308::Type_1cab308() {}
