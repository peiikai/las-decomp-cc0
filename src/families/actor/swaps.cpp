// build: lto
// Members of library templates whose types were used in their own way. Names are guesses.
#include "lib/captures.h"

namespace per {
struct Swapped { int id; };                                          // nearly always at least one of the two sits in its buffer (0xedc550)
KEEP void swap(std::function<void(Swapped&)>& a, std::function<void(Swapped&)>& b) { a.swap(b); }
KEEP void swapTwice(std::function<void(Swapped&)>* a, std::function<void(Swapped&)>* b) { a[0].swap(b[0]); a[1].swap(b[1]); }

KEEP void destroy(std::vector<std::shared_ptr<Type<118>>>* v) { v->~vector(); }     // 0x7c9c0

struct First { int id; };                                            // vectors of pointers that grew
struct Second { int id; };
template <class T> KEEP void append(std::vector<T*>& v, T* p) { v.push_back(p); }
template <class T> KEEP void appendTwo(std::vector<T*>& v, T* const* p) { v.push_back(p[0]); v.push_back(p[1]); }
template void append(std::vector<First*>&, First*); template void appendTwo(std::vector<First*>&, First* const*);
template void append(std::vector<Second*>&, Second*); template void appendTwo(std::vector<Second*>&, Second* const*);
}
// family 0x0edc550 _ZNSt3__18functionIFvRN3per7SwappedEEE4swapERS5_
// family 0x00988d0 _ZNSt3__16vectorIPN3per5FirstENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
// family 0x009b250 _ZNSt3__16vectorIPN3per6SecondENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
