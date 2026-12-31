// 0x020e050 _ZNSt3__110shared_ptrI12Type_1cae770ED2Ev
// 0x0225f90 _ZNK12Type_1cae7706isTypeEPK8TypeInfo
// 0x0225fa0 _ZNK12Type_1cae7708typeInfoEv
// 0x0225fc0 _ZN12Type_1cae77012registerSelfEv
// 0x0226610 _Z6lockAsI12Type_1cae77011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0226740 _ZN12Type_1cae77014staticTypeInfoEv
// 0x0226830 _ZN12Type_1cae7709checkTypeEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cab3b8 : Type_1cab348 {
    Type_1cab3b8() {}
    TYPE_INFO(Type_1cab3b8, Type_1cab348);
};

struct Type_1cab4a0 : Type_1cab3b8 {
    Type_1cab4a0();
    TYPE_INFO(Type_1cab4a0, Type_1cab3b8);
};

struct Type_1cae780 : Type_1cab4a0 {
    Type_1cae780();
    TYPE_INFO(Type_1cae780, Type_1cab4a0);
};

struct Type_1cae770 : Type_1cae780 {
    Type_1cae770();
    TYPE_INFO(Type_1cae770, Type_1cae780);
    REGISTER_SELF(Type_1cae770, NoList)
};

Type_1cae770::Type_1cae770() {}
