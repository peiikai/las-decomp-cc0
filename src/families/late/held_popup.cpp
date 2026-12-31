// An item that comes up out of something: creates its model and, if there is one, what dresses it. See held_items.h. Names are guesses.
// build: lto ../lib/types.cpp
#include "held_items.h"

namespace asset {
template <int N> struct Data; template <int N> struct Request; template <int N> struct File; template <int N> struct Tailor;
template <int N> struct Handle { std::shared_ptr<Data<N>> mData; std::shared_ptr<Request<N>> mRequest; };
struct LoaderBase { LoaderBase(); char _0[0x4b8]; };                // 0x0fb9660
template <int N> struct Loader : LoaderBase {                       // AssetManager with run counts of its own
    static Loader* instance() { if (!sInstance) sInstance = new Loader; return sInstance; }
    void find(NOESCAPE Handle<N>* out, const Name& path);
    MAKER Handle<N> request(const Name& path) { Handle<N> handle; find(&handle, path); return handle; }     // 0x0fbbe50
    static Loader* sInstance;                                       // 0x1cc6db8
};
template <int N> void fileOf(NOESCAPE std::shared_ptr<File<N>>* out, const Handle<N>& handle);
template <int N> MAKER std::shared_ptr<File<N>> openFile(const Handle<N>& handle) { std::shared_ptr<File<N>> made; fileOf(&made, handle); return made; }        // 0x00dbb60
template <int N> void tailorInto(NOESCAPE std::shared_ptr<Tailor<N>>* out, void* owner, const Name& name, const void* player);
template <int N> MAKER std::shared_ptr<Tailor<N>> newTailor(void* owner, const Name& name, const void* player) { std::shared_ptr<Tailor<N>> made; tailorInto<N>(&made, owner, name, player); return made; }        // 0x0e24ae0
struct Path { const char* mText; size_t mLength; };
}
// ---- one number for each function
namespace asset { struct PathName83 : Name { PathName83(Path p) : Name(p.mText, p.mLength) { if (!p.mText) mLength = 0; } }; }
namespace held {
template <int N> struct Part : Resources<N> {};
template <> struct Resources<83> : Node {};
template <> struct Holder<83> : Resources<83> {
    char _88[0x148 - 0x88];
    std::shared_ptr<Model<83>> mModel;                              // 0x148
    std::shared_ptr<asset::Tailor<83>> mTailor;                         // 0x158
    unsigned char mItem;                                            // 0x168
    char _169[0x180 - 0x169];
    asset::Path mPath;                                              // 0x180
    void setUp();
};
template <int N> inline bool alive(std::shared_ptr<Place<N>> p) { return p && !(p->mFlags & ObjectFlags::cDead); }
// family 0x0cc1620 _ZN4held6HolderILi83EE5setUpEv
USED void Holder<83>::setUp() {
    asset::Loader<83>* loader = asset::Loader<83>::instance();
    std::shared_ptr<Holder> self = selfOf<Holder>(weak_from());
    std::shared_ptr<Place<83>> owner = dynamicPointerCast<Place<83>>(mParent.lock());
    if (!alive<83>(owner)) {
        destroy(this);
        return;
    }
    asset::Handle<83> handle = loader->request(asset::PathName83(mPath));
    std::shared_ptr<asset::File<83>> file = asset::openFile<83>(handle);
    if (file) mTailor = asset::newTailor<83>(owner.get(), Name("PopItemTailorPlayer", 19), &file);
    mModel = makeModel<83>(owner, Name("ItemModel", 9), self, mItem);
    if (mModel) After<Tag<83>>::end(mModel, ReadyOne<83>{self});
    else destroy(this);
}
}
