// 0x07eadf0 _ZN12Type_1cb229814staticTypeInfoEv
// 0x082f9c0 _ZNK12Type_1cb22986isTypeEPK8TypeInfo
// 0x082faa0 _ZNK12Type_1cb22988typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab238 {
    Type_1cab238();
    TYPE_INFO_ROOT(Type_1cab238);
};

struct Type_1cab2c0 : Type_1cab238 {
    Type_1cab2c0();
    TYPE_INFO(Type_1cab2c0, Type_1cab238);
};

struct Type_1cb2298 : Type_1cab2c0 {
    Type_1cb2298();
    TYPE_INFO(Type_1cb2298, Type_1cab2c0);
};

Type_1cb2298::Type_1cb2298() {}
