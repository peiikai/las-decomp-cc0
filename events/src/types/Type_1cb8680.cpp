// 0x0a2b360 _ZNK12Type_1cb86806isTypeEPK8TypeInfo
// 0x0a2b4f0 _ZNK12Type_1cb86808typeInfoEv
// 0x0a2b550 _ZN12Type_1cb868012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8680 : Type_1cab510 {
    Type_1cb8680();
    TYPE_INFO(Type_1cb8680, Type_1cab510);
    REGISTER_SELF(Type_1cb8680, NoList)
};

Type_1cb8680::Type_1cb8680() {}
