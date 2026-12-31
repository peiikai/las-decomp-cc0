// 0x012d8d0 _ZNK12Type_1cacdb86isTypeEPK8TypeInfo
// 0x012da10 _ZNK12Type_1cacdb88typeInfoEv
// 0x012da70 _ZN12Type_1cacdb812registerSelfEv
// 0x012db50 _Z6lockAsI12Type_1cacdb811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacdb8 : Type_1cab328 {
    Type_1cacdb8();
    TYPE_INFO(Type_1cacdb8, Type_1cab328);
    REGISTER_SELF(Type_1cacdb8, NoList)
};

Type_1cacdb8::Type_1cacdb8() {}
