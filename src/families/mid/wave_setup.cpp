// build: lto wave_sheet.cpp
// An attack gets its settings: which bones of the model switch it on and off. Names are guesses.
#include <functional>
#include "lib/actor.h"
#include "actor/WaveSheet.h"
#define KEEP __attribute__((used))

namespace per {
struct BoneEvent;
using Slot = std::function<void(const BoneEvent&)>;
struct TextView {                                                                         // its empty destructor gives each call a landing pad of its own
    TextView(const TextOf& t) : mText(t.mText), mLength(t.mText ? t.mLength : 0) {}
    ~TextView() {}
    const char* mText;
    size_t mLength;
};
struct ModelPart : Kind<ModelPart, Placed> {                                              // the part of an actor that knows the model (bone_calls.cpp)
    int connect(int bone, Slot slot);                                                     // 0x104a190
    bool disconnect(int bone, int id);                                                    // 0x104a400
    char _44[0x3c];
};
struct Wave : ModelPart {
    void setSettings(const RowName& name);
    void setSettings(const WaveSource& source);
    int findBone(const char* name, size_t length) const;                                  // 0x00cc940
    void onFirst(const BoneEvent& event);
    void onSecond(const BoneEvent& event);
    int find(const TextView& name) const { return findBone(name.mText, name.mLength); }
    int mFirst, mSecond;                                                                  // 0x80: the numbers of the two calls
    WaveSource mSource;                                                                   // 0x88
    int mFirstBone, mSecondBone;                                                          // 0xa0
};
KEEP void Wave::setSettings(const WaveSource& source) {
    auto self = sharedFrom<Wave>(weak_from());
    if (mFirst) { disconnect(mFirstBone, mFirst); mFirst = 0; }
    if (mSecond) { disconnect(mSecondBone, mSecond); mSecond = 0; }
    mFirstBone = mSecondBone = -1;
    WaveSource now(source.mFile, source.mSettings);
    mSource = std::move(now);
    if (!mSource.mSettings) return;
    mFirstBone = find(mSource.mSettings->mFirstBone);
    mSecondBone = find(mSource.mSettings->mSecondBone);
    if (mFirstBone == -1) return;
    mFirst = connect(mFirstBone, [self](const BoneEvent& event) { self->onFirst(event); });
    if (mSecondBone != -1) mSecond = connect(mSecondBone, [self](const BoneEvent& event) { self->onSecond(event); });
}
KEEP void Wave::setSettings(const RowName& name) {
    WaveSource source;
    if (name.mLength) source = WaveSheet::instance().find(name);
    setSettings(source);
}
}
// family 0xcc640 _ZN3per4Wave11setSettingsERKNS_10WaveSourceE
// family 0xcc4c0 _ZN3per4Wave11setSettingsERKNS_7RowNameE
