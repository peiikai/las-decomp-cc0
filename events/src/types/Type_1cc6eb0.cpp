// 0x0fd6710 _ZNK12Type_1cc6eb06isTypeEPK8TypeInfo
// 0x0fd67f0 _ZNK12Type_1cc6eb08typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab218 {
    Type_1cab218();
    TYPE_INFO_ROOT(Type_1cab218);
};

struct Type_1cc6eb0 : Type_1cab218 {
    Type_1cc6eb0();
    TYPE_INFO(Type_1cc6eb0, Type_1cab218);
};

Type_1cc6eb0::Type_1cc6eb0() {}
