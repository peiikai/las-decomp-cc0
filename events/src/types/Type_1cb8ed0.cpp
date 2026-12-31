// 0x0b122b0 _ZNK12Type_1cb8ed06isTypeEPK8TypeInfo
// 0x0b12440 _ZNK12Type_1cb8ed08typeInfoEv
// 0x0b124a0 _ZN12Type_1cb8ed012registerSelfEv
// 0x0b14f30 _Z6lockAsI12Type_1cb8ed011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8ed0 : Type_1cab510 {
    Type_1cb8ed0();
    TYPE_INFO(Type_1cb8ed0, Type_1cab510);
    REGISTER_SELF(Type_1cb8ed0, NoList)
};

Type_1cb8ed0::Type_1cb8ed0() {}
