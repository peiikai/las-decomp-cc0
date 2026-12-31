// build: lto
// level: O3
// Hash tables with numbers and with names as keys: how they grow. Names are guesses.
#include <unordered_map>
#define KEEP __attribute__((used))

namespace per {
struct Record { int id; };
struct Place { int id; };
using ById = std::unordered_map<unsigned, Record*>;
KEEP void set(ById& t, unsigned key, Record* value) { t[key] = value; }

using ByHash = std::unordered_map<size_t, Record*>;
KEEP void set(ByHash& t, size_t key, Record* value) { t[key] = value; }
using ByAddress = std::unordered_map<size_t, Place*>;
KEEP void set(ByAddress& t, size_t key, Place* value) { t[key] = value; }

struct Pair2 { int id; };
using Tiny = std::unordered_map<size_t, Pair2*>;            // filled once, with two buckets (0x8e6f90)
KEEP void set(Tiny& t, size_t key, Pair2* value) { t[key] = value; }
KEEP void growTiny(Tiny& t, size_t n) { t.rehash(n); }

struct Kept { int id; };
using Emptied = std::unordered_map<size_t, Kept*>;         // emptied and filled again (0x1b660)
KEEP void clear(Emptied& t) { t.clear(); }
KEEP void clearTwo(Emptied* t) { t[0].clear(); t[1].clear(); }

struct Hashed {                                  // compared by the hash alone
    void* _0[3];
    size_t mHash;                                // 0x18
    bool operator==(const Hashed& o) const { return mHash == o.mHash; }
};
struct HashedHash { size_t operator()(const Hashed& h) const { return h.mHash; } };
using ByHashed = std::unordered_map<Hashed, Record*, HashedHash>;
KEEP void set(ByHashed& t, const Hashed& key, Record* value) { t[key] = value; }

struct Label {                                   // a name that is kept somewhere else
    void* _0[2];
    const char* mText;                           // 0x10
    size_t mLength;                              // 0x18
    bool operator==(const Label& o) const {
        if (!mText || !o.mText) return !mText && !o.mText;
        const size_t length = o.mLength;
        if (mLength != length) return false;
        const char *a = mText, *b = o.mText, *end = b + length;
        while (b < end) if (*a++ != *b++) return false;
        return true;
    }
};
struct LabelHash { size_t operator()(const Label& l) const; };
using ByLabel = std::unordered_map<Label, Record*, LabelHash>;
KEEP void set(ByLabel& t, const Label& key, Record* value) { t[key] = value; }
KEEP void grow(ById& a, ByLabel& b, ByHash& c, ByAddress& d, ByHashed& e, size_t n) { a.rehash(n); b.rehash(n); c.rehash(n); d.rehash(n); e.rehash(n); }
}
// family 0x01640b0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIjPN3per6RecordEEENS_22__unordered_map_hasherIjS5_NS_4hashIjEELb1EEENS_21__unordered_map_equalIjS5_NS_8equal_toIjEELb1EEENS_9allocatorIS5_EEE8__rehashEm
// family 0x0940dd0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN3per5LabelEPNS2_6RecordEEENS_22__unordered_map_hasherIS3_S6_NS2_9LabelHashELb1EEENS_21__unordered_map_equalIS3_S6_NS_8equal_toIS3_EELb1EEENS_9allocatorIS6_EEE8__rehashEm
// family 0x091c720 _ZNSt3__112__hash_tableINS_17__hash_value_typeImPN3per6RecordEEENS_22__unordered_map_hasherImS5_NS_4hashImEELb1EEENS_21__unordered_map_equalImS5_NS_8equal_toImEELb1EEENS_9allocatorIS5_EEE8__rehashEm
// family 0x10a4e40 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN3per6HashedEPNS2_6RecordEEENS_22__unordered_map_hasherIS3_S6_NS2_10HashedHashELb1EEENS_21__unordered_map_equalIS3_S6_NS_8equal_toIS3_EELb1EEENS_9allocatorIS6_EEE8__rehashEm
// family 0x08f7b30 _ZNSt3__112__hash_tableINS_17__hash_value_typeImPN3per5PlaceEEENS_22__unordered_map_hasherImS5_NS_4hashImEELb1EEENS_21__unordered_map_equalImS5_NS_8equal_toImEELb1EEENS_9allocatorIS5_EEE8__rehashEm
// family 0x08e6f90 _ZNSt3__112__hash_tableINS_17__hash_value_typeImPN3per5Pair2EEENS_22__unordered_map_hasherImS5_NS_4hashImEELb1EEENS_21__unordered_map_equalImS5_NS_8equal_toImEELb1EEENS_9allocatorIS5_EEE8__rehashEm
// family 0x001b660 _ZN3per5clearERNSt3__113unordered_mapImPNS_4KeptENS0_4hashImEENS0_8equal_toImEENS0_9allocatorINS0_4pairIKmS3_EEEEEE
