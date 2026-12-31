// 0x0c09850 _ZNK12Type_1cb95686isTypeEPK8TypeInfo
// 0x0c099e0 _ZNK12Type_1cb95688typeInfoEv
// 0x0c09a40 _ZN12Type_1cb956812registerSelfEv
// 0x0c0a0c0 _Z6lockAsI12Type_1cb956811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9568 : Type_1cab510 {
    Type_1cb9568();
    TYPE_INFO(Type_1cb9568, Type_1cab510);
    REGISTER_SELF(Type_1cb9568, NoList)
};

Type_1cb9568::Type_1cb9568() {}
