// Goes into a level: its name says which kind of scene is made for it, and the caller gets what is over when that is ready. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "engine/Heap.h"
#include "ui/After.h"
#define USED __attribute__((used))
namespace entering { template <int N> struct Tag {}; }
// ---- one number for each function
namespace entering { template <int N> struct PanelScene44; template <int N> struct WindfishScene44; }
namespace std { inline namespace __1 {                              // their destructors stayed functions: 0x083bc20, 0x07eae40
template <> __attribute__((noinline)) inline shared_ptr<entering::PanelScene44<44>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
template <> __attribute__((noinline)) inline shared_ptr<entering::WindfishScene44<44>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
} }
namespace entering {
typedef After<Tag<44>>::Ending Ending44;
struct Base44a { virtual ~Base44a(); }; struct Base44b { virtual ~Base44b(); };
template <int N> struct Scene44 : virtual Base44a, virtual Base44b, virtual Ending44 {};
template <int N> struct PanelScene44 : Scene44<N> {};                   // a panel dungeon, 0x630 bytes
template <int N> struct WindfishScene44 : Scene44<N> {};                // the egg (Lv09), 0x430 bytes
template <int N> struct CommonScene44 : Scene44<N> {};                  // everything else, 0x410 bytes
struct Context44;                                                    // guess: in PlayerManager at 0x60
struct ArgA44; struct ArgB44; struct ArgC44;
struct Players44 {                                                   // PlayerManager
    Players44();                                                     // 0x0007370
    static void destroy(Players44* p);                               // 0x001bcf0
    static Players44& instance() {
        if (!sInstance) {
            sInstance.reset(new Players44);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    Context44* context() { return reinterpret_cast<Context44*>(_0 + 0x60); }
    char _0[0x6c0];
    static std::unique_ptr<Players44, void (*)(Players44*)> sInstance;        // 0x1c97188
};
struct Base44 {                                                      // guess: what a scene belongs to
    virtual void v0(); virtual void v44(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual bool isKindOf(const Type& t) const;                     // 0x28
};
struct Game44 : Base44 {
    std::shared_ptr<Ending44> enter(const Name& name, const ArgA44& a, const ArgB44& b, const ArgC44& c);
    void clear();                                                   // 0x083b8d0
    std::weak_ptr<Base44> mWeak;                                     // 0x08
    char _18[0x618 - 0x18];
    std::shared_ptr<Scene44<44>> mScene;                               // 0x618
};
inline std::shared_ptr<Game44> gameOf44(const std::shared_ptr<Base44>& p) {                                   // dynamicPointerCast of lib/actor.h for this base
    Base44* o = p.get();
    const Type& type = TypeOf<Game44>::get();
    if (o && o->isKindOf(type)) return std::shared_ptr<Game44>(p, static_cast<Game44*>(o));
    return std::shared_ptr<Game44>();
}
MAKER std::shared_ptr<Game44> selfOf44(const std::weak_ptr<Base44>& weak) { return gameOf44(std::shared_ptr<Base44>(weak)); }        // 0x083a280
struct Scenes44 {                                                    // makes the scenes, 4 bytes
    Scenes44() : _0(0) {}
    static void destroy(Scenes44* p);                                // 0x000c440
    static Scenes44& instance() {
        if (!sInstance) {
            sInstance.reset(new Scenes44);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    template <class T> void makeInto(NOESCAPE std::shared_ptr<T>* out, Context44* context, std::shared_ptr<Base44> game, const Name& name, const ArgA44& a, const ArgB44& b, const ArgC44& c);
    template <class T> MAKER std::shared_ptr<T> make(Context44* context, const std::shared_ptr<Base44>& game, const Name& name, const ArgA44& a, const ArgB44& b, const ArgC44& c) {      // 0x083ba40, 0x083bd30, 0x083bf40
        std::shared_ptr<T> made; makeInto(&made, context, game, name, a, b, c); return made;
    }
    int _0;
    static std::unique_ptr<Scenes44, void (*)(Scenes44*)> sInstance;  // 0x1cc6da8
};
bool isPanel44(const char* name, size_t length);                     // 0x083b980: starts with "Panel"
bool isWindfish44(const char* name, size_t length);                  // 0x083bc80: starts with "Lv09"
inline engine::Graphics& graphics44() {                               // engine::Graphics::instance() with run counts of its own
    typedef engine::Graphics G;
    if (!G::sInstance) G::sInstance = G::Pointer(new G(), &G::destroy);
    return *G::sInstance;
}
struct Then44 { Game44* mGame; void operator()(Tag<44>) const; };
// family 0x083afa0 _ZN8entering6Game445enterERK4NameRKNS_6ArgA44ERKNS_6ArgB44ERKNS_6ArgC44E
__attribute__((noinline)) std::shared_ptr<Ending44> Game44::enter(const Name& name, const ArgA44& a, const ArgB44& b, const ArgC44& c) {
    Context44* context = Players44::instance().context();
    graphics44();
    clear();
    if (isPanel44(name.data(), name.size())) mScene = Scenes44::instance().make<PanelScene44<44>>(context, selfOf44(mWeak), name, a, b, c);
    else if (isWindfish44(name.data(), name.size())) mScene = Scenes44::instance().make<WindfishScene44<44>>(context, selfOf44(mWeak), name, a, b, c);
    else mScene = Scenes44::instance().make<CommonScene44<44>>(context, selfOf44(mWeak), name, a, b, c);
    After<Tag<44>>::end(mScene, Then44{this});
    return mScene;
}
USED void useGame44(Game44& g, const Name& n, const ArgA44& a, const ArgB44& b, const ArgC44& c, Scenes44& s, const std::shared_ptr<Base44>& p) {
    g.enter(n, a, b, c); g.enter(n, a, b, c); selfOf44(g.mWeak);
    s.make<PanelScene44<44>>(nullptr, p, n, a, b, c); s.make<WindfishScene44<44>>(nullptr, p, n, a, b, c); s.make<CommonScene44<44>>(nullptr, p, n, a, b, c);
}
}
