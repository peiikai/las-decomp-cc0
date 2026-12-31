// 0x0121890 _ZNK12Type_1cacd386isTypeEPK8TypeInfo
// 0x0121a20 _ZNK12Type_1cacd388typeInfoEv
// 0x0121a80 _ZN12Type_1cacd3812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cacd38 : Type_1cab348 {
    Type_1cacd38();
    TYPE_INFO(Type_1cacd38, Type_1cab348);
    REGISTER_SELF(Type_1cacd38, NoList)
};

Type_1cacd38::Type_1cacd38() {}
