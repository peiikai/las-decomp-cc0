// 0x0a14680 _ZNK12Type_1cb85e06isTypeEPK8TypeInfo
// 0x0a14810 _ZNK12Type_1cb85e08typeInfoEv
// 0x0a14870 _ZN12Type_1cb85e012registerSelfEv
// 0x0a15820 _Z6lockAsI12Type_1cb85e011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb85e0 : Type_1cab510 {
    Type_1cb85e0();
    TYPE_INFO(Type_1cb85e0, Type_1cab510);
    REGISTER_SELF(Type_1cb85e0, NoList)
};

Type_1cb85e0::Type_1cb85e0() {}
