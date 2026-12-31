// The place of a record, set in a file of its own as in the game: it is only put in at link time, see births_split.cpp.
#include "actor/Birth.h"
namespace birth { void placeAt72(Birth<72>& birth, const Spot& there) { birth.mSpot = there; } }
