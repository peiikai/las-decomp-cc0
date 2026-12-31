#pragma once
#include <memory>

// One line of a table together with the file that it stands in, which stays loaded as long. All names in this file are ours.
template <class T>
class TableEntry {
public:
    TableEntry() : mEntry(nullptr) {}
    TableEntry(std::shared_ptr<const void> file, const T* entry) : mFile(file), mEntry(entry) {}

    std::shared_ptr<const void> mFile;  // 0x00
    const T* mEntry;                    // 0x10
};

// The lines of a table by number.
template <class T, unsigned Count>
struct ParamTable {
    TableEntry<T> find(int index) const {
        if (unsigned(index) >= Count) return TableEntry<T>();
        return TableEntry<T>(mFile, mEntries[index]);
    }

    std::shared_ptr<const void> mFile;  // 0x00
    const T* mEntries[Count];           // 0x10
};

// One line of a sheet of the game, as it stands in the file.
struct GlobalFlagParam {
    const char* mName;  // 0x00
    size_t mLength;     // 0x08
    int mIndex;         // 0x10
};

// A loaded sheet. The lines stand in the file, which every one of them keeps loaded.
struct GlobalFlagSheet {
    struct Lines {
        char _00[0x20];
        const GlobalFlagParam* mLines;  // 0x20
        unsigned mCount;                // 0x28
    };
    TableEntry<GlobalFlagParam> at(size_t i) const {
        const GlobalFlagParam* entry = &mLines->mLines[i];
        TableEntry<GlobalFlagParam> result;
        if (entry != nullptr) result = TableEntry<GlobalFlagParam>(mFile, entry);
        return result;
    }

    char _00[0x60];
    std::shared_ptr<const Lines> mFile;  // 0x60
    const Lines* mLines;                 // 0x70
};

// datasheets/GlobalFlags.gsheet by the number of the flag. Its find() is not the one of the template (the number is made longer first).
struct GlobalFlagTable {
    void load(const std::shared_ptr<const GlobalFlagSheet>& sheet);  // 0x08252f0
    TableEntry<GlobalFlagParam> find(int index) const;                // 0x0825550

    std::shared_ptr<const GlobalFlagSheet> mSheet;  // 0x00
    const GlobalFlagParam* mEntries[2048];           // 0x10
};

// One line of datasheets/WarpPoint.gsheet.
struct WarpPointParam {
    char _00[0x10];
    int mIndex;     // 0x10
    bool mIsCounted;  // 0x14, a guess: these are the ones that can be found
    char _15[0x3b];
};
struct WarpPointSheet {
    struct Lines {
        char _00[0x20];
        const WarpPointParam* mLines;  // 0x20
        unsigned mCount;               // 0x28
    };
    TableEntry<WarpPointParam> at(size_t i) const {
        const WarpPointParam* entry = &mLines->mLines[i];
        TableEntry<WarpPointParam> result;
        if (entry != nullptr) result = TableEntry<WarpPointParam>(mFile, entry);
        return result;
    }

    char _00[0x60];
    std::shared_ptr<const Lines> mFile;  // 0x60
    const Lines* mLines;                 // 0x70
};

// The points to warp to by number.
struct WarpPointTable {
    void load(const std::shared_ptr<const WarpPointSheet>& sheet);  // 0x08256f0

    std::shared_ptr<const WarpPointSheet> mSheet;  // 0x000
    const WarpPointParam* mEntries[64];            // 0x010
    size_t mCount;                                 // 0x210
};
