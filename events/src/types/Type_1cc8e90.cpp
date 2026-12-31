// 0x10422a0 _ZNK12Type_1cc8e906isTypeEPK8TypeInfo
// 0x10422f0 _ZNK12Type_1cc8e908typeInfoEv
// 0x1042560 _ZN12Type_1cc8e9014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc6f60 {
    Type_1cc6f60();
    TYPE_INFO_ROOT(Type_1cc6f60);
};

struct Type_1cc8e90 : Type_1cc6f60 {
    Type_1cc8e90();
    TYPE_INFO(Type_1cc8e90, Type_1cc6f60);
};

Type_1cc8e90::Type_1cc8e90() {}
