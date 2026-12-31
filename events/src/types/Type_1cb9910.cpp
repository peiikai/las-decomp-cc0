// 0x0c51200 _ZNSt3__110shared_ptrI12Type_1cb9910ED2Ev
// 0x0c54330 _ZNK12Type_1cb99106isTypeEPK8TypeInfo
// 0x0c544b0 _ZNK12Type_1cb99108typeInfoEv
// 0x0c544d0 _ZN12Type_1cb991012registerSelfEv
// 0x0c545f0 _Z6lockAsI12Type_1cb991011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c54720 _ZN12Type_1cb991014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacb50 : Type_1cab328 {
    Type_1cacb50();
    TYPE_INFO(Type_1cacb50, Type_1cab328);
};

struct Type_1cb9458 : Type_1cacb50 {
    Type_1cb9458();
    TYPE_INFO(Type_1cb9458, Type_1cacb50);
};

struct Type_1cb9910 : Type_1cb9458 {
    Type_1cb9910();
    TYPE_INFO(Type_1cb9910, Type_1cb9458);
    REGISTER_SELF(Type_1cb9910, NoList)
};

Type_1cb9910::Type_1cb9910() {}
