// 0x012e5b0 _ZNK12Type_1cacde06isTypeEPK8TypeInfo
// 0x012e6f0 _ZNK12Type_1cacde08typeInfoEv
// 0x012e750 _ZN12Type_1cacde012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacde0 : Type_1cab328 {
    Type_1cacde0();
    TYPE_INFO(Type_1cacde0, Type_1cab328);
    REGISTER_SELF(Type_1cacde0, NoList)
};

Type_1cacde0::Type_1cacde0() {}
