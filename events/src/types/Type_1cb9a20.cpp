// 0x0c78680 _ZNSt3__110shared_ptrI12Type_1cb9a20ED2Ev
// 0x0c794a0 _ZNK12Type_1cb9a206isTypeEPK8TypeInfo
// 0x0c795d0 _ZNK12Type_1cb9a208typeInfoEv
// 0x0c795f0 _ZN12Type_1cb9a2012registerSelfEv
// 0x0c7b220 _Z6lockAsI12Type_1cb9a2011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c7b350 _ZN12Type_1cb9a2014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9a20 : Type_1cab510 {
    Type_1cb9a20();
    TYPE_INFO(Type_1cb9a20, Type_1cab510);
    REGISTER_SELF(Type_1cb9a20, NoList)
};

Type_1cb9a20::Type_1cb9a20() {}
