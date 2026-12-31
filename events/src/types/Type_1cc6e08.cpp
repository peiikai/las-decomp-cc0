// 0x0fce920 _ZNK12Type_1cc6e086isTypeEPK8TypeInfo
// 0x0fce9b0 _ZNK12Type_1cc6e088typeInfoEv
// 0x0fcea20 _ZN12Type_1cc6e0814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cc6e08 : Type_1cab4d0 {
    Type_1cc6e08();
    TYPE_INFO(Type_1cc6e08, Type_1cab4d0);
};

Type_1cc6e08::Type_1cc6e08() {}
