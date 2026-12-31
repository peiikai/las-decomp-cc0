// 0x0a443f0 _ZNK12Type_1cb87906isTypeEPK8TypeInfo
// 0x0a44580 _ZNK12Type_1cb87908typeInfoEv
// 0x0a445e0 _ZN12Type_1cb879012registerSelfEv
// 0x0a46130 _Z6lockAsI12Type_1cb879011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8790 : Type_1cab510 {
    Type_1cb8790();
    TYPE_INFO(Type_1cb8790, Type_1cab510);
    REGISTER_SELF(Type_1cb8790, NoList)
};

Type_1cb8790::Type_1cb8790() {}
