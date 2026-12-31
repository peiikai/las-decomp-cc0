// build: lto GpuObject.cpp
// level: O3
// The lists of calls of the graphics system.
#include "engine/CallList.h"
#include "engine/EffectPasses.h"
#include "engine/GraphicsFrame.h"
#include "engine/PrimitiveRenderer.h"
#include "engine/RenderPass.h"
#include "engine/RenderTargets.h"

namespace engine {

// The first list.
// OPEN 0x10013e0 _ZN6engine8CallListImJPNS_13CommandBufferEEE3addERKmRKNSt3__18functionIFNS6_6futureIvEES2_EEEi: lost with __release_shared 1000 6
// 0x10016f0 _ZNSt3__112__hash_tableImNS_4hashImEENS_8equal_toImEENS_9allocatorImEEE4findImEENS_15__hash_iteratorIPNS_11__hash_nodeImPvEEEERKT_
// 0x10017c0 _ZNSt3__112__hash_tableImNS_4hashImEENS_8equal_toImEENS_9allocatorImEEE6rehashEm
// 0x10018b0 _ZNSt3__18functionIFNS_6futureIvEEPN6engine13CommandBufferEEEaSERKS7_
// 0x1001920 _ZNSt3__15dequeIN6engine8CallListImJPNS1_13CommandBufferEEE6ChangeENS_9allocatorIS6_EEE9push_backEOS6_
// 0x1001a70 _ZN6engine8CallListImJPNS_13CommandBufferEEE6addNowERKmNSt3__18functionIFNS6_6futureIvEES2_EEEi
// 0x1001d90 _ZNSt3__18functionIFNS_6futureIvEEPN6engine13CommandBufferEEEC2EOS7_
// 0x1001df0 _ZNSt3__16__treeINS_12__value_typeIiNS_13unordered_mapImN6engine8CallListImJPNS3_13CommandBufferEEE5EntryENS_4hashImEENS_8equal_toImEENS_9allocatorINS_4pairIKmS8_EEEEEEEENS_19__map_value_compareIiSJ_NS_4lessIiEELb1EEENSD_ISJ_EEE25__emplace_unique_key_argsIiJRKNS_21piecewise_construct_tENS_5tupleIJRKiEEENSU_IJEEEEEENSE_INS_15__tree_iteratorISJ_PNS_11__tree_nodeISJ_PvEElEEbEERKT_DpOT0_
// 0x1001ed0 _ZNSt3__112__hash_tableINS_17__hash_value_typeImN6engine8CallListImJPNS2_13CommandBufferEEE5EntryEEENS_22__unordered_map_hasherImS8_NS_4hashImEELb1EEENS_21__unordered_map_equalImS8_NS_8equal_toImEELb1EEENS_9allocatorIS8_EEE21__construct_node_hashIRKmJS7_EEENS_10unique_ptrINS_11__hash_nodeIS8_PvEENS_22__hash_node_destructorINSH_ISQ_EEEEEEmOT_DpOT0_
// 0x1001f50 _ZNSt3__112__hash_tableINS_17__hash_value_typeImN6engine8CallListImJPNS2_13CommandBufferEEE5EntryEEENS_22__unordered_map_hasherImS8_NS_4hashImEELb1EEENS_21__unordered_map_equalImS8_NS_8equal_toImEELb1EEENS_9allocatorIS8_EEE6rehashEm
// 0x1002040 _ZNSt3__112__hash_tableINS_17__hash_value_typeImN6engine8CallListImJPNS2_13CommandBufferEEE5EntryEEENS_22__unordered_map_hasherImS8_NS_4hashImEELb1EEENS_21__unordered_map_equalImS8_NS_8equal_toImEELb1EEENS_9allocatorIS8_EEE8__rehashEm
// 0x10022f0 _ZNSt3__15dequeIN6engine8CallListImJPNS1_13CommandBufferEEE6ChangeENS_9allocatorIS6_EEE19__add_back_capacityEv
// 0x1002850 _ZNSt3__114__split_bufferIPN6engine8CallListImJPNS1_13CommandBufferEEE6ChangeENS_9allocatorIS7_EEE9push_backEOS7_
// 0x1002a70 _ZNSt3__114__split_bufferIPN6engine8CallListImJPNS1_13CommandBufferEEE6ChangeENS_9allocatorIS7_EEE10push_frontEOS7_
// 0x1002c80 _ZNSt3__114__split_bufferIPN6engine8CallListImJPNS1_13CommandBufferEEE6ChangeERNS_9allocatorIS7_EEE9push_backEOS7_
// 0x1002ea0 _ZNSt3__114__split_bufferIPN6engine8CallListImJPNS1_13CommandBufferEEE6ChangeERNS_9allocatorIS7_EEE10push_frontERKS7_
// 0x1003200 _ZNSt3__112__hash_tableImNS_4hashImEENS_8equal_toImEENS_9allocatorImEEE8__rehashEm
// 0x1016ff0 _ZNSt3__16__treeINS_12__value_typeIiNS_13unordered_mapImN6engine8CallListImJPNS3_13CommandBufferEEE5EntryENS_4hashImEENS_8equal_toImEENS_9allocatorINS_4pairIKmS8_EEEEEEEENS_19__map_value_compareIiSJ_NS_4lessIiEELb1EEENSD_ISJ_EEE7destroyEPNS_11__tree_nodeISJ_PvEE
// 0x1017030 _ZNSt3__112__hash_tableINS_17__hash_value_typeImN6engine8CallListImJPNS2_13CommandBufferEEE5EntryEEENS_22__unordered_map_hasherImS8_NS_4hashImEELb1EEENS_21__unordered_map_equalImS8_NS_8equal_toImEELb1EEENS_9allocatorIS8_EEED2Ev
// 0x101bb00 _ZNSt3__15dequeIN6engine8CallListImJPNS1_13CommandBufferEEE6ChangeENS_9allocatorIS6_EEE9pop_frontEv
// 0x101bbc0 _ZN6engine8CallListImJPNS_13CommandBufferEEE9removeNowEmb
// 0x101bcb0 _ZN6engine8CallListImJPNS_13CommandBufferEEE7moveNowERKmi
// 0x101bde0 _ZN6engine8CallListImJPNS_13CommandBufferEEE4findERKm
// 0x101bef0 _ZNSt3__112__hash_tableINS_17__hash_value_typeImN6engine8CallListImJPNS2_13CommandBufferEEE5EntryEEENS_22__unordered_map_hasherImS8_NS_4hashImEELb1EEENS_21__unordered_map_equalImS8_NS_8equal_toImEELb1EEENS_9allocatorIS8_EEE5eraseENS_21__hash_const_iteratorIPNS_11__hash_nodeIS8_PvEEEE
// 0x101bf80 _ZNSt3__16__treeINS_12__value_typeIiNS_13unordered_mapImN6engine8CallListImJPNS3_13CommandBufferEEE5EntryENS_4hashImEENS_8equal_toImEENS_9allocatorINS_4pairIKmS8_EEEEEEEENS_19__map_value_compareIiSJ_NS_4lessIiEELb1EEENSD_ISJ_EEE5eraseENS_21__tree_const_iteratorISJ_PNS_11__tree_nodeISJ_PvEElEE
// 0x101c170 _ZNSt3__112__hash_tableINS_17__hash_value_typeImN6engine8CallListImJPNS2_13CommandBufferEEE5EntryEEENS_22__unordered_map_hasherImS8_NS_4hashImEELb1EEENS_21__unordered_map_equalImS8_NS_8equal_toImEELb1EEENS_9allocatorIS8_EEE4findImEENS_15__hash_iteratorIPNS_11__hash_nodeIS8_PvEEEERKT_
// 0x102b6b0 _ZN6engine8CallListImJPNS_13CommandBufferEEE6removeERKm
// 0x102b7c0 _ZNSt3__112__hash_tableImNS_4hashImEENS_8equal_toImEENS_9allocatorImEEE14__erase_uniqueImEEmRKT_
// 0x102b800 _ZNSt3__112__hash_tableImNS_4hashImEENS_8equal_toImEENS_9allocatorImEEE5eraseENS_21__hash_const_iteratorIPNS_11__hash_nodeImPvEEEE
// 0x101a9b0 _ZN6engine8CallListImJPNS_13CommandBufferEEE4waitERNSt3__113unordered_mapImNS3_5EntryENS4_4hashImEENS4_8equal_toImEENS4_9allocatorINS4_4pairIKmS6_EEEEEE
// 0x0012330 _ZNSt3__122condition_variable_any4waitINS_11unique_lockINS_5mutexEEEEEvRT_
// 0x0005e30 _ZNSt3__15dequeINS_8functionIFvvEEENS_9allocatorIS3_EEE19__add_back_capacityEv
// 0x101b230 _ZN6engine9WorkQueue4postIZZNS_8CallListImJPNS_13CommandBufferEEE4waitERNSt3__113unordered_mapImNS5_5EntryENS6_4hashImEENS6_8equal_toImEENS6_9allocatorINS6_4pairIKmS8_EEEEEEENKUlvE_clEvEUlvE_EEvOT_
// 0x101b1d0 _ZZN6engine8CallListImJPNS_13CommandBufferEEE4waitERNSt3__113unordered_mapImNS3_5EntryENS4_4hashImEENS4_8equal_toImEENS4_9allocatorINS4_4pairIKmS6_EEEEEEENKUlvE_clEv
// 0x101ae50 _ZNSt3__15dequeINS_8functionIFvvEEENS_9allocatorIS3_EEE12emplace_backIJZN6engine10ThreadPool7enqueueIZNS8_8CallListImJPNS8_13CommandBufferEEE4waitERNS_13unordered_mapImNSE_5EntryENS_4hashImEENS_8equal_toImEENS4_INS_4pairIKmSG_EEEEEEEUlvE_EENS_6futureIvEEOT_EUlvE_EEEvDpOT_
// 0x101b4b0 _ZNSt3__15dequeINS_8functionIFvvEEENS_9allocatorIS3_EEE12emplace_backIJZN6engine9WorkQueue4postIZZNS8_8CallListImJPNS8_13CommandBufferEEE4waitERNS_13unordered_mapImNSE_5EntryENS_4hashImEENS_8equal_toImEENS4_INS_4pairIKmSG_EEEEEEENKUlvE_clEvEUlvE_EEvOT_EUlvE_EEEvDpOT_
// 0x101ad70 _ZNSt3__110shared_ptrINS_13packaged_taskIFvvEEEE11make_sharedIJNS_6__bindIZN6engine8CallListImJPNS7_13CommandBufferEEE4waitERNS_13unordered_mapImNSB_5EntryENS_4hashImEENS_8equal_toImEENS_9allocatorINS_4pairIKmSD_EEEEEEEUlvE_JEEEEEES4_DpOT_
// 0x101ab50 _ZN6engine10ThreadPool7enqueueIZNS_8CallListImJPNS_13CommandBufferEEE4waitERNSt3__113unordered_mapImNS5_5EntryENS6_4hashImEENS6_8equal_toImEENS6_9allocatorINS6_4pairIKmS8_EEEEEEEUlvE_EENS6_6futureIvEEOT_
// 0x101b3f0 _ZNSt3__110shared_ptrINS_13packaged_taskIFvvEEEE11make_sharedIJNS_6__bindIZZN6engine8CallListImJPNS7_13CommandBufferEEE4waitERNS_13unordered_mapImNSB_5EntryENS_4hashImEENS_8equal_toImEENS_9allocatorINS_4pairIKmSD_EEEEEEENKUlvE_clEvEUlvE_JEEEEEES4_DpOT_
// 0x101b8c0 _ZNSt3__110__function6__funcIZN6engine8CallListImJPNS2_13CommandBufferEEE3runES5_EUlvE_NS_9allocatorIS7_EEFvvEEclEv
template class CallList<unsigned long, CommandBuffer*>;
__attribute__((used)) void use(SetupCalls& list, CommandBuffer* commands) { list.run(commands); }
__attribute__((used)) void use(SetupCalls& list, const unsigned long& key, const SetupCalls::Call& call, const SetupCalls::Call& other) {
    list.add(key, call);
    list.add(key, other);
    list.remove(key);
}

// The second list.
// 0x1016cd0 _ZNSt3__16__treeINS_12__value_typeIiNS_13unordered_mapIiN6engine8CallListIiJPNS3_13CommandBufferEPNS3_13GraphicsFrameEEE5EntryENS_4hashIiEENS_8equal_toIiEENS_9allocatorINS_4pairIKiSA_EEEEEEEENS_19__map_value_compareIiSL_NS_4lessIiEELb1EEENSF_ISL_EEE7destroyEPNS_11__tree_nodeISL_PvEE
// 0x1016d10 _ZNSt3__112__hash_tableINS_17__hash_value_typeIiN6engine8CallListIiJPNS2_13CommandBufferEPNS2_13GraphicsFrameEEE5EntryEEENS_22__unordered_map_hasherIiSA_NS_4hashIiEELb1EEENS_21__unordered_map_equalIiSA_NS_8equal_toIiEELb1EEENS_9allocatorISA_EEED2Ev
// 0x1017f50 _ZN6engine8CallListIiJPNS_13CommandBufferEPNS_13GraphicsFrameEEE6removeERKi
// 0x1018100 _ZNSt3__15dequeIN6engine8CallListIiJPNS1_13CommandBufferEPNS1_13GraphicsFrameEEE6ChangeENS_9allocatorIS8_EEE9push_backEOS8_
// 0x1018210 _ZN6engine8CallListIiJPNS_13CommandBufferEPNS_13GraphicsFrameEEE9removeNowEib
// 0x1018360 _ZN6engine8CallListIiJPNS_13CommandBufferEPNS_13GraphicsFrameEEE4findERKi
// 0x1018470 _ZNSt3__112__hash_tableINS_17__hash_value_typeIiN6engine8CallListIiJPNS2_13CommandBufferEPNS2_13GraphicsFrameEEE5EntryEEENS_22__unordered_map_hasherIiSA_NS_4hashIiEELb1EEENS_21__unordered_map_equalIiSA_NS_8equal_toIiEELb1EEENS_9allocatorISA_EEE5eraseENS_21__hash_const_iteratorIPNS_11__hash_nodeISA_PvEEEE
// 0x1018500 _ZNSt3__16__treeINS_12__value_typeIiNS_13unordered_mapIiN6engine8CallListIiJPNS3_13CommandBufferEPNS3_13GraphicsFrameEEE5EntryENS_4hashIiEENS_8equal_toIiEENS_9allocatorINS_4pairIKiSA_EEEEEEEENS_19__map_value_compareIiSL_NS_4lessIiEELb1EEENSF_ISL_EEE5eraseENS_21__tree_const_iteratorISL_PNS_11__tree_nodeISL_PvEElEE
// 0x10186f0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIiN6engine8CallListIiJPNS2_13CommandBufferEPNS2_13GraphicsFrameEEE5EntryEEENS_22__unordered_map_hasherIiSA_NS_4hashIiEELb1EEENS_21__unordered_map_equalIiSA_NS_8equal_toIiEELb1EEENS_9allocatorISA_EEE4findIiEENS_15__hash_iteratorIPNS_11__hash_nodeISA_PvEEEERKT_
// 0x10187d0 _ZNSt3__15dequeIN6engine8CallListIiJPNS1_13CommandBufferEPNS1_13GraphicsFrameEEE6ChangeENS_9allocatorIS8_EEE19__add_back_capacityEv
// 0x1018d30 _ZNSt3__114__split_bufferIPN6engine8CallListIiJPNS1_13CommandBufferEPNS1_13GraphicsFrameEEE6ChangeENS_9allocatorIS9_EEE9push_backEOS9_
// 0x1018f50 _ZNSt3__114__split_bufferIPN6engine8CallListIiJPNS1_13CommandBufferEPNS1_13GraphicsFrameEEE6ChangeENS_9allocatorIS9_EEE10push_frontEOS9_
// 0x1019160 _ZNSt3__114__split_bufferIPN6engine8CallListIiJPNS1_13CommandBufferEPNS1_13GraphicsFrameEEE6ChangeERNS_9allocatorIS9_EEE9push_backEOS9_
// 0x1019380 _ZNSt3__114__split_bufferIPN6engine8CallListIiJPNS1_13CommandBufferEPNS1_13GraphicsFrameEEE6ChangeERNS_9allocatorIS9_EEE10push_frontERKS9_
// 0x101a120 _ZN6engine8CallListIiJPNS_13CommandBufferEPNS_13GraphicsFrameEEE3addERKiRKNSt3__18functionIFNS8_6futureIvEES2_S4_EEEi
// 0x101c870 _ZNSt3__18functionIFNS_6futureIvEEPN6engine13CommandBufferEPNS3_13GraphicsFrameEEEaSERKS9_
// 0x101c920 _ZN6engine8CallListIiJPNS_13CommandBufferEPNS_13GraphicsFrameEEE6addNowERKiNSt3__18functionIFNS8_6futureIvEES2_S4_EEEi
// 0x101cd90 _ZNSt3__112__hash_tableINS_17__hash_value_typeIiN6engine8CallListIiJPNS2_13CommandBufferEPNS2_13GraphicsFrameEEE5EntryEEENS_22__unordered_map_hasherIiSA_NS_4hashIiEELb1EEENS_21__unordered_map_equalIiSA_NS_8equal_toIiEELb1EEENS_9allocatorISA_EEE6rehashEm
// 0x101ce80 _ZNSt3__112__hash_tableINS_17__hash_value_typeIiN6engine8CallListIiJPNS2_13CommandBufferEPNS2_13GraphicsFrameEEE5EntryEEENS_22__unordered_map_hasherIiSA_NS_4hashIiEELb1EEENS_21__unordered_map_equalIiSA_NS_8equal_toIiEELb1EEENS_9allocatorISA_EEE8__rehashEm
// 0x101f5d0 _ZNSt3__15dequeIN6engine8CallListIiJPNS1_13CommandBufferEPNS1_13GraphicsFrameEEE6ChangeENS_9allocatorIS8_EEE9pop_frontEv
// 0x101f690 _ZN6engine8CallListIiJPNS_13CommandBufferEPNS_13GraphicsFrameEEE7moveNowERKii
// 0x000e5a0 _ZNSt3__112__hash_tableIiNS_4hashIiEENS_8equal_toIiEENS_9allocatorIiEEE6rehashEm
// 0x101e400 _ZN6engine8CallListIiJPNS_13CommandBufferEPNS_13GraphicsFrameEEE4waitERNSt3__113unordered_mapIiNS5_5EntryENS6_4hashIiEENS6_8equal_toIiEENS6_9allocatorINS6_4pairIKiS8_EEEEEE
// 0x101e5a0 _ZN6engine10ThreadPool7enqueueIZNS_8CallListIiJPNS_13CommandBufferEPNS_13GraphicsFrameEEE4waitERNSt3__113unordered_mapIiNS7_5EntryENS8_4hashIiEENS8_8equal_toIiEENS8_9allocatorINS8_4pairIKiSA_EEEEEEEUlvE_EENS8_6futureIvEEOT_
// 0x101ec80 _ZN6engine9WorkQueue4postIZZNS_8CallListIiJPNS_13CommandBufferEPNS_13GraphicsFrameEEE4waitERNSt3__113unordered_mapIiNS7_5EntryENS8_4hashIiEENS8_8equal_toIiEENS8_9allocatorINS8_4pairIKiSA_EEEEEEENKUlvE_clEvEUlvE_EEvOT_
// 0x101ec20 _ZZN6engine8CallListIiJPNS_13CommandBufferEPNS_13GraphicsFrameEEE4waitERNSt3__113unordered_mapIiNS5_5EntryENS6_4hashIiEENS6_8equal_toIiEENS6_9allocatorINS6_4pairIKiS8_EEEEEEENKUlvE_clEv
// 0x101e8a0 _ZNSt3__15dequeINS_8functionIFvvEEENS_9allocatorIS3_EEE12emplace_backIJZN6engine10ThreadPool7enqueueIZNS8_8CallListIiJPNS8_13CommandBufferEPNS8_13GraphicsFrameEEE4waitERNS_13unordered_mapIiNSG_5EntryENS_4hashIiEENS_8equal_toIiEENS4_INS_4pairIKiSI_EEEEEEEUlvE_EENS_6futureIvEEOT_EUlvE_EEEvDpOT_
// 0x101ef00 _ZNSt3__15dequeINS_8functionIFvvEEENS_9allocatorIS3_EEE12emplace_backIJZN6engine9WorkQueue4postIZZNS8_8CallListIiJPNS8_13CommandBufferEPNS8_13GraphicsFrameEEE4waitERNS_13unordered_mapIiNSG_5EntryENS_4hashIiEENS_8equal_toIiEENS4_INS_4pairIKiSI_EEEEEEENKUlvE_clEvEUlvE_EEvOT_EUlvE_EEEvDpOT_
// 0x101e7c0 _ZNSt3__110shared_ptrINS_13packaged_taskIFvvEEEE11make_sharedIJNS_6__bindIZN6engine8CallListIiJPNS7_13CommandBufferEPNS7_13GraphicsFrameEEE4waitERNS_13unordered_mapIiNSD_5EntryENS_4hashIiEENS_8equal_toIiEENS_9allocatorINS_4pairIKiSF_EEEEEEEUlvE_JEEEEEES4_DpOT_
// 0x101ee40 _ZNSt3__110shared_ptrINS_13packaged_taskIFvvEEEE11make_sharedIJNS_6__bindIZZN6engine8CallListIiJPNS7_13CommandBufferEPNS7_13GraphicsFrameEEE4waitERNS_13unordered_mapIiNSD_5EntryENS_4hashIiEENS_8equal_toIiEENS_9allocatorINS_4pairIKiSF_EEEEEEENKUlvE_clEvEUlvE_JEEEEEES4_DpOT_
// 0x101f310 _ZNSt3__110__function6__funcIZN6engine8CallListIiJPNS2_13CommandBufferEPNS2_13GraphicsFrameEEE3runES5_S7_EUlvE_NS_9allocatorIS9_EEFvvEEclEv
template class CallList<int, CommandBuffer*, GraphicsFrame*>;
__attribute__((used)) void use(DrawCalls& list, CommandBuffer* commands, GraphicsFrame* frame) { list.run(commands, frame); }

// The small functions of all these function objects.
// 0x101b820 _ZNSt3__120__packaged_task_funcINS_6__bindIZZN6engine8CallListImJPNS2_13CommandBufferEEE4waitERNS_13unordered_mapImNS6_5EntryENS_4hashImEENS_8equal_toImEENS_9allocatorINS_4pairIKmS8_EEEEEEENKUlvE_clEvEUlvE_JEEENSD_ISM_EEFvvEEclEv
// 0x101f270 _ZNSt3__120__packaged_task_funcINS_6__bindIZZN6engine8CallListIiJPNS2_13CommandBufferEPNS2_13GraphicsFrameEEE4waitERNS_13unordered_mapIiNS8_5EntryENS_4hashIiEENS_8equal_toIiEENS_9allocatorINS_4pairIKiSA_EEEEEEENKUlvE_clEvEUlvE_JEEENSF_ISO_EEFvvEEclEv
// 0x101d3e0 _ZN6engine17GraphicsResources13FrameCallbackC2ERKS1_
// 0x101d2c0 _ZNSt3__110__function6__funcIN6engine18CallFrameCallbacksENS_9allocatorIS3_EEFNS_6futureIvEEPNS2_13CommandBufferEPNS2_13GraphicsFrameEEEclEOS9_OSB_
// 0x101a5c0 _ZNSt3__110__function6__funcIN6engine10SetUpFrameENS_9allocatorIS3_EEFNS_6futureIvEEPNS2_13CommandBufferEPNS2_13GraphicsFrameEEEclEOS9_OSB_
// 0x101c2d0 _ZNSt3__110__function6__funcIN6engine9DrawFrameENS_9allocatorIS3_EEFNS_6futureIvEEPNS2_13CommandBufferEPNS2_13GraphicsFrameEEEclEOS9_OSB_

// The steps of a frame.
inline void GraphicsResources::setUpFrame(CommandBuffer* commands) {
    primitiveRenderer().beginFrame(mFrame);
    const PassState& state = mPassStates[cState_ZPre];
    nn::gfx::CommandBuffer* target = reinterpret_cast<nn::gfx::CommandBuffer*>(commands);
    nn::gfx::setBlendState(target, &state.mBlend.mImpl);
    nn::gfx::setDepthStencilState(target, &state.mDepthStencil.mImpl);
    nn::gfx::setRasterizerState(target, &state.mRasterizer.mImpl);
    nn::gfx::setViewportScissorState(target, mViewports[mMode]->get());
    setupCalls(this).run(commands);
}

// The three steps. (Classes rather than lambdas, so that they have names.)
struct CallFrameCallbacks {
    std::future<void> operator()(CommandBuffer*, GraphicsFrame*) const {
        for (auto callback : mSystem->mFrameCallbacks) callback.mFunction();
        return std::future<void>();
    }
    GraphicsResources* mSystem;
};
struct DrawFrame {
    std::future<void> operator()(CommandBuffer*, GraphicsFrame* frame) const {
        mSystem->drawFrame(frame);
        return std::future<void>();
    }
    GraphicsResources* mSystem;
};
struct SetUpFrame {
    std::future<void> operator()(CommandBuffer* const& commands, GraphicsFrame*) const {
        mSystem->setUpFrame(commands);
        return std::future<void>();
    }
    GraphicsResources* mSystem;
};

inline void GraphicsResources::setScratch(nn::gfx::CommandBuffer* commands, int frame) noexcept {
    nn::gfx::MemoryRange* scratch = mScratch;
    if (scratch[frame].mSize != mScratchSize) resizeScratch(frame);
    if (scratch[frame].mSize != 0) {
        nn::gfx::setScratchMemory(commands->mNvn, *reinterpret_cast<void**>(&mMemory[cMemory_RenderTarget].mPool), scratch[frame].mOffset, scratch[frame].mSize);
    }
}
inline void GraphicsResources::writeTime(int frame, size_t offset) {
    nn::gfx::GpuAddress address = {};
    nn::gfx::getAddress(&mTimes->mBuffers[frame], &address);
    address.mAddress += offset;
    nn::gfx::writeTimestamp(&mCommandLists[frame]->mCommands, address);
}

// 0x101f800 _ZN6engine17GraphicsResources13resizeScratchEi
__attribute__((used)) void GraphicsResources::resizeScratch(int frame) noexcept {
    nn::gfx::MemoryRange& scratch = mScratch[frame];
    scratch.mSize = mScratchSize;
    int alignment;
    nn::gfx::getInteger(*static_cast<void**>(mDevice), 25, &alignment);
    if (scratch.mOffset != -1) mMemory[cMemory_RenderTarget].free(scratch.mOffset);
    scratch.mOffset = mMemory[cMemory_RenderTarget].allocate(scratch.mSize, alignment);
}

// 0x101de40 _ZN6engine17GraphicsResources11recordFrameEPNS_13GraphicsFrameE
__attribute__((used)) nn::TimeSpan GraphicsResources::recordFrame(GraphicsFrame* frame) {
    int current = mFrame;
    mCommandLists[current]->reset();
    mCommandLists[current]->begin();
    setScratch(&getCommandList(current)->mCommands, current);
    if (mSlots[cSlots_Buffer].mReserved > 0) mCommandLists[current]->setDescriptorPool(mSlots[cSlots_Buffer]);
    if (mSlots[cSlots_Texture].mReserved > 0) mCommandLists[current]->setDescriptorPool(mSlots[cSlots_Texture]);
    if (mSlots[cSlots_Sampler].mReserved > 0) mCommandLists[current]->setDescriptorPool(mSlots[cSlots_Sampler]);
    mCommandLists[current]->invalidate(0x3020);
    writeTime(current, 0);

    CommandBuffer* target = reinterpret_cast<CommandBuffer*>(&getCommandList(mFrame)->mCommands);
    drawCalls(this).run(target, frame);

    current = mFrame;
    nn::os::Tick start = nn::os::GetSystemTick();
    mScreen.acquire(&mScanBuffer, current);
    nn::TimeSpan waited = nn::os::ConvertToTimeSpan(nn::os::GetSystemTick() - start);

    current = mFrame;
    CommandList* commands = getCommandList(current);
    nn::gfx::Texture* to = mScreen.get(mScanBuffer);
    nn::gfx::Texture* from = mDefaultColor->mTexture.mObject->mTexture;
    {
        nn::gfx::CopyRegion region;
        region.width = mScreenWidth;
        region.height = mScreenHeight;
        nn::gfx::blitTexture(&commands->mCommands, to, region, from, region, 0);
    }
    writeTime(current, 0x10);
    mCommandLists[current]->flushMemory(0xa0);
    mCommandLists[current]->end();
    return waited;
}

inline void GraphicsResources::drawFrame(GraphicsFrame* frame) {
    int current = mFrame;
    bool dirty = false;
    for (std::shared_ptr<RenderView> view : frame->mViews) {
        if (std::shared_ptr<ViewCamera> camera = view->getCamera().lock()) dirty |= camera->isDirty();
    }
    if (dirty) {
        ScaleVisitor visitor;
        visitor.mBlocks = frame->mBlocks;
        visitor.mScale = 0.75f;
        frame->accept(visitor);
    }
    if (GpuObject* object = frame->mBlocks->mObject.mObject) {
        GpuPtr<GpuObject> keep(object);
        BlocksVisitor visitor;
        visitor.mBlocks = frame->mBlocks;
        frame->accept(visitor);
    }
    frame->mFrame = current;
    {
        SetFrameVisitor visitor(current);
        frame->accept(visitor);
    }
    SceneBlocks* blocks = frame->mBlocks;
    blocks->mFirst->update(current);
    blocks->mSecond->update(current);
    {
        PrepareVisitor visitor(frame);
        frame->accept(visitor);
    }
    {
        ViewVisitor visitor;
        for (std::shared_ptr<RenderView> view : frame->mViews) {
            if (!view->mVisible) continue;
            view->prepare(frame->mFrame, frame->mBlocks);
            visitor.mView = view.get();
            view->accept(visitor);
        }
    }

    nn::gfx::CommandBuffer* commands = &getCommandList(current)->mCommands;
    const nn::gfx::ColorTargetView* color = mDefaultColor ? mDefaultColor->view() : nullptr;
    nn::gfx::clearColor(commands, color, nullptr, mClearColor[0], mClearColor[1], mClearColor[2], 0.0f);
    const nn::gfx::DepthStencilView* depth = mDefaultDepth ? mDefaultDepth->view() : nullptr;
    nn::gfx::clearDepthStencil(commands, depth, 1.0f, 0, 1, nullptr);
    nn::gfx::setRenderTargets(commands, 1, &color, depth);
    nn::gfx::setViewportScissorState(commands, mViewports[mMode]->get());
    frame->draw(commands);
    mFrameHeap.reset();
}

// 0x1019f90 _ZN6engine17GraphicsResources12addDrawCallsEv
__attribute__((used)) void GraphicsResources::addDrawCalls() {
    DrawCalls& calls = drawCalls(this);
    calls.add(3, CallFrameCallbacks{this}, 0x8000);
    calls.add(1, DrawFrame{this}, 0x8000);
    calls.add(2, SetUpFrame{this}, 0xc000);
}

// 0x1017b40 _ZN6engine17GraphicsResources15removeDrawCallsEv
__attribute__((used)) void GraphicsResources::removeDrawCalls() {
    DrawCalls& calls = drawCalls(this);
    calls.remove(2);
    calls.remove(1);
    calls.remove(3);
}

} // namespace engine
