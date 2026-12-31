// 0x10c7260 _ZNK12Type_1cab6f06isTypeEPK8TypeInfo
// 0x10c7340 _ZNK12Type_1cab6f08typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab5d0 {
    Type_1cab5d0();
    TYPE_INFO_ROOT(Type_1cab5d0);
};

struct Type_1cab6f0 : Type_1cab5d0 {
    Type_1cab6f0();
    TYPE_INFO(Type_1cab6f0, Type_1cab5d0);
};

Type_1cab6f0::Type_1cab6f0() {}
