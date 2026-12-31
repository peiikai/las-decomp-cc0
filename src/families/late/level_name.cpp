// Compares the name of a level with a text. Not in the game as a function of its own: linked into map_textures.cpp.
#include "level_name.h"
namespace maps {
bool LevelName::equals(const char* text, size_t length) const { return mLength == length && isSame(mText, text, text + length); }
}
