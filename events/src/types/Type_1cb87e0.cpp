// 0x0a50360 _ZNSt3__110shared_ptrI12Type_1cb87e0ED2Ev
// 0x0a50df0 _ZNK12Type_1cb87e06isTypeEPK8TypeInfo
// 0x0a50f20 _ZNK12Type_1cb87e08typeInfoEv
// 0x0a50f40 _ZN12Type_1cb87e012registerSelfEv
// 0x0a51490 _Z6lockAsI12Type_1cb87e011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a55440 _ZN12Type_1cb87e014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb87e0 : Type_1cab510 {
    Type_1cb87e0();
    TYPE_INFO(Type_1cb87e0, Type_1cab510);
    REGISTER_SELF(Type_1cb87e0, NoList)
};

Type_1cb87e0::Type_1cb87e0() {}
