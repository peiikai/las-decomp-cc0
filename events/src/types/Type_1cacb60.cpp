// 0x00c9b10 _ZNK12Type_1cacb606isTypeEPK8TypeInfo
// 0x00c9ca0 _ZNK12Type_1cacb608typeInfoEv
// 0x00c9d00 _ZN12Type_1cacb6012registerSelfEv
// 0x00cc040 _Z6lockAsI12Type_1cacb6011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacb50 : Type_1cab328 {
    Type_1cacb50();
    TYPE_INFO(Type_1cacb50, Type_1cab328);
};

struct Type_1cacb60 : Type_1cacb50 {
    Type_1cacb60();
    TYPE_INFO(Type_1cacb60, Type_1cacb50);
    REGISTER_SELF(Type_1cacb60, NoList)
};

Type_1cacb60::Type_1cacb60() {}
