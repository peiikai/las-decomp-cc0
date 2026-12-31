// 0x10c4510 _ZNK12Type_1cab5c06isTypeEPK8TypeInfo
// 0x10c45f0 _ZNK12Type_1cab5c08typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab5d0 {
    Type_1cab5d0();
    TYPE_INFO_ROOT(Type_1cab5d0);
};

struct Type_1cab5c0 : Type_1cab5d0 {
    Type_1cab5c0();
    TYPE_INFO(Type_1cab5c0, Type_1cab5d0);
};

Type_1cab5c0::Type_1cab5c0() {}
