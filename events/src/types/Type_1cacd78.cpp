// 0x0127d60 _ZNK12Type_1cacd786isTypeEPK8TypeInfo
// 0x0127ef0 _ZNK12Type_1cacd788typeInfoEv
// 0x0127f50 _ZN12Type_1cacd7812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cacd78 : Type_1cab348 {
    Type_1cacd78();
    TYPE_INFO(Type_1cacd78, Type_1cab348);
    REGISTER_SELF(Type_1cacd78, NoList)
};

Type_1cacd78::Type_1cacd78() {}
