#pragma once
#include <mutex>
#include "event/Timeline.h"
#include "util/FixedString.h"

// Puts the argument where the format has {0}.
struct FormatText {
    template <size_t N>
    FormatText(const char (&text)[N]) : mText(text), mSize(N - 1) {}
    const char* mText;
    size_t mSize;
};
void formatString(FixedString<0x104>& result, const FormatText& format, const ore::StringView& argument);  // 0x014a710

// A file by the hash of its name.
struct AssetId {
    unsigned mHash[4];
};
extern const AssetId cEventFiles;  // 0x1701e30

// Loads the files of the game (names are guesses).
class AssetManager {
public:
    AssetManager();  // 0x0fb9660
    event::TimelineHandle load(const ore::StringView& path);  // 0x0fbbe50

    void remove(const AssetId& id);  // 0x0fc6520
    void add(class AssetLoader* loader) {
        std::lock_guard<std::mutex> lock(mMutex);
        addNow(loader);
    }
    bool addNow(class AssetLoader* loader);  // 0x0fba110

    static AssetManager& instance() {
        if (!sInstance) sInstance = new AssetManager();
        return *sInstance;
    }

    char _000[0x470];
    std::mutex mMutex;  // 0x470
    char _490[0x28];

    static AssetManager* sInstance;  // 0x1cc6db8
};
