// 0x0887440 _ZNK12Type_1cb28686isTypeEPK8TypeInfo
// 0x0887570 _ZNK12Type_1cb28688typeInfoEv
// 0x0887590 _ZN12Type_1cb286812registerSelfEv
// 0x0887c80 _Z6lockAsI12Type_1cb286811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0887db0 _ZN12Type_1cb286814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cb2868 : Type_1cab348 {
    Type_1cb2868();
    TYPE_INFO(Type_1cb2868, Type_1cab348);
    REGISTER_SELF(Type_1cb2868, NoList)
};

Type_1cb2868::Type_1cb2868() {}
