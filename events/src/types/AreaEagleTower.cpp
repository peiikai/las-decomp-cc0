// 0x0062680 _Z11createActorIL9ActorKind582E14AreaEagleTowerENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x00627c0 _ZN12ActorFactory6createI14AreaEagleTowerEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0062bf0 _ZNSt3__110shared_ptrI14AreaEagleTowerED2Ev
// 0x0062c50 _Z9makeActorI14AreaEagleTowerENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0063660 _ZNK14AreaEagleTower6isTypeEPK8TypeInfo
// 0x0063790 _ZNK14AreaEagleTower8typeInfoEv
// 0x00637b0 _ZN14AreaEagleTower12registerSelfEv
// 0x0063860 _Z6lockAsI14AreaEagleTower11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0063990 _ZN14AreaEagleTower14staticTypeInfoEv
// 0x0064650 _ZNSt3__120__shared_ptr_emplaceI14AreaEagleTowerNS_9allocatorIS1_EEED2Ev
// 0x0064680 _ZNSt3__120__shared_ptr_emplaceI14AreaEagleTowerNS_9allocatorIS1_EEED0Ev
// 0x00646c0 _ZNSt3__120__shared_ptr_emplaceI14AreaEagleTowerNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x00646d0 _ZNSt3__120__shared_ptr_emplaceI14AreaEagleTowerNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct AreaEagleTower final : Type_1cab3e8 {
    AreaEagleTower();
    explicit AreaEagleTower(const ActorInit& init);
    TYPE_INFO(AreaEagleTower, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~AreaEagleTower() override;
    char _b0[0x220];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::AreaEagleTower, AreaEagleTower>(const std::shared_ptr<Scene>&, const ActorParam*);

AreaEagleTower::AreaEagleTower() {}
DEFINE_REGISTER_SELF(AreaEagleTower)
