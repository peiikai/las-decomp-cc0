// 0x0bc3f00 _Z11createActorIL9ActorKind277E11ObjIceBlockENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0bc4040 _ZN12ActorFactory6createI11ObjIceBlockEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0bc4470 _ZNSt3__110shared_ptrI11ObjIceBlockED2Ev
// 0x0bc44d0 _Z9makeActorI11ObjIceBlockENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0bc4570 _ZNSt3__110shared_ptrI11ObjIceBlockE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0bc4cf0 _ZNK11ObjIceBlock6isTypeEPK8TypeInfo
// 0x0bc4e20 _ZNK11ObjIceBlock8typeInfoEv
// 0x0bc4e40 _ZN11ObjIceBlock12registerSelfEv
// 0x0bc5130 _Z6lockAsI11ObjIceBlock11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0bc5260 _ZN10UpdateList3addI11ObjIceBlockEEvRKNSt3__110shared_ptrIT_EE
// 0x0bc53a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjIceBlockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0bc53c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjIceBlockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0bc5400 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjIceBlockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0bc5460 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjIceBlockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0bc54a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjIceBlockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0bc54b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjIceBlockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0bc54e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjIceBlockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0bc5600 _ZN11ObjIceBlock14staticTypeInfoEv
// 0x0bc72e0 _ZNSt3__120__shared_ptr_emplaceI11ObjIceBlockNS_9allocatorIS1_EEED2Ev
// 0x0bc7310 _ZNSt3__120__shared_ptr_emplaceI11ObjIceBlockNS_9allocatorIS1_EEED0Ev
// 0x0bc7350 _ZNSt3__120__shared_ptr_emplaceI11ObjIceBlockNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0bc7360 _ZNSt3__120__shared_ptr_emplaceI11ObjIceBlockNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"
#include "game/StateMachine.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

class Owner_0bc5530;
struct ObjIceBlock : Type_1cab3e8 {
    ObjIceBlock();
    explicit ObjIceBlock(const ActorInit& init);  // 0x0bc46a0
    TYPE_INFO(ObjIceBlock, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjIceBlock() override;
    char _b0[0x200];
    StateMachine<Owner_0bc5530, 2> mStates;  // 0x2b0
    void update() { mStates.update(); }
    char _end[0x110 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjIceBlock, ObjIceBlock>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjIceBlock::ObjIceBlock() {}
DEFINE_REGISTER_SELF(ObjIceBlock)
