// 0x0582990 _ZNK12Type_1cb02206isTypeEPK8TypeInfo
// 0x0582b10 _ZNK12Type_1cb02208typeInfoEv
// 0x0582b30 _ZN12Type_1cb022012registerSelfEv
// 0x05834d0 _Z6lockAsI12Type_1cb022011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0583600 _ZNSt3__110shared_ptrI12Type_1cb0220ED2Ev
// 0x0583660 _ZN12Type_1cb022014staticTypeInfoEv
// 0x05864b0 _ZNK15DerivedTypeInfoI12Type_1cb0220E9isDerivedEPK8TypeInfo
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

struct Type_1cb0220 : Type_1cab400 {
    Type_1cb0220();
    TYPE_INFO(Type_1cb0220, Type_1cab400);
    REGISTER_SELF(Type_1cb0220, NoList)
};

Type_1cb0220::Type_1cb0220() {}
