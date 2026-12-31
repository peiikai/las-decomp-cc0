// 0x003f880 _ZNK15DerivedTypeInfoI12Type_1cab510E9isDerivedEPK8TypeInfo
// 0x0947a10 _ZNK12Type_1cab5106isTypeEPK8TypeInfo
// 0x0947b50 _ZNK12Type_1cab5108typeInfoEv
// 0x0947bb0 _ZN12Type_1cab51012registerSelfEv
// 0x0959210 _Z6lockAsI12Type_1cab51011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
    REGISTER_SELF(Type_1cab510, NoList)
};

Type_1cab510::Type_1cab510() {}
