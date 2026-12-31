// 0x0a2fd80 _ZNSt3__110shared_ptrI12Type_1cb86c0ED2Ev
// 0x0a30820 _ZNK12Type_1cb86c06isTypeEPK8TypeInfo
// 0x0a30950 _ZNK12Type_1cb86c08typeInfoEv
// 0x0a30970 _ZN12Type_1cb86c012registerSelfEv
// 0x0a30f20 _Z6lockAsI12Type_1cb86c011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a31530 _ZN12Type_1cb86c014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb86c0 : Type_1cab510 {
    Type_1cb86c0();
    TYPE_INFO(Type_1cb86c0, Type_1cab510);
    REGISTER_SELF(Type_1cb86c0, NoList)
};

Type_1cb86c0::Type_1cb86c0() {}
