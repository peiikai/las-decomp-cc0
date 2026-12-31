// 0x0fc4960 _ZN12Type_1cc6dc814staticTypeInfoEv
// 0x0fc7760 _ZNK12Type_1cc6dc86isTypeEPK8TypeInfo
// 0x0fc77f0 _ZNK12Type_1cc6dc88typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cc6dc8 : Type_1cab4d0 {
    Type_1cc6dc8();
    TYPE_INFO(Type_1cc6dc8, Type_1cab4d0);
};

Type_1cc6dc8::Type_1cc6dc8() {}
