// 0x1084a40 _ZNK12Type_1ccef806isTypeEPK8TypeInfo
// 0x1084a90 _ZNK12Type_1ccef808typeInfoEv
// 0x1084bc0 _ZN12Type_1ccef8014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1ccef80 : Type_1cc3150 {
    Type_1ccef80();
    TYPE_INFO(Type_1ccef80, Type_1cc3150);
};

Type_1ccef80::Type_1ccef80() {}
