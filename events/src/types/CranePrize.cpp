// 0x0051f50 _ZNSt3__110shared_ptrI10CranePrizeED2Ev
// 0x0056a10 _ZN10CranePrize14staticTypeInfoEv
// 0x013f290 _Z11createActorIL9ActorKind531E10CranePrizeENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x013f3d0 _ZN12ActorFactory6createI10CranePrizeEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x013f800 _Z9makeActorI10CranePrizeENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x013f8a0 _ZNSt3__110shared_ptrI10CranePrizeE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0140ae0 _ZNK10CranePrize6isTypeEPK8TypeInfo
// 0x0140c10 _ZNK10CranePrize8typeInfoEv
// 0x0140c30 _ZN10CranePrize12registerSelfEv
// 0x0140d00 _Z6lockAsI10CranePrize11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0144950 _ZNSt3__120__shared_ptr_emplaceI10CranePrizeNS_9allocatorIS1_EEED2Ev
// 0x0144980 _ZNSt3__120__shared_ptr_emplaceI10CranePrizeNS_9allocatorIS1_EEED0Ev
// 0x01449c0 _ZNSt3__120__shared_ptr_emplaceI10CranePrizeNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x01449d0 _ZNSt3__120__shared_ptr_emplaceI10CranePrizeNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct CranePrize : Type_1cab3e8 {
    CranePrize();
    explicit CranePrize(const ActorInit& init);  // 0x013f9d0
    TYPE_INFO(CranePrize, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~CranePrize() override;
    char _b0[0x2e0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::CranePrize, CranePrize>(const std::shared_ptr<Scene>&, const ActorParam*);

CranePrize::CranePrize() {}
DEFINE_REGISTER_SELF(CranePrize)
