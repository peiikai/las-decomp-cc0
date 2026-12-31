// 0x0a32a10 _ZNSt3__110shared_ptrI12Type_1cb8700ED2Ev
// 0x0a33b40 _ZNK12Type_1cb87006isTypeEPK8TypeInfo
// 0x0a33c70 _ZNK12Type_1cb87008typeInfoEv
// 0x0a33c90 _ZN12Type_1cb870012registerSelfEv
// 0x0a34010 _Z6lockAsI12Type_1cb870011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a36e20 _ZN12Type_1cb870014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8700 : Type_1cab510 {
    Type_1cb8700();
    TYPE_INFO(Type_1cb8700, Type_1cab510);
    REGISTER_SELF(Type_1cb8700, NoList)
};

Type_1cb8700::Type_1cb8700() {}
