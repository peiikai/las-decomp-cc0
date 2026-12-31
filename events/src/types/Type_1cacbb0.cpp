// 0x00e6e30 _ZNK12Type_1cacbb06isTypeEPK8TypeInfo
// 0x00e6f70 _ZNK12Type_1cacbb08typeInfoEv
// 0x00e6fd0 _ZN12Type_1cacbb012registerSelfEv
// 0x00e70b0 _Z6lockAsI12Type_1cacbb011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacbb0 : Type_1cab328 {
    Type_1cacbb0();
    TYPE_INFO(Type_1cacbb0, Type_1cab328);
    REGISTER_SELF(Type_1cacbb0, NoList)
};

Type_1cacbb0::Type_1cacbb0() {}
