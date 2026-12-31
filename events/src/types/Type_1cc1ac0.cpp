// 0x0e33e20 _ZNSt3__110shared_ptrI12Type_1cc1ac0ED2Ev
// 0x0e34420 _ZNK12Type_1cc1ac06isTypeEPK8TypeInfo
// 0x0e34550 _ZNK12Type_1cc1ac08typeInfoEv
// 0x0e34570 _ZN12Type_1cc1ac012registerSelfEv
// 0x0e35230 _Z6lockAsI12Type_1cc1ac011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0e35360 _ZN12Type_1cc1ac014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cc1ac0 : Type_1cab510 {
    Type_1cc1ac0();
    TYPE_INFO(Type_1cc1ac0, Type_1cab510);
    REGISTER_SELF(Type_1cc1ac0, NoList)
};

Type_1cc1ac0::Type_1cc1ac0() {}
