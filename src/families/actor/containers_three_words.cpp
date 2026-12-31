// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_three_words {
struct PPI { void* p; void* q; int i; };
template <class T> struct Vec {
    typedef std::vector<T> V;
    KEEP static void a(V& v, const T& e) { v.push_back(e); }
};
template struct Vec<PPI>;
} }

// family 0x0910c10 _ZNSt3__16vectorIN3per22containers_three_words3PPIENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
