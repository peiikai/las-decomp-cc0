// 0x0fd9630 _ZNK12Type_1cc6ed06isTypeEPK8TypeInfo
// 0x0fd96e0 _ZNK12Type_1cc6ed08typeInfoEv
// 0x0ff9280 _ZNK15DerivedTypeInfoI12Type_1cc6ed0E9isDerivedEPK8TypeInfo
#include "util/TypeInfo.h"

struct Type_1cc6ef0 {
    Type_1cc6ef0();
    TYPE_INFO_ROOT(Type_1cc6ef0);
};

struct Type_1cc6ee0 : Type_1cc6ef0 {
    Type_1cc6ee0();
    TYPE_INFO(Type_1cc6ee0, Type_1cc6ef0);
};

struct Type_1cc6ed0 : Type_1cc6ee0 {
    Type_1cc6ed0();
    TYPE_INFO(Type_1cc6ed0, Type_1cc6ee0);
};

Type_1cc6ed0::Type_1cc6ed0() {}
