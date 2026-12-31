// 0x08dd590 _ZNK12Type_1cb2b906isTypeEPK8TypeInfo
// 0x08dd720 _ZNK12Type_1cb2b908typeInfoEv
// 0x08dd780 _ZN12Type_1cb2b9012registerSelfEv
// 0x08de410 _Z6lockAsI12Type_1cb2b9011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cb2b90 : Type_1cab348 {
    Type_1cb2b90();
    TYPE_INFO(Type_1cb2b90, Type_1cab348);
    REGISTER_SELF(Type_1cb2b90, NoList)
};

Type_1cb2b90::Type_1cb2b90() {}
