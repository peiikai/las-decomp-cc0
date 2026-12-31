// A reference to one item of a table that belongs to something shared, for items of every size used. Names are guesses.
// build: lto
#include <memory>

namespace per {
struct Resource;
template <int SIZE, int N = 0> struct Item { char _0[SIZE]; };
template <class T> struct Ref {
    std::shared_ptr<Resource> mResource;                                // keeps the item alive
    T* mItem;                                                           // 0x10
    Ref() : mItem(nullptr) {}
    Ref(std::shared_ptr<Resource> resource, T* item) : mResource(resource), mItem(item) {}
};
struct Tables { char _0[0x20]; char* mItems; };
struct Reader {
    char _0[0x60];
    std::shared_ptr<Resource> mResource;                                // 0x60
    Tables* mTables;                                                    // 0x70
    template <class T> __attribute__((noinline)) Ref<T> get(unsigned i) const {
        T* item = (T*)mTables->mItems + i;
        if (!item) return Ref<T>();
        return Ref<T>(mResource, item);
    }
};
void use(const void* item);
template <class T> __attribute__((used)) void useItem(const Reader& r, unsigned i) { use(r.get<T>(i).mItem); }
template <class T> __attribute__((used)) void useItems(const Reader& r, unsigned i) { use(r.get<T>(i).mItem); use(r.get<T>(i + 1).mItem); }
#define SIZE(n) template void useItem<Item<n>>(const Reader&, unsigned); template void useItems<Item<n>>(const Reader&, unsigned);
SIZE(0x90) SIZE(0xc) SIZE(0x18) SIZE(0x38) SIZE(0x28)
}
// family 0x0148410 _ZNK3per6Reader3getINS_4ItemILi144ELi0EEEEENS_3RefIT_EEj
// family 0x01485e0 _ZNK3per6Reader3getINS_4ItemILi12ELi0EEEEENS_3RefIT_EEj
// family 0x0a4ca50 _ZNK3per6Reader3getINS_4ItemILi24ELi0EEEEENS_3RefIT_EEj
// family 0x0cd0c30 _ZNK3per6Reader3getINS_4ItemILi56ELi0EEEEENS_3RefIT_EEj
// family 0x0cd1070 _ZNK3per6Reader3getINS_4ItemILi40ELi0EEEEENS_3RefIT_EEj
