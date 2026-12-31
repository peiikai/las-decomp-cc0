// 0x102a150 _ZNK12Type_1cc8d386isTypeEPK8TypeInfo
// 0x102a290 _ZNK12Type_1cc8d388typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc6ec0 {
    Type_1cc6ec0();
    TYPE_INFO_ROOT(Type_1cc6ec0);
};

struct Type_1cc8b78 : Type_1cc6ec0 {
    Type_1cc8b78();
    TYPE_INFO(Type_1cc8b78, Type_1cc6ec0);
};

struct Type_1cc8d38 : Type_1cc8b78 {
    Type_1cc8d38();
    TYPE_INFO(Type_1cc8d38, Type_1cc8b78);
};

Type_1cc8d38::Type_1cc8d38() {}
