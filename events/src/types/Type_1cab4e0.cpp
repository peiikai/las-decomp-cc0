// 0x003e1f0 _ZNK12Type_1cab4e06isTypeEPK8TypeInfo
// 0x003e330 _ZNK12Type_1cab4e08typeInfoEv
// 0x003e390 _ZN12Type_1cab4e012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab4e0 : Type_1cab328 {
    Type_1cab4e0();
    TYPE_INFO(Type_1cab4e0, Type_1cab328);
    REGISTER_SELF(Type_1cab4e0, NoList)
};

Type_1cab4e0::Type_1cab4e0() {}
