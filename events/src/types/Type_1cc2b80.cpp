// 0x0e53720 _ZNK12Type_1cc2b806isTypeEPK8TypeInfo
// 0x0e53810 _ZNK12Type_1cc2b808typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc1b30 {
    Type_1cc1b30() {}
    TYPE_INFO_ROOT(Type_1cc1b30);
};

struct Type_1cc1b20 : Type_1cc1b30 {
    Type_1cc1b20() {}
    TYPE_INFO(Type_1cc1b20, Type_1cc1b30);
};

struct Type_1cc2b80 : Type_1cc1b20 {
    Type_1cc2b80();
    TYPE_INFO(Type_1cc2b80, Type_1cc1b20);
};

Type_1cc2b80::Type_1cc2b80() {}
