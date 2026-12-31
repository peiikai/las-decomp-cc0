// 0x0e52910 _ZNK12Type_1cc2b606isTypeEPK8TypeInfo
// 0x0e52a00 _ZNK12Type_1cc2b608typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc1b30 {
    Type_1cc1b30() {}
    TYPE_INFO_ROOT(Type_1cc1b30);
};

struct Type_1cc1b20 : Type_1cc1b30 {
    Type_1cc1b20() {}
    TYPE_INFO(Type_1cc1b20, Type_1cc1b30);
};

struct Type_1cc2b60 : Type_1cc1b20 {
    Type_1cc2b60();
    TYPE_INFO(Type_1cc2b60, Type_1cc1b20);
};

Type_1cc2b60::Type_1cc2b60() {}
