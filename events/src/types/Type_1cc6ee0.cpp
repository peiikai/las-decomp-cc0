// 0x0fd7540 _ZNK15DerivedTypeInfoI12Type_1cc6ee0E9isDerivedEPK8TypeInfo
// 0x0fd7590 _ZN12Type_1cc6ee014staticTypeInfoEv
// 0x0fdbda0 _ZNK12Type_1cc6ee06isTypeEPK8TypeInfo
// 0x0fdbdf0 _ZNK12Type_1cc6ee08typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc6ef0 {
    Type_1cc6ef0();
    TYPE_INFO_ROOT(Type_1cc6ef0);
};

struct Type_1cc6ee0 : Type_1cc6ef0 {
    Type_1cc6ee0();
    TYPE_INFO(Type_1cc6ee0, Type_1cc6ef0);
};

Type_1cc6ee0::Type_1cc6ee0() {}
