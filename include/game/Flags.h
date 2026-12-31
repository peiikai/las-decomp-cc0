#pragma once
#include "util/StringView.h"

class EventFlags {
public:
    void set(const ore::StringView& symbol, bool value);  // 0x0dfa7b0
    bool check(const ore::StringView& symbol) const;      // 0x0dfa920
};
extern EventFlags gEventFlags;  // 0x1cc1120

class LevelFlags {
public:
    void set(int index, bool value);  // 0x0104510
};
extern LevelFlags gLevelFlags;  // 0x1cc1188
