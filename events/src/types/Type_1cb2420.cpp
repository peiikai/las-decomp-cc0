// 0x081f050 _ZNK12Type_1cb24206isTypeEPK8TypeInfo
// 0x081f130 _ZNK12Type_1cb24208typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cb2420 : Type_1cab4d0 {
    Type_1cb2420();
    TYPE_INFO(Type_1cb2420, Type_1cab4d0);
};

Type_1cb2420::Type_1cb2420() {}
