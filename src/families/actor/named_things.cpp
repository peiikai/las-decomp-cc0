// Things that are made once for each name and then kept in a map. Names are guesses.
// build: lto
// level: O3 (the search loop is split by whether the name is missing, which clang 7 does only at -O3)
#include <cstring>
#include "actor/std.h"
namespace per { struct Named; }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Named>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }         // 0x0022240
}}
#include "lib/actor.h"
#include "lib/states.h"
#include "actor/Resources.h"

namespace per {
struct Named { ~Named(); };
// SharedNameEqual with another way to compare missing names.
struct NamedEqual {
    bool operator()(const SharedName& a, const SharedName& b) const {
        const char *p = a.data(), *q = b.data(), *end = q + b.size();
        if (!p || !q) return !p && !q;
        if (a.size() != b.size()) return false;
        while (q < end)
            if (*p++ != *q++) return false;
        return true;
    }
};
using NamedMap = std::unordered_map<SharedName, std::shared_ptr<Named>, SharedNameHash, NamedEqual>;
struct Archive;
struct Drawer;
template <int N> struct Owner : Object {
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual Drawer* drawer();                   // 0xf0
};
template <int N> struct NamedStoreHead;
template <> struct NamedStoreHead<1> {
    char _0[0x1e8];
    std::shared_ptr<Archive> mArchive;          // 0x1e8
    char _1f8[0x108];
    std::shared_ptr<Owner<1>> mOwner;           // 0x300
    char _310[0x20];
    NamedMap mThings;                        // 0x330
    std::shared_ptr<Archive> archive() const { return mArchive; }
};
template <> struct NamedStoreHead<2> {
    char _0[0x1e8];
    std::shared_ptr<Archive> mArchive;
    char _1f8[0xe8];
    std::shared_ptr<Owner<2>> mOwner;           // 0x2e0
    NamedMap mThings;                        // 0x2f0
    std::shared_ptr<Archive> archive() const { return mArchive; }
};
template <> struct NamedStoreHead<3> {
    char _0[0x1e8];
    std::shared_ptr<Archive> mArchive;
    char _1f8[0xe8];
    std::shared_ptr<Owner<3>> mOwner;           // 0x2e0
    NamedMap mThings;                        // 0x2f0
    std::shared_ptr<Archive> archive() const { return mArchive; }
};
struct ArchiveEntry { std::shared_ptr<Archive> mArchive; void* mData; };                // the file and where the thing is in it
struct Archive {
    // 0x1046b30, shortened here (a null pointer ends in __throw_bad_weak_ptr there too)
    __attribute__((noinline)) ArchiveEntry find(const char* name) const { return {std::shared_ptr<Archive>(mSelf), findData(name)}; }
    void* findData(const char* name) const;                                             // 0x1046c00
    std::weak_ptr<Archive> mSelf;
};
// 0x0023df0: into a buffer of its own
__attribute__((noinline)) SharedName copyName(const char* data, size_t length) {
    char* buffer = new char[length + 1];
    std::shared_ptr<char> owner(buffer, std::default_delete<char[]>());
    memcpy(buffer, data, length);
    buffer[length] = 0;
    return SharedName(owner, buffer, length);
}
Named* newNamed(ArchiveEntry entry, Drawer* drawer);
__attribute__((noinline)) std::shared_ptr<Named> makeNamed(ArchiveEntry entry, Drawer* drawer) {      // 0x102e530, shortened here
    return std::shared_ptr<Named>(newNamed(entry, drawer));
}

template <int N> struct NamedStore : NamedStoreHead<N> {
    std::shared_ptr<Named> get(const Name& name);
};
template <int N> __attribute__((noinline)) std::shared_ptr<Named> NamedStore<N>::get(const Name& name) {
    SharedName key(nullptr, name.data(), name.size());
    auto it = this->mThings.find(key);
    if (it != this->mThings.end()) return it->second;
    std::shared_ptr<Owner<N>> owner = this->mOwner;
    if (!isAlive(owner)) return {};
    key = copyName(name.data(), name.size());
    ArchiveEntry entry = this->archive()->find(key.data());
    if (!entry.mData) return {};
    std::shared_ptr<Named> thing = makeNamed(entry, owner->drawer());
    if (!thing) return {};
    this->mThings.emplace(key, thing);
    return thing;
}
template <int N> __attribute__((used)) void getTwo(NamedStore<N>* s, const Name& a, const Name& b) { s->get(a); s->get(b); }    // some caller
template void getTwo<1>(NamedStore<1>*, const Name&, const Name&);
template void getTwo<2>(NamedStore<2>*, const Name&, const Name&);
template void getTwo<3>(NamedStore<3>*, const Name&, const Name&);
}
// 0x0940a10 (find) is not matched: all instructions fit, but three branches leave through another copy of the "not found" return.
// family 0x0940c20 _ZNSt3__112__hash_tableINS_17__hash_value_typeI10SharedNameNS_10shared_ptrIN3per5NamedEEEEENS_22__unordered_map_hasherIS2_S7_14SharedNameHashLb1EEENS_21__unordered_map_equalIS2_S7_NS4_10NamedEqualELb1EEENS_9allocatorIS7_EEE21__construct_node_hashIRS2_JRS6_EEENS_10unique_ptrINS_11__hash_nodeIS7_PvEENS_22__hash_node_destructorINSE_ISN_EEEEEEmOT_DpOT0_
