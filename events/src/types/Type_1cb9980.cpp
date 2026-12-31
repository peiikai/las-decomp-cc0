// 0x0c666a0 _ZNK12Type_1cb99806isTypeEPK8TypeInfo
// 0x0c66830 _ZNK12Type_1cb99808typeInfoEv
// 0x0c66890 _ZN12Type_1cb998012registerSelfEv
// 0x0c6a160 _Z6lockAsI12Type_1cb998011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9980 : Type_1cab510 {
    Type_1cb9980();
    TYPE_INFO(Type_1cb9980, Type_1cab510);
    REGISTER_SELF(Type_1cb9980, NoList)
};

Type_1cb9980::Type_1cb9980() {}
