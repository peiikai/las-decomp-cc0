// 0x08fa8c0 _ZNK12Type_1cb28086isTypeEPK8TypeInfo
// 0x08faa50 _ZNK12Type_1cb28088typeInfoEv
// 0x08faab0 _ZN12Type_1cb280812registerSelfEv
// 0x08fad50 _Z6lockAsI12Type_1cb280811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb2808 : Type_1cab3e8 {
    Type_1cb2808();
    TYPE_INFO(Type_1cb2808, Type_1cab3e8);
    REGISTER_SELF(Type_1cb2808, NoList)
};

Type_1cb2808::Type_1cb2808() {}
