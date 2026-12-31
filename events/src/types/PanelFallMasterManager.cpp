// 0x0cff200 _Z11createActorIL9ActorKind588E22PanelFallMasterManagerENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0cff340 _ZN12ActorFactory6createI22PanelFallMasterManagerEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0cff770 _ZNSt3__110shared_ptrI22PanelFallMasterManagerED2Ev
// 0x0cff7d0 _Z9makeActorI22PanelFallMasterManagerENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0cff9f0 _ZNK22PanelFallMasterManager6isTypeEPK8TypeInfo
// 0x0cffb20 _ZNK22PanelFallMasterManager8typeInfoEv
// 0x0cffb40 _ZN22PanelFallMasterManager12registerSelfEv
// 0x0d00c80 _ZN22PanelFallMasterManager14staticTypeInfoEv
// 0x0d00d30 _Z6lockAsI22PanelFallMasterManager11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0d00e60 _ZNSt3__120__shared_ptr_emplaceI22PanelFallMasterManagerNS_9allocatorIS1_EEED2Ev
// 0x0d00e90 _ZNSt3__120__shared_ptr_emplaceI22PanelFallMasterManagerNS_9allocatorIS1_EEED0Ev
// 0x0d00ed0 _ZNSt3__120__shared_ptr_emplaceI22PanelFallMasterManagerNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0d00ee0 _ZNSt3__120__shared_ptr_emplaceI22PanelFallMasterManagerNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct PanelFallMasterManager final : Type_1cab3e8 {
    PanelFallMasterManager();
    explicit PanelFallMasterManager(const ActorInit& init);
    TYPE_INFO(PanelFallMasterManager, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~PanelFallMasterManager() override;
    char _b0[0x200];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::PanelFallMasterManager, PanelFallMasterManager>(const std::shared_ptr<Scene>&, const ActorParam*);

PanelFallMasterManager::PanelFallMasterManager() {}
DEFINE_REGISTER_SELF(PanelFallMasterManager)
