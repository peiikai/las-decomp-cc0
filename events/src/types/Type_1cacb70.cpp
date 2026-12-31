// 0x00d8cd0 _ZNK12Type_1cacb706isTypeEPK8TypeInfo
// 0x00d8e10 _ZNK12Type_1cacb708typeInfoEv
// 0x00d8e70 _ZN12Type_1cacb7012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacb70 : Type_1cab328 {
    Type_1cacb70();
    TYPE_INFO(Type_1cacb70, Type_1cab328);
    REGISTER_SELF(Type_1cacb70, NoList)
};

Type_1cacb70::Type_1cacb70() {}
