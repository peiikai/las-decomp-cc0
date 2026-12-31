// 0x013b9a0 _ZNK12Type_1cab7f06isTypeEPK8TypeInfo
// 0x013bae0 _ZNK12Type_1cab7f08typeInfoEv
// 0x013bb40 _ZN12Type_1cab7f012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab7f0 : Type_1cab328 {
    Type_1cab7f0();
    TYPE_INFO(Type_1cab7f0, Type_1cab328);
    REGISTER_SELF(Type_1cab7f0, NoList)
};

Type_1cab7f0::Type_1cab7f0() {}
