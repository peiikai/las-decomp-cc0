// Making the skeleton model of an actor: the file, the owner and what the model can do. Names are guesses.
#pragma once
#include "actor/SkeletonMover.h"
#include "actor/Angles.h"
#include "actor/SkeletonClips.h"

namespace per {
struct Manager {                                                    // PlayerManager once more, with run counts of its own
    Manager();                                                      // 0x0007370
    static void destroy(Manager* p);                                // 0x001bcf0
    static Manager& instance() {
        if (!sInstance) {
            sInstance.reset(new Manager);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x540];
    std::weak_ptr<Object> mWorld;                                   // 0x540: guess
    char _550[0x6c0 - 0x550];
    static std::unique_ptr<Manager, void (*)(Manager*)> sInstance;  // 0x1c97188
};
typedef Source ModelSource;                                         // the file, kept alive, and one model in it
struct Archive;
void findModelInto(NOESCAPE ModelSource* out, const Archive* archive, const char* name);        // 0x1046260
void modelAtInto(NOESCAPE ModelSource* out, const Archive* archive, int index);                 // 0x1047430
MAKER ModelSource findModel(const Archive* archive, const char* name) { ModelSource made; findModelInto(&made, archive, name); return made; }
MAKER ModelSource modelAt(const Archive* archive, int index) { ModelSource made; modelAtInto(&made, archive, index); return made; }

// What the model can do; the numbers are the places in its table.
struct ModelCalls {
#define V(n) virtual void v##n();
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22)
    virtual int findMaterial(const char* name);                     // 0x0b8
    V(24) V(25) V(26) V(27)
    virtual void setShadow(bool isOn);                              // 0x0e0: guess
    V(29) V(30) V(31) V(32) V(33) V(34)
    virtual void setLit(bool isOn);                                 // 0x118: guess
#undef V
    void moved();                                                   // 0x0fb6b70
    void setOffset(const nn::util::Vector3f& offset) { mOffset = offset; moved(); }
    void setScale(const nn::util::Vector3f& scale) { mScale = scale; moved(); }
    char _8[0x78];
    nn::util::Vector3f mOffset;                                     // 0x80
    char _90[0x10];
    nn::util::Vector3f mScale;                                      // 0xa0
    char _b0[0x148 - 0xb0];
    struct Shape* mShape;                                           // 0x148
};
}
