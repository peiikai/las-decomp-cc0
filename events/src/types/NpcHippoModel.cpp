// 0x09cbe20 _Z11createActorIL9ActorKind370E13NpcHippoModelENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x09cbf60 _ZN12ActorFactory6createI13NpcHippoModelEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x09cc390 _ZNSt3__110shared_ptrI13NpcHippoModelED2Ev
// 0x09cc3f0 _Z9makeActorI13NpcHippoModelENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x09ccaf0 _ZNK13NpcHippoModel6isTypeEPK8TypeInfo
// 0x09ccc20 _ZNK13NpcHippoModel8typeInfoEv
// 0x09ccc40 _ZN13NpcHippoModel12registerSelfEv
// 0x09ccd10 _Z6lockAsI13NpcHippoModel11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09cce40 _ZN13NpcHippoModel14staticTypeInfoEv
// 0x09ce400 _ZNSt3__120__shared_ptr_emplaceI13NpcHippoModelNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x09ce410 _ZNSt3__120__shared_ptr_emplaceI13NpcHippoModelNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcHippoModel : Type_1cab3e8 {
    NpcHippoModel();
    explicit NpcHippoModel(const ActorInit& init);
    TYPE_INFO(NpcHippoModel, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcHippoModel() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcHippoModel, NpcHippoModel>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcHippoModel::NpcHippoModel() {}
DEFINE_REGISTER_SELF(NpcHippoModel)
