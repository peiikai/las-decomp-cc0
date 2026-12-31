// 0x00c9330 _ZNK12Type_1cacb506isTypeEPK8TypeInfo
// 0x00c9470 _ZNK12Type_1cacb508typeInfoEv
// 0x00c94d0 _ZN12Type_1cacb5012registerSelfEv
// 0x00c9580 _Z6lockAsI12Type_1cacb5011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x00c96e0 _ZNSt3__110shared_ptrI12Type_1cacb50ED2Ev
// 0x00cc430 _ZNK15DerivedTypeInfoI12Type_1cacb50E9isDerivedEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacb50 : Type_1cab328 {
    Type_1cacb50();
    TYPE_INFO(Type_1cacb50, Type_1cab328);
    REGISTER_SELF(Type_1cacb50, NoList)
};

Type_1cacb50::Type_1cacb50() {}
