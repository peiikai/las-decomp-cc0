// The scene that was left is over: remembers where it leads to, drops it, clears the light on the screen, fades and goes on in the next one. Names are guesses.
// build: lto ../lib/types.cpp
#include <arm_neon.h>
#include "actor/std.h"
#include "actor/Callbacks.h"
#include "ui/After.h"
#define USED __attribute__((used))
namespace leading { template <int N> struct Tag {}; struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); }; }
// ---- one number for each function
namespace leading {
typedef After<Tag<56>>::Ending Ending56;
typedef FixedName<0x40> Name56;
struct Texture56 {                                                   // guess: counts its owners
    virtual ~Texture56(); virtual void v2(); virtual void over();   // 0x18
    std::atomic<int> mCount;                                         // 0x08
};
struct TextureRef56 {
    TextureRef56& operator=(const TextureRef56& o) {
        if (mTexture != o.mTexture) {
            Texture56* old = mTexture;
            if (old && --old->mCount <= 0) old->over();
            mTexture = o.mTexture;
            if (mTexture) ++mTexture->mCount;
        }
        return *this;
    }
    Texture56* mTexture;
};
struct Color56 { float r, g, b, a; };
struct Colors56 { Color56 mColors[3][3]; };
struct Layer56 { char _0[0xac]; Colors56 mColors; };
struct Light56 {                                                     // guess: a light over the whole screen
    void clearLayer() {
        mTextureA = mNoTexture;
        Layer56* layer = mLayer;
        for (int i = 0; i < 3; ++i) for (int k = 0; k < 3; ++k) layer->mColors.mColors[k][i] = mNoColors.mColors[k][i];
    }
    void clearOwn() { mTextureB = mNoTexture; mColors = mNoColors; }
    Layer56* mLayer;
    char _8[0x20];
    TextureRef56 mTextureA;                                          // 0x28
    char _30[0x88];
    TextureRef56 mTextureB;                                          // 0xb8
    char _c0[0x88];
    Colors56 mColors;                                                // 0x148
    char _1d8[8];
    TextureRef56 mNoTexture;                                         // 0x1e0
    Colors56 mNoColors;                                              // 0x1e8
};
struct Context56;
struct Players56 {                                                   // PlayerManager
    Players56();                                                     // 0x0007370
    static void destroy(Players56* p);                               // 0x001bcf0
    static Players56& instance() {
        if (!sInstance) {
            sInstance.reset(new Players56);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    Context56* context() { return reinterpret_cast<Context56*>(_0 + 0x60); }
    char _0[0x4d8];
    int mFrame;                                                      // 0x4d8, guess
    char _4dc[0x590 - 0x4dc];
    Light56* mLight;                                                 // 0x590
    char _598[0x6c0 - 0x598];
    static std::unique_ptr<Players56, void (*)(Players56*)> sInstance;        // 0x1c97188
};
struct Place56 { float32x4_t mAt; int mTurn; };
struct Scene56 {
    char _0[0x138];
    Name56 mNextLevel, mNextPlace;                                   // 0x138, 0x180
    float32x4_t mNextAt; int mNextTurn;                              // 0x1d0, 0x1e0
};
struct Game56 { char _0[0x618]; std::shared_ptr<Scene56> mScene; };
struct Fade56 : virtual Base1, virtual Base2, virtual Ending56 {};
struct Until56 { int mFrame; bool operator()() const; };
struct Zero56 { size_t _0[4]; };
void fadeInto56(NOESCAPE std::shared_ptr<Fade56>* out, Context56* context, NOESCAPE const std::function<bool()>& until, NOESCAPE const Zero56& from);
MAKER std::shared_ptr<Fade56> fade56(Context56* context, const std::function<bool()>& until, const Zero56& from) { std::shared_ptr<Fade56> made; fadeInto56(&made, context, until, from); return made; }      // 0x02d7430
struct Then56 {
    INL Then56(const Then56&) = default; INL Then56(Then56&&) = default;
    Then56(Game56* game, const Name56& level, const Name56& place, float32x4_t at, int turn) : mGame(game), mLevel(level), mPlace(place), mAt(at), mTurn(turn) {}
    Game56* mGame; Name56 mLevel, mPlace; float32x4_t mAt; int mTurn; void operator()(Tag<56>) const; };
struct Left56 {
    Game56* mGame;
    void operator()(Tag<56>) const {
        Game56* game = mGame;
        Players56& players = Players56::instance();
        Scene56* scene = game->mScene.get();
        Name56 level = scene->mNextLevel;
        Name56 place = scene->mNextPlace;
        float32x4_t at = scene->mNextAt;
        int turn = scene->mNextTurn;
        game->mScene.reset();
        Players56::instance().mLight->clearLayer();
        Players56::instance().mLight->clearOwn();
        std::shared_ptr<Fade56> fade = fade56(players.context(), Until56{Players56::instance().mFrame + 60}, Zero56());
        After<Tag<56>>::end(fade, Then56{game, level, place, at, turn});
    }
};
// family 0x083c210 _ZNSt3__110__function6__funcIN7leading6Left56ENS_9allocatorIS3_EEFvNS2_3TagILi56EEEEEclEOS7_
USED void useLeft56(After<Tag<56>>::Next& f, const Left56& l, const std::function<bool()>& u, const Then56& t) { f = l; f = t; fade56(nullptr, u, Zero56()); }
}
