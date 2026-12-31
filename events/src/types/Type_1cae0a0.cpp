// 0x09260c0 _ZNK12Type_1cae0a06isTypeEPK8TypeInfo
// 0x0926250 _ZNK12Type_1cae0a08typeInfoEv
// 0x09262b0 _ZN12Type_1cae0a012registerSelfEv
// 0x0927a20 _Z6lockAsI12Type_1cae0a011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cae0a0 : Type_1cab3e8 {
    Type_1cae0a0();
    TYPE_INFO(Type_1cae0a0, Type_1cab3e8);
    REGISTER_SELF(Type_1cae0a0, NoList)
};

Type_1cae0a0::Type_1cae0a0() {}
