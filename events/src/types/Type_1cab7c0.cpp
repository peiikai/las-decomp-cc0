// 0x00850a0 _ZNK12Type_1cab7c06isTypeEPK8TypeInfo
// 0x0085230 _ZNK12Type_1cab7c08typeInfoEv
// 0x0085290 _ZN12Type_1cab7c012registerSelfEv
// 0x0086600 _Z6lockAsI12Type_1cab7c011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab7c0 : Type_1cab3e8 {
    Type_1cab7c0();
    TYPE_INFO(Type_1cab7c0, Type_1cab3e8);
    REGISTER_SELF(Type_1cab7c0, NoList)
};

Type_1cab7c0::Type_1cab7c0() {}
