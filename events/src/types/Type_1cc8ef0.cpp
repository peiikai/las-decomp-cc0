// 0x1056310 _ZNK12Type_1cc8ef06isTypeEPK8TypeInfo
// 0x1056450 _ZNK12Type_1cc8ef08typeInfoEv
// 0x10564b0 _ZN12Type_1cc8ef012registerSelfEv
// 0x1056590 _Z6lockAsI12Type_1cc8ef011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cc8ef0 : Type_1cab328 {
    Type_1cc8ef0();
    TYPE_INFO(Type_1cc8ef0, Type_1cab328);
    REGISTER_SELF(Type_1cc8ef0, NoList)
};

Type_1cc8ef0::Type_1cc8ef0() {}
