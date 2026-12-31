// 0x0bc5890 _ZNSt3__110shared_ptrI12Type_1cb9358ED2Ev
// 0x0bc60e0 _ZNK12Type_1cb93586isTypeEPK8TypeInfo
// 0x0bc6210 _ZNK12Type_1cb93588typeInfoEv
// 0x0bc6230 _ZN12Type_1cb935812registerSelfEv
// 0x0bc7160 _Z6lockAsI12Type_1cb935811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0bc7290 _ZN12Type_1cb935814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9358 : Type_1cab510 {
    Type_1cb9358();
    TYPE_INFO(Type_1cb9358, Type_1cab510);
    REGISTER_SELF(Type_1cb9358, NoList)
};

Type_1cb9358::Type_1cb9358() {}
