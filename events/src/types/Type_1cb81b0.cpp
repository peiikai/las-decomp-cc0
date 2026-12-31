// 0x09cfba0 _ZNK12Type_1cb81b06isTypeEPK8TypeInfo
// 0x09cfd30 _ZNK12Type_1cb81b08typeInfoEv
// 0x09cfd90 _ZN12Type_1cb81b012registerSelfEv
// 0x09d0710 _Z6lockAsI12Type_1cb81b011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb81b0 : Type_1cab3e8 {
    Type_1cb81b0();
    TYPE_INFO(Type_1cb81b0, Type_1cab3e8);
    REGISTER_SELF(Type_1cb81b0, NoList)
};

Type_1cb81b0::Type_1cb81b0() {}
