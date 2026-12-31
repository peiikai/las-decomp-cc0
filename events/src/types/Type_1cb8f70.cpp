// 0x0b21ce0 _ZNSt3__110shared_ptrI12Type_1cb8f70ED2Ev
// 0x0b227f0 _ZNK12Type_1cb8f706isTypeEPK8TypeInfo
// 0x0b22920 _ZNK12Type_1cb8f708typeInfoEv
// 0x0b22940 _ZN12Type_1cb8f7012registerSelfEv
// 0x0b23090 _Z6lockAsI12Type_1cb8f7011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b231c0 _ZN12Type_1cb8f7014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8f70 : Type_1cab510 {
    Type_1cb8f70();
    TYPE_INFO(Type_1cb8f70, Type_1cab510);
    REGISTER_SELF(Type_1cb8f70, NoList)
};

Type_1cb8f70::Type_1cb8f70() {}
