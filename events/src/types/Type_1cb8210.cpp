// 0x096b7a0 _ZNSt3__110shared_ptrI12Type_1cb8210ED2Ev
// 0x096bff0 _ZNK12Type_1cb82106isTypeEPK8TypeInfo
// 0x096c120 _ZNK12Type_1cb82108typeInfoEv
// 0x096c140 _ZN12Type_1cb821012registerSelfEv
// 0x096cda0 _Z6lockAsI12Type_1cb821011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x096ced0 _ZN12Type_1cb821014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8210 : Type_1cab510 {
    Type_1cb8210();
    TYPE_INFO(Type_1cb8210, Type_1cab510);
    REGISTER_SELF(Type_1cb8210, NoList)
};

Type_1cb8210::Type_1cb8210() {}
