// 0x091a130 _ZNK12Type_1cb2e086isTypeEPK8TypeInfo
// 0x091a270 _ZNK12Type_1cb2e088typeInfoEv
// 0x091a2d0 _ZN12Type_1cb2e0812registerSelfEv
// 0x091acc0 _Z6lockAsI12Type_1cb2e0811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cb2e08 : Type_1cab328 {
    Type_1cb2e08();
    TYPE_INFO(Type_1cb2e08, Type_1cab328);
    REGISTER_SELF(Type_1cb2e08, NoList)
};

Type_1cb2e08::Type_1cb2e08() {}
