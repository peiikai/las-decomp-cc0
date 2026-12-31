// build: lto
// The kinds of clips of an event: each is an object with the hash of its name. The six names are from the game, the
// class names are guesses.
#include <memory>
#include <stdexcept>
#define KEEP __attribute__((used))

namespace per {
struct Text { const char* mText; size_t mLength; };

template <class Clip> struct KindOf {
    KEEP KindOf(const Text& name) {
        const char* text = name.mText;
        if (!text) throw std::domain_error("null 参照です.");
        unsigned hash = 0;                       // written out here: as a function of its own the sum is put together in another order
        for (const char* p = text; *p; p++) hash ^= (hash << 5) + (hash >> 2) + (unsigned char)*p;
        mHash = hash;
    }
    virtual ~KindOf() {}
    unsigned mHash;                              // 0x08
};
#define CLIP(name) struct name; KEEP void make##name(void* p) { new (p) KindOf<struct name>(Text{#name, sizeof(#name) - 1}); }
CLIP(VibrationClip) CLIP(MaterialClip) CLIP(EffectClip) CLIP(SeClip) CLIP(BgmClip) CLIP(LightClip)
}
// family 0x0e4c960 _ZN3per6KindOfINS_13VibrationClipEEC2ERKNS_4TextE
// family 0x0e4cb80 _ZN3per6KindOfINS_12MaterialClipEEC2ERKNS_4TextE
// family 0x0e4d450 _ZN3per6KindOfINS_10EffectClipEEC2ERKNS_4TextE
// family 0x0e4d1d0 _ZN3per6KindOfINS_6SeClipEEC2ERKNS_4TextE
// family 0x0e4cfc0 _ZN3per6KindOfINS_7BgmClipEEC2ERKNS_4TextE
// family 0x0e4cda0 _ZN3per6KindOfINS_9LightClipEEC2ERKNS_4TextE
