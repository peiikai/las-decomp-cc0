// build: lto
// The standard containers as the game's element types use them.
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#define KEEP __attribute__((used))

namespace per {
struct Item { int id; };
KEEP void append(std::vector<std::shared_ptr<Item>>& v, const std::shared_ptr<Item>& p) { v.push_back(p); }
KEEP void append(std::vector<std::shared_ptr<Item>>& v, std::shared_ptr<Item>&& p) { v.push_back(std::move(p)); }
KEEP void append(std::vector<std::weak_ptr<Item>>& v, const std::weak_ptr<Item>& p) { v.push_back(p); }
KEEP void append(std::vector<std::weak_ptr<Item>>& v, std::weak_ptr<Item>&& p) { v.push_back(std::move(p)); }
KEEP void appendTwo(std::vector<std::weak_ptr<Item>>& v, std::weak_ptr<Item>* p) { v.push_back(std::move(p[0])); v.push_back(std::move(p[1])); }
KEEP void append(std::vector<Item*>& v, Item* p) { v.push_back(p); }
}

// A hash table with pointer-sized keys (0x13d20 remove, 0xbb780 rehash).
namespace per {
using Table = std::unordered_map<size_t, Item*>;
KEEP void remove(Table& t, Table::const_iterator at) { t.erase(at); }
KEEP void set(Table& t, size_t key, Item* value) { t[key] = value; }
}

namespace per {
// Functions in a vector: 0x30 bytes each (0x5d7b0, 0x5d880, 0x5d580 reserve).
struct Argument { int _0; };
using Call = std::function<void(Argument&)>;
KEEP void append(std::vector<Call>& v, const Call& c) { v.push_back(c); }
KEEP void reserve(std::vector<Call>& v, size_t n) { v.reserve(n); }
}

// The parts of vector growth that the game keeps as functions of their own (0x2d140, 0x2d1f0).
template class std::vector<std::shared_ptr<per::Item>>;

// Matched against the game (one address of each family):
// family 0x002d140 _ZNSt3__114__split_bufferINS_8weak_ptrIN3per4ItemEEERNS_9allocatorIS4_EEEC2EmmS7_
// family 0x0013d20 _ZNSt3__112__hash_tableINS_17__hash_value_typeImPN3per4ItemEEENS_22__unordered_map_hasherImS5_NS_4hashImEELb1EEENS_21__unordered_map_equalImS5_NS_8equal_toImEELb1EEENS_9allocatorIS5_EEE6removeENS_21__hash_const_iteratorIPNS_11__hash_nodeIS5_PvEEEE
// family 0x002d1f0 _ZNSt3__16vectorINS_8weak_ptrIN3per4ItemEEENS_9allocatorIS4_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS4_RS6_EE
// family 0x005d7b0 _ZNSt3__114__split_bufferINS_8functionIFvRN3per8ArgumentEEEERNS_9allocatorIS6_EEEC2EmmS9_
// family 0x002d070 _ZNSt3__16vectorINS_10shared_ptrIN3per4ItemEEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// family 0x000f680 _ZNSt3__114__split_bufferIPN3per4ItemERNS_9allocatorIS3_EEEC2EmmS6_
// family 0x005d880 _ZNSt3__16vectorINS_8functionIFvRN3per8ArgumentEEEENS_9allocatorIS6_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS6_RS8_EE
// family 0x005d580 _ZNSt3__16vectorINS_8functionIFvRN3per8ArgumentEEEENS_9allocatorIS6_EEE7reserveEm
// family 0x0128c90 _ZNSt3__16vectorINS_8functionIFvRN3per8ArgumentEEEENS_9allocatorIS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
// family 0x0051ea0 _ZNSt3__16vectorINS_8weak_ptrIN3per4ItemEEENS_9allocatorIS4_EEE21__push_back_slow_pathIS4_EEvOT_
// family 0x018fcc0 _ZNSt3__16vectorINS_8weak_ptrIN3per4ItemEEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// family 0x019e6b0 _ZNSt3__16vectorIPN3per4ItemENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
// family 0x0052df0 _ZNSt3__114__split_bufferINS_8weak_ptrIN3per4ItemEEERNS_9allocatorIS4_EEED2Ev
// family 0x0128f70 _ZNSt3__114__split_bufferINS_8functionIFvRN3per8ArgumentEEEERNS_9allocatorIS6_EEED2Ev
// family 0x002d2c0 _ZNSt3__114__split_bufferINS_10shared_ptrIN3per4ItemEEERNS_9allocatorIS4_EEED2Ev
// family 0x07dc3a0 _ZN3per6removeERNSt3__113unordered_mapImPNS_4ItemENS0_4hashImEENS0_8equal_toImEENS0_9allocatorINS0_4pairIKmS3_EEEEEENS0_25__hash_map_const_iteratorINS0_21__hash_const_iteratorIPNS0_11__hash_nodeINS0_17__hash_value_typeImS3_EEPvEEEEEE
