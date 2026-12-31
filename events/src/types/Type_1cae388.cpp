// 0x01c0c50 _ZNK15DerivedTypeInfoI12Type_1cae388E9isDerivedEPK8TypeInfo
// 0x01c0ca0 _ZN12Type_1cae38814staticTypeInfoEv
// 0x01c5490 _ZNK12Type_1cae3886isTypeEPK8TypeInfo
// 0x01c5610 _ZNK12Type_1cae3888typeInfoEv
// 0x01c5630 _ZN12Type_1cae38812registerSelfEv
// 0x01c56e0 _Z6lockAsI12Type_1cae38811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01c5810 _ZNSt3__110shared_ptrI12Type_1cae388ED2Ev
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab400 : Type_1cab3e8 {
    Type_1cab400() {}
    TYPE_INFO(Type_1cab400, Type_1cab3e8);
};

struct Type_1cae388 : Type_1cab400 {
    Type_1cae388();
    TYPE_INFO(Type_1cae388, Type_1cab400);
    REGISTER_SELF(Type_1cae388, NoList)
};

Type_1cae388::Type_1cae388() {}
