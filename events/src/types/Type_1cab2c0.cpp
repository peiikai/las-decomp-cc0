// 0x07eaea0 _ZNK15DerivedTypeInfoI12Type_1cab2c0E9isDerivedEPK8TypeInfo
// 0x08325a0 _ZNK12Type_1cab2c06isTypeEPK8TypeInfo
// 0x0832680 _ZNK12Type_1cab2c08typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab238 {
    Type_1cab238();
    TYPE_INFO_ROOT(Type_1cab238);
};

struct Type_1cab2c0 : Type_1cab238 {
    Type_1cab2c0();
    TYPE_INFO(Type_1cab2c0, Type_1cab238);
};

Type_1cab2c0::Type_1cab2c0() {}
