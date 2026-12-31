// 0x102a4b0 _ZNK12Type_1cc8d486isTypeEPK8TypeInfo
// 0x102a500 _ZNK12Type_1cc8d488typeInfoEv
// 0x102a550 _ZN12Type_1cc8d4814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc6f60 {
    Type_1cc6f60();
    TYPE_INFO_ROOT(Type_1cc6f60);
};

struct Type_1cc8d48 : Type_1cc6f60 {
    Type_1cc8d48();
    TYPE_INFO(Type_1cc8d48, Type_1cc6f60);
};

Type_1cc8d48::Type_1cc8d48() {}
