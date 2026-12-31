// 0x09c4320 _ZNSt3__110shared_ptrI12Type_1cb8460ED2Ev
// 0x09c4b70 _ZNK12Type_1cb84606isTypeEPK8TypeInfo
// 0x09c4ca0 _ZNK12Type_1cb84608typeInfoEv
// 0x09c4cc0 _ZN12Type_1cb846012registerSelfEv
// 0x09c5040 _Z6lockAsI12Type_1cb846011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09c6090 _ZN12Type_1cb846014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8460 : Type_1cab510 {
    Type_1cb8460();
    TYPE_INFO(Type_1cb8460, Type_1cab510);
    REGISTER_SELF(Type_1cb8460, NoList)
};

Type_1cb8460::Type_1cb8460() {}
