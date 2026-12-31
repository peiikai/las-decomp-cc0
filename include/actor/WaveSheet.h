#pragma once
// The settings of an attack that a bone of the model switches on and off, and the sheet that has them. Names are guesses.
#include <memory>

namespace per {
struct TextOf { const char* mText; unsigned mLength; };                                   // a text in a file
struct SettingsFile;
struct WaveSettings { char _0[0x10]; TextOf mFirstBone, mSecondBone; };                   // 0x10, 0x20
struct WaveSource {                                                                       // the settings with the file that they are in
    std::shared_ptr<SettingsFile> mFile;
    const WaveSettings* mSettings;
    WaveSource() : mSettings(nullptr) {}
    WaveSource(const std::shared_ptr<SettingsFile>& file, const WaveSettings* settings) : mFile(file), mSettings(settings) {}
};
struct RowName { const char* mText; size_t mLength; };
struct WaveFile {
    const WaveSettings* find(const RowName& name, size_t rowSize) const;                  // 0x0fa6440
    std::shared_ptr<SettingsFile> getFile() const { return mFile; }
    char _0[0x60];
    std::shared_ptr<SettingsFile> mFile;                                                  // 0x60: keeps the rows alive
};
struct WaveSheet {                                                                        // the sheet with one row for each attack of this kind
    static WaveSheet& instance() {
        if (!sInstance) sInstance = new WaveSheet();
        return *sInstance;
    }
    WaveSource find(const RowName& name) const;                                           // actor/wave_sheet.cpp
    std::shared_ptr<WaveFile> mFile;
    static WaveSheet* sInstance;                                                          // 0x1cc3cf8
};
}
