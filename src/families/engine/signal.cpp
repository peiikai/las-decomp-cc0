// build: lto
// The class Signal of the engine, once per type of argument (include/engine/Signal.h). The large functions of a signal
// depend on how often its game used it, so nearly every signal has its own version of them.
#include <memory>
#include "engine/Signal.h"

namespace per {
// What is passed to the functions. The real types are not known. Quiet stands for all signals that are hardly ever used,
// the others are named after the one function they belong to.
struct Quiet;
struct Empty;             // like Stored, and the lists are mostly empty
struct Stored;            // the same, but its functions mostly sit inside their std::function
struct Connect103c7b0;
struct Connect10b1dd0;
struct Connect5cf00;
struct Connectb0d10;
struct Connectd28860;
struct Connectd2f20;
struct Connecte9190;

void keep(void*);
template <class... Args> __attribute__((used)) void create() { keep(new engine::Signal<void(Args...)>); }
// family 0x005cdd0 _ZN6engine10SignalBaseIFvPN3per5QuietEEED2Ev
// family 0x00d30c0 _ZN6engine6SignalIFvPN3per5QuietEEE10disconnectEj
// family 0x005ce90 _ZN6engine6SignalIFvPN3per5QuietEEE5clearEv
// family 0x01287b0 _ZN6engine6SignalIFvPN3per5QuietEEE7connectERKNSt3__18functionIS4_EE
// family 0x012c900 _ZN6engine6SignalIFvPN3per5QuietEEEC2Ev
// family 0x005ce00 _ZN6engine6SignalIFvPN3per5QuietEEED2Ev
// family 0x005cee0 _ZNK6engine6SignalIFvPN3per5QuietEEE6isUsedEv
// family 0x0128d70 _ZNSt3__113__vector_baseINS_8functionIFvPN3per5QuietEEEENS_9allocatorIS6_EEED2Ev
// family 0x00d3950 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN3per5QuietEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE14__erase_uniqueIjEEmRKT_
// family 0x0129240 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN3per5QuietEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE16__construct_nodeIJRjRKS7_EEENS_10unique_ptrINS_11__tree_nodeIS8_PvEENS_22__tree_node_destructorINSD_ISN_EEEEEEDpOT_
// family 0x01292c0 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN3per5QuietEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE16__insert_node_atEPNS_15__tree_end_nodeIPNS_16__tree_node_baseIPvEEEERSK_SK_
// family 0x0129180 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN3per5QuietEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE25__emplace_unique_key_argsIjJRjRKS7_EEENS_4pairINS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEEbEERKT_DpOT0_
// family 0x01290a0 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN3per5QuietEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE5eraseENS_21__tree_const_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEE
// family 0x012c9e0 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN3per5QuietEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
template void create<Quiet*>();
// family 0x005ce90 _ZN6engine6SignalIFvPN3per6StoredEEE5clearEv
// family 0x08326e0 _ZN6engine6SignalIFvPN3per6StoredEEEC2Ev
// family 0x005ce00 _ZN6engine6SignalIFvPN3per6StoredEEED2Ev
// family 0x00d3950 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN3per6StoredEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE14__erase_uniqueIjEEmRKT_
// family 0x00d8850 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN3per6StoredEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE5eraseENS_21__tree_const_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEE
// family 0x0832770 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN3per6StoredEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
template void create<Stored*>();
// family 0x005ce90 _ZN6engine6SignalIFvPN3per5EmptyEEE5clearEv
// family 0x08326e0 _ZN6engine6SignalIFvPN3per5EmptyEEEC2Ev
// family 0x005ce00 _ZN6engine6SignalIFvPN3per5EmptyEEED2Ev
// family 0x00d3950 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN3per5EmptyEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE14__erase_uniqueIjEEmRKT_
// family 0x00d39a0 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN3per5EmptyEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE5eraseENS_21__tree_const_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEE
// family 0x005cd50 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN3per5EmptyEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
template void create<Empty*>();
}

// family 0x103c7b0 _ZN6engine6SignalIFvPN3per14Connect103c7b0EEE7connectERKNSt3__18functionIS4_EE
template __attribute__((used)) unsigned engine::Signal<void(per::Connect103c7b0*)>::connect(const Slot&);
// family 0x10b1dd0 _ZN6engine6SignalIFvPN3per14Connect10b1dd0EEE7connectERKNSt3__18functionIS4_EE
template __attribute__((used)) unsigned engine::Signal<void(per::Connect10b1dd0*)>::connect(const Slot&);
// family 0x005cf00 _ZN6engine6SignalIFvPN3per12Connect5cf00EEE7connectERKNSt3__18functionIS4_EE
template __attribute__((used)) unsigned engine::Signal<void(per::Connect5cf00*)>::connect(const Slot&);
// family 0x00b0d10 _ZN6engine6SignalIFvPN3per12Connectb0d10EEE7connectERKNSt3__18functionIS4_EE
template __attribute__((used)) unsigned engine::Signal<void(per::Connectb0d10*)>::connect(const Slot&);
// family 0x0d28860 _ZN6engine6SignalIFvPN3per13Connectd28860EEE7connectERKNSt3__18functionIS4_EE
template __attribute__((used)) unsigned engine::Signal<void(per::Connectd28860*)>::connect(const Slot&);
// family 0x00d2f20 _ZN6engine6SignalIFvPN3per12Connectd2f20EEE7connectERKNSt3__18functionIS4_EE
template __attribute__((used)) unsigned engine::Signal<void(per::Connectd2f20*)>::connect(const Slot&);
// family 0x00e9190 _ZN6engine6SignalIFvPN3per12Connecte9190EEE7connectERKNSt3__18functionIS4_EE
template __attribute__((used)) unsigned engine::Signal<void(per::Connecte9190*)>::connect(const Slot&);
