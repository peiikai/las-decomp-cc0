// 0x01295c0 _ZNK12Type_1cacd886isTypeEPK8TypeInfo
// 0x0129700 _ZNK12Type_1cacd888typeInfoEv
// 0x0129760 _ZN12Type_1cacd8812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacd88 : Type_1cab328 {
    Type_1cacd88();
    TYPE_INFO(Type_1cacd88, Type_1cab328);
    REGISTER_SELF(Type_1cacd88, NoList)
};

Type_1cacd88::Type_1cacd88() {}
