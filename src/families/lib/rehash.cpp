// build: lto
// The check that decides whether a hash table needs another number of buckets, for tables that the profiling session did not use.
#include <unordered_map>

namespace per {
struct Element;
using Table = std::unordered_map<unsigned, Element*>;
__attribute__((used)) void resizeTwice(Table& t, size_t a, size_t b) {         // some callers
    t.rehash(a);
    t.rehash(b);
}
}
// family 0x00bb780 _ZNSt3__112__hash_tableINS_17__hash_value_typeIjPN3per7ElementEEENS_22__unordered_map_hasherIjS5_NS_4hashIjEELb1EEENS_21__unordered_map_equalIjS5_NS_8equal_toIjEELb1EEENS_9allocatorIS5_EEE6rehashEm
