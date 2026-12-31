// 0x01329a0 _ZNK12Type_1cacdf06isTypeEPK8TypeInfo
// 0x0132ae0 _ZNK12Type_1cacdf08typeInfoEv
// 0x0132b40 _ZN12Type_1cacdf012registerSelfEv
// 0x0132dc0 _Z6lockAsI12Type_1cacdf011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacdf0 : Type_1cab328 {
    Type_1cacdf0();
    TYPE_INFO(Type_1cacdf0, Type_1cab328);
    REGISTER_SELF(Type_1cacdf0, NoList)
};

Type_1cacdf0::Type_1cacdf0() {}
