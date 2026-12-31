// From the name of a camera preset to its number. In its own file: the caller only learns when linking that it throws
// nothing. All names are guesses.
#include <cstring>
#include "game/World.h"

enum { cPresetCount = 0x21 };
extern const char* const cPresetNames[cPresetCount];  // 0x1b5aa68, "Side", ...

// 0x00c8d30 _ZN13CameraPresets4findEPKcm
int CameraPresets::find(const char* name, size_t length) {
    if (name == nullptr) return -1;
    for (size_t i = 0; i < cPresetCount; i++) {
        const char* other = cPresetNames[i];
        if (other == nullptr) continue;
        if (strlen(other) != length) continue;
        const char* p = other;
        const char* end = other + length;
        const char* q = name;
        bool isEqual = true;
        while (p < end) {
            if (*q++ != *p++) {
                isEqual = false;
                break;
            }
        }
        if (isEqual) return i;
    }
    return -1;
}
