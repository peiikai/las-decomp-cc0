// 0x0e54030 _ZNK12Type_1cc1af06isTypeEPK8TypeInfo
// 0x0e541c0 _ZNK12Type_1cc1af08typeInfoEv
// 0x0e54220 _ZN12Type_1cc1af012registerSelfEv
// 0x0e54f70 _Z6lockAsI12Type_1cc1af011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cc1af0 : Type_1cab348 {
    Type_1cc1af0();
    TYPE_INFO(Type_1cc1af0, Type_1cab348);
    REGISTER_SELF(Type_1cc1af0, NoList)
};

Type_1cc1af0::Type_1cc1af0() {}
