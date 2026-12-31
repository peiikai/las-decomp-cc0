// 0x034bb10 _ZNK12Type_1caf0306isTypeEPK8TypeInfo
// 0x034bb20 _ZNK12Type_1caf0308typeInfoEv
// 0x034bb80 _ZN12Type_1caf03012registerSelfEv
// 0x034c520 _Z6lockAsI12Type_1caf03011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x034c680 _ZNSt3__110shared_ptrI12Type_1caf030ED2Ev
// 0x034c6e0 _ZN12Type_1caf0309checkTypeEPK8TypeInfo
// 0x0351c40 _ZNK15DerivedTypeInfoI12Type_1caf030E9isDerivedEPK8TypeInfo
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

struct Type_1caf030 : Type_1cab400 {
    Type_1caf030();
    TYPE_INFO(Type_1caf030, Type_1cab400);
    REGISTER_SELF(Type_1caf030, NoList)
};

Type_1caf030::Type_1caf030() {}
