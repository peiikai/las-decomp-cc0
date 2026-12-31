// 0x0e0f5f0 _ZNK12Type_1cc1a206isTypeEPK8TypeInfo
// 0x0e0f780 _ZNK12Type_1cc1a208typeInfoEv
// 0x0e0f7e0 _ZN12Type_1cc1a2012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cc1a20 : Type_1cab510 {
    Type_1cc1a20();
    TYPE_INFO(Type_1cc1a20, Type_1cab510);
    REGISTER_SELF(Type_1cc1a20, NoList)
};

Type_1cc1a20::Type_1cc1a20() {}
