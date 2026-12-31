// 0x1084cc0 _ZNK12Type_1ccef906isTypeEPK8TypeInfo
// 0x1084d10 _ZNK12Type_1ccef908typeInfoEv
// 0x10850c0 _ZN12Type_1ccef9014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1ccef90 : Type_1cc3150 {
    Type_1ccef90();
    TYPE_INFO(Type_1ccef90, Type_1cc3150);
};

Type_1ccef90::Type_1ccef90() {}
