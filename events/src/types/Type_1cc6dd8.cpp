// 0x0fca4a0 _ZNK12Type_1cc6dd86isTypeEPK8TypeInfo
// 0x0fca530 _ZNK12Type_1cc6dd88typeInfoEv
// 0x0fca5a0 _ZN12Type_1cc6dd814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cc6dd8 : Type_1cab4d0 {
    Type_1cc6dd8();
    TYPE_INFO(Type_1cc6dd8, Type_1cab4d0);
};

Type_1cc6dd8::Type_1cc6dd8() {}
