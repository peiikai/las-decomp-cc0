// 0x0a497c0 _ZNSt3__110shared_ptrI12Type_1cb87b0ED2Ev
// 0x0a4a520 _ZNK12Type_1cb87b06isTypeEPK8TypeInfo
// 0x0a4a650 _ZNK12Type_1cb87b08typeInfoEv
// 0x0a4a670 _ZN12Type_1cb87b012registerSelfEv
// 0x0a4b9b0 _Z6lockAsI12Type_1cb87b011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a4bdc0 _ZN12Type_1cb87b014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb87b0 : Type_1cab510 {
    Type_1cb87b0();
    TYPE_INFO(Type_1cb87b0, Type_1cab510);
    REGISTER_SELF(Type_1cb87b0, NoList)
};

Type_1cb87b0::Type_1cb87b0() {}
