// A constructor of the record in actor/Birth.h that the callers only see at link time.
// build: lto ../lib/types.cpp
#include "actor/Birth.h"
namespace birth {
struct Birth40 : Birth<40> { Birth40(unsigned short kind, int number); };
Birth40::Birth40(unsigned short kind, int number) : Birth<40>(kind, number) {}
}
