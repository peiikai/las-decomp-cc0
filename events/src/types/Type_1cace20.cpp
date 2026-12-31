// 0x0136e70 _ZNK12Type_1cace206isTypeEPK8TypeInfo
// 0x0136e80 _ZNK12Type_1cace208typeInfoEv
// 0x0136ea0 _ZN12Type_1cace2012registerSelfEv
// 0x0137c90 _Z6lockAsI12Type_1cace2011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0137dc0 _ZNSt3__110shared_ptrI12Type_1cace20ED2Ev
// 0x0137e20 _ZN12Type_1cace2014staticTypeInfoEv
// 0x0137ec0 _ZN12Type_1cace209checkTypeEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cace10 : Type_1cab348 {
    Type_1cace10();
    TYPE_INFO(Type_1cace10, Type_1cab348);
};

struct Type_1cace20 : Type_1cace10 {
    Type_1cace20();
    TYPE_INFO(Type_1cace20, Type_1cace10);
    REGISTER_SELF(Type_1cace20, NoList)
};

Type_1cace20::Type_1cace20() {}
