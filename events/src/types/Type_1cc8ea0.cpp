// 0x104c4d0 _ZNK12Type_1cc8ea06isTypeEPK8TypeInfo
// 0x104c610 _ZNK12Type_1cc8ea08typeInfoEv
// 0x104c670 _ZN12Type_1cc8ea012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cc8ea0 : Type_1cab328 {
    Type_1cc8ea0();
    TYPE_INFO(Type_1cc8ea0, Type_1cab328);
    REGISTER_SELF(Type_1cc8ea0, NoList)
};

Type_1cc8ea0::Type_1cc8ea0() {}
