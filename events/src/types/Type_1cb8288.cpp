// 0x0981e50 _ZNSt3__110shared_ptrI12Type_1cb8288ED2Ev
// 0x0983850 _ZNK12Type_1cb82886isTypeEPK8TypeInfo
// 0x0983980 _ZNK12Type_1cb82888typeInfoEv
// 0x09839a0 _ZN12Type_1cb828812registerSelfEv
// 0x0984450 _Z6lockAsI12Type_1cb828811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0984a40 _ZN12Type_1cb828814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8288 : Type_1cab510 {
    Type_1cb8288();
    TYPE_INFO(Type_1cb8288, Type_1cab510);
    REGISTER_SELF(Type_1cb8288, NoList)
};

Type_1cb8288::Type_1cb8288() {}
