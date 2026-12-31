// 0x0fdb0f0 _ZN12Type_1cc6f5014staticTypeInfoEv
// 0x1005a10 _ZNK12Type_1cc6f506isTypeEPK8TypeInfo
// 0x1005a60 _ZNK12Type_1cc6f508typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc6f50 : Type_1cc3150 {
    Type_1cc6f50();
    TYPE_INFO(Type_1cc6f50, Type_1cc3150);
};

Type_1cc6f50::Type_1cc6f50() {}
