// 0x0fe4b60 _ZNK15DerivedTypeInfoI12Type_1cab208E9isDerivedEPK8TypeInfo
// 0x10372e0 _ZNK12Type_1cab2086isTypeEPK8TypeInfo
// 0x10373c0 _ZNK12Type_1cab2088typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab218 {
    Type_1cab218();
    TYPE_INFO_ROOT(Type_1cab218);
};

struct Type_1cab208 : Type_1cab218 {
    Type_1cab208();
    TYPE_INFO(Type_1cab208, Type_1cab218);
};

Type_1cab208::Type_1cab208() {}
