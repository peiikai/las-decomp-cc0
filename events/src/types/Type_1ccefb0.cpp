// 0x1085d10 _ZNK12Type_1ccefb06isTypeEPK8TypeInfo
// 0x1085d60 _ZNK12Type_1ccefb08typeInfoEv
// 0x1086120 _ZN12Type_1ccefb014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1ccefb0 : Type_1cc3150 {
    Type_1ccefb0();
    TYPE_INFO(Type_1ccefb0, Type_1cc3150);
};

Type_1ccefb0::Type_1ccefb0() {}
