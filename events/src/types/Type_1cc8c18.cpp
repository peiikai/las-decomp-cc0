// 0x0fffdb0 _ZNK12Type_1cc8c186isTypeEPK8TypeInfo
// 0x0fffe00 _ZNK12Type_1cc8c188typeInfoEv
// 0x0ffffc0 _ZN12Type_1cc8c1814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8c18 : Type_1cc3150 {
    Type_1cc8c18();
    TYPE_INFO(Type_1cc8c18, Type_1cc3150);
};

Type_1cc8c18::Type_1cc8c18() {}
