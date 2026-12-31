// The search for a row; in a file of its own, as in the game: the caller must not see it before link time. Used by wave_setup.cpp.
#include "actor/WaveSheet.h"

namespace per {
WaveSource WaveSheet::find(const RowName& name) const {
    const WaveFile* file = mFile.get();
    const WaveSettings* row = file->find(name, 0x68);
    if (!row) return WaveSource();
    return WaveSource(file->getFile(), row);
}
}
