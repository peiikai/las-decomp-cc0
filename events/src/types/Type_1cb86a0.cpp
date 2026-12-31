// 0x0a2cbd0 _ZNSt3__110shared_ptrI12Type_1cb86a0ED2Ev
// 0x0a2d540 _ZNK12Type_1cb86a06isTypeEPK8TypeInfo
// 0x0a2d670 _ZNK12Type_1cb86a08typeInfoEv
// 0x0a2d690 _ZN12Type_1cb86a012registerSelfEv
// 0x0a2de80 _Z6lockAsI12Type_1cb86a011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a2e630 _ZN12Type_1cb86a014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb86a0 : Type_1cab510 {
    Type_1cb86a0();
    TYPE_INFO(Type_1cb86a0, Type_1cab510);
    REGISTER_SELF(Type_1cb86a0, NoList)
};

Type_1cb86a0::Type_1cb86a0() {}
