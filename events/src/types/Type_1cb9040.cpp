// 0x0b51110 _ZNK12Type_1cb90406isTypeEPK8TypeInfo
// 0x0b512a0 _ZNK12Type_1cb90408typeInfoEv
// 0x0b51300 _ZN12Type_1cb904012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9040 : Type_1cab510 {
    Type_1cb9040();
    TYPE_INFO(Type_1cb9040, Type_1cab510);
    REGISTER_SELF(Type_1cb9040, NoList)
};

Type_1cb9040::Type_1cb9040() {}
