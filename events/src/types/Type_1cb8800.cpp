// 0x0a56c50 _ZNSt3__110shared_ptrI12Type_1cb8800ED2Ev
// 0x0a574a0 _ZNK12Type_1cb88006isTypeEPK8TypeInfo
// 0x0a575d0 _ZNK12Type_1cb88008typeInfoEv
// 0x0a575f0 _ZN12Type_1cb880012registerSelfEv
// 0x0a59f50 _Z6lockAsI12Type_1cb880011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a5a080 _ZN12Type_1cb880014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8800 : Type_1cab510 {
    Type_1cb8800();
    TYPE_INFO(Type_1cb8800, Type_1cab510);
    REGISTER_SELF(Type_1cb8800, NoList)
};

Type_1cb8800::Type_1cb8800() {}
