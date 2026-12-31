// 0x0021470 _Z6lockAsI12Type_1cab3c811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0022490 _ZNK15DerivedTypeInfoI12Type_1cab3c8E9isDerivedEPK8TypeInfo
// 0x0fa82c0 _ZNK12Type_1cab3c86isTypeEPK8TypeInfo
// 0x0fa83a0 _ZNK12Type_1cab3c88typeInfoEv
// 0x0fa8400 _ZN12Type_1cab3c812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
    REGISTER_SELF(Type_1cab3c8, NoList)
};

Type_1cab3c8::Type_1cab3c8() {}
