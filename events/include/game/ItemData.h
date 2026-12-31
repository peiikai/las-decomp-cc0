#pragma once
#include <memory>
#include "util/StringView.h"

namespace event {

// The items as the game's data describes them (a table with a name for each row).
struct ItemRow {
    char _00[0x10];
    int mItemId;  // 0x10
};
class ItemSheet {
public:
    std::shared_ptr<const ItemRow> find(const ore::StringView& key) const {
        const void* row = findRow(key, 0x98);
        if (!row) return nullptr;
        std::shared_ptr<const void> file = mFile;
        return std::shared_ptr<const ItemRow>(file, static_cast<const ItemRow*>(row));
    }

private:
    const void* findRow(const ore::StringView& key, size_t rowSize) const;  // 0x0fa6440

    char _00[0x60];
    std::shared_ptr<const void> mFile;  // 0x60
};
struct ItemData {
    static ItemData& instance() {
        if (!sInstance) sInstance = new ItemData();
        return *sInstance;
    }

    std::shared_ptr<ItemSheet> mItems;  // 0x00
    std::shared_ptr<void> _10;

    static ItemData* sInstance;  // 0x1cb2990
};

}  // namespace event
