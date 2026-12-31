// The pictures of the map that a level needs: asks for the files, takes what is there already and gives back something to wait for. Names are guesses.
// build: lto ../lib/types.cpp level_name.cpp
#include <atomic>
#include <string.h>
#include <vector>
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#include "level_name.h"
#define USED __attribute__((used))
namespace maps {
template <int N> struct Tag {};
struct Path {
    Path() : mLength(0) { memset(mText, 0, sizeof(mText)); }
    char mText[0x104]; size_t mLength;
};
struct PathStream { PathStream(Path& path); ~PathStream(); char _0[0xf0]; };       // 0x085a520, 0x085a920
void format(Path& out, const Name& form, const LevelName& name);                    // 0x085a630
}
// ---- one number for each function
namespace maps {
typedef After<Tag<60>>::Ending Ending60;
struct Base60a { virtual ~Base60a(); }; struct Base60b { virtual ~Base60b(); };
struct Texture60;
struct Load60 {                                                      // Load52 of work_load.cpp: a file that is still being read
    void wait();                                                     // 0x003dc20
    bool isReady() const { return !mCount.load(std::memory_order_acquire); }
    std::shared_ptr<Texture60> content() { wait(); return mContent; }
    char _0[0x38];
    std::shared_ptr<Texture60> mContent;                             // 0x38
    char _48[0x30];
    std::atomic<int> mCount;                                         // 0x78
};
struct Picture60;
struct Handle60 {
    bool isThere() const {
        if (mLoad) return bool(mLoad->content());
        return bool(mContent);
    }
    bool isWaiting() const { return mLoad && !mLoad->isReady(); }
    void pictureInto(NOESCAPE std::shared_ptr<Picture60>* out) const;
    MAKER std::shared_ptr<Picture60> picture() const { std::shared_ptr<Picture60> made; pictureInto(&made); return made; }        // 0x085a9b0
    std::shared_ptr<Load60> mLoad; std::shared_ptr<Texture60> mContent;
};
struct Handles60 : std::vector<Handle60> {
    const Handle60* first() const { return &*begin(); }
    const Handle60* last() const { return &*end(); }
    Handles60() {}
    Handles60(Handles60&&) = default;
    __attribute__((noinline)) Handles60(const Handles60& o) : std::vector<Handle60>(o) {}                       // 0x085af90
};
struct Loader60 {                                                    // ResourceLoader
    Loader60();                                                      // 0x0fb9660
    static Loader60* instance() {
        if (!sInstance) sInstance = new Loader60;
        return sInstance;
    }
    void find(NOESCAPE Handle60* out, const Name& path);
    MAKER Handle60 request(const Name& path) { Handle60 handle; find(&handle, path); return handle; }        // 0x0fbbe50
    char _0[0x4b8];
    static Loader60* sInstance;                                      // 0x1cc6db8
};
struct Pictures60 {                                                  // guess: all pictures by name
    Pictures60() { mFlags.a = true; mFlags.b = false; mFlags.c = false; }
    static Pictures60& instance() {
        if (!sInstance) sInstance = new Pictures60;
        return *sInstance;
    }
    void add(std::shared_ptr<Picture60> picture);                  // 0x1032330
    void* _0 = nullptr; void* _8 = nullptr; void* _10 = nullptr;
    struct Flags { Flags() : all(0) {} union { struct { bool a, b, c; }; long all; }; } mFlags;                            // 0x18
    void* _20 = nullptr; void* _28 = nullptr; void* _30 = nullptr;
    static Pictures60* sInstance;                                    // 0x1cc8d50
};
struct Already60 : virtual Base60a, virtual Base60b, virtual Ending60 {};
extern Already60 gAlready60;                                         // 0x1cc6e40
struct NoDelete60 { void operator()(Already60*) const {} };
struct All60 : Ending60 {};                                          // over when all others are
struct EndingOf60 { std::shared_ptr<Ending60> operator()(const Handle60& handle) const; };
typedef std::function<std::shared_ptr<Ending60>(const Handle60&)> EndingFrom60;
void allInto60(NOESCAPE std::shared_ptr<All60>* out, const Handle60* from, const Handle60* to, const EndingFrom60& endingOf);
MAKER std::shared_ptr<All60> allOf60(const Handle60* from, const Handle60* to, EndingFrom60 endingOf) { std::shared_ptr<All60> made; allInto60(&made, from, to, endingOf); return made; }     // 0x085ad60
struct Then60 { Handles60 mWaiting; void operator()(Tag<60>) const; };
struct Level60 {
    std::shared_ptr<Ending60> loadPictures();
    char _0[0x88];
    LevelName mName;                                                 // 0x88
};
// family 0x08561d0 _ZN4maps7Level6012loadPicturesEv
USED std::shared_ptr<Ending60> Level60::loadPictures() {
    std::vector<Handle60> files;
    Handles60 waiting;
    Loader60* loader = Loader60::instance();
    if (mName.is("Field") || mName.startsWith("Lv")) {
        Path path;
        PathStream stream(path);
        format(path, Name("map/{0}.bntx", 12), mName);
        files.push_back(loader->request(Name(path.mText, path.mLength)));
    } else if (mName.equals("Ending", 6)) {
        files.push_back(loader->request(Name("map/Field.bntx", 14)));
        files.push_back(loader->request(Name("map/Lv09WindFishsEgg.bntx", 25)));
    } else if (mName.equals("KanaletCastle", 13)) {
        files.push_back(loader->request(Name("map/Field.bntx", 14)));
    }
    for (const Handle60& file : files) {
        if (file.isWaiting()) waiting.emplace_back(file);
        else if (file.isThere()) Pictures60::instance().add(file.picture());
    }
    if (waiting.size() == 0) return std::shared_ptr<Already60>(&gAlready60, NoDelete60());
    std::shared_ptr<All60> all = allOf60(waiting.first(), waiting.last(), EndingOf60());
    After<Tag<60>>::end(all, Then60{waiting});
    return all;
}
USED void useLevel60(Loader60* l, const Name& n, const Handle60& h, const EndingFrom60& f, Handles60* p) { l->request(n); h.picture(); allOf60(&h, &h, f); new (p) Handles60(*p); }
}
