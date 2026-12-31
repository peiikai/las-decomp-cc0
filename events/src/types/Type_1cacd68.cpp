// 0x0124950 _ZNK12Type_1cacd686isTypeEPK8TypeInfo
// 0x0124a90 _ZNK12Type_1cacd688typeInfoEv
// 0x0124af0 _ZN12Type_1cacd6812registerSelfEv
// 0x0124d70 _Z6lockAsI12Type_1cacd6811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacd68 : Type_1cab328 {
    Type_1cacd68();
    TYPE_INFO(Type_1cacd68, Type_1cab328);
    REGISTER_SELF(Type_1cacd68, NoList)
};

Type_1cacd68::Type_1cacd68() {}
