// 0x0a1ced0 _ZNK12Type_1cb86206isTypeEPK8TypeInfo
// 0x0a1d060 _ZNK12Type_1cb86208typeInfoEv
// 0x0a1d0c0 _ZN12Type_1cb862012registerSelfEv
// 0x0a1dd90 _Z6lockAsI12Type_1cb862011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8620 : Type_1cab510 {
    Type_1cb8620();
    TYPE_INFO(Type_1cb8620, Type_1cab510);
    REGISTER_SELF(Type_1cb8620, NoList)
};

Type_1cb8620::Type_1cb8620() {}
