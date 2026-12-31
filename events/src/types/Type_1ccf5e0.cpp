// 0x10afbf0 _ZNK12Type_1ccf5e06isTypeEPK8TypeInfo
// 0x10afc80 _ZNK12Type_1ccf5e08typeInfoEv
// 0x10afe00 _ZN12Type_1ccf5e014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1ccf5e0 : Type_1cab4d0 {
    Type_1ccf5e0();
    TYPE_INFO(Type_1ccf5e0, Type_1cab4d0);
};

Type_1ccf5e0::Type_1ccf5e0() {}
