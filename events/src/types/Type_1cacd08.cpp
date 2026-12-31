// 0x011e0b0 _ZNK12Type_1cacd086isTypeEPK8TypeInfo
// 0x011e1f0 _ZNK12Type_1cacd088typeInfoEv
// 0x011e250 _ZN12Type_1cacd0812registerSelfEv
// 0x011fff0 _Z6lockAsI12Type_1cacd0811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacd08 : Type_1cab328 {
    Type_1cacd08();
    TYPE_INFO(Type_1cacd08, Type_1cab328);
    REGISTER_SELF(Type_1cacd08, NoList)
};

Type_1cacd08::Type_1cacd08() {}
