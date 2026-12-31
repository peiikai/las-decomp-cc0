// build: lto
// More versions of the functions in containers.cpp. Their callees differ in the counts, so they need element types of their own.
#include <functional>
#include <memory>
#include <vector>

#define KEEP __attribute__((used))

namespace per {
struct SeldomIs { int id; };                 // the pointers are released out of line (0x7a680)
struct GrewOnce { int id; };                 // 0x8f05a0
struct GrewTwice { int id; };                // 0xe09ea0
template <class T> KEEP void append(std::vector<std::shared_ptr<T>>& v, const std::shared_ptr<T>& p) { v.push_back(p); }
template <class T> KEEP void append(std::vector<std::shared_ptr<T>>& v, std::shared_ptr<T>&& p) { v.push_back(std::move(p)); }
#define VECTOR(T) template void append(std::vector<std::shared_ptr<T>>&, const std::shared_ptr<T>&); template void append(std::vector<std::shared_ptr<T>>&, std::shared_ptr<T>&&);
VECTOR(SeldomIs) VECTOR(GrewOnce) VECTOR(GrewTwice)

struct StoredArgument { int _0; };           // the functions mostly sit inside their std::function (0x5d920)
using Call = std::function<void(StoredArgument&)>;
KEEP void append(std::vector<Call>& v, const Call& c) { v.push_back(c); }
KEEP void reserve(std::vector<Call>& v, size_t n) { v.reserve(n); }
}
template class std::vector<std::shared_ptr<per::SeldomIs>>;
template class std::vector<std::shared_ptr<per::GrewOnce>>;
template class std::vector<std::shared_ptr<per::GrewTwice>>;

// Matched against the game (one address of each family):
// family 0x005d580 _ZNSt3__16vectorINS_8functionIFvRN3per14StoredArgumentEEEENS_9allocatorIS6_EEE7reserveEm
// family 0x0dfbd00 _ZNSt3__16vectorINS_8functionIFvRN3per14StoredArgumentEEEENS_9allocatorIS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
// family 0x005d920 _ZNSt3__114__split_bufferINS_8functionIFvRN3per14StoredArgumentEEEERNS_9allocatorIS6_EEED2Ev
// family 0x007a680 _ZNSt3__114__split_bufferINS_10shared_ptrIN3per8SeldomIsEEERNS_9allocatorIS4_EEED2Ev
// family 0x08f05a0 _ZNSt3__114__split_bufferINS_10shared_ptrIN3per8GrewOnceEEERNS_9allocatorIS4_EEED2Ev
// family 0x0e09ea0 _ZNSt3__114__split_bufferINS_10shared_ptrIN3per9GrewTwiceEEERNS_9allocatorIS4_EEED2Ev
// family 0x007a4a0 _ZNSt3__110shared_ptrIN3per8SeldomIsEED2Ev
// family 0x007a3d0 _ZNSt3__16vectorINS_10shared_ptrIN3per8SeldomIsEEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// family 0x006f0f0 _ZNSt3__16vectorINS_10shared_ptrIN3per8SeldomIsEEENS_9allocatorIS4_EEE21__push_back_slow_pathIS4_EEvOT_
// family 0x08ee680 _ZNSt3__16vectorINS_10shared_ptrIN3per8GrewOnceEEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// family 0x0d068e0 _ZNSt3__16vectorINS_10shared_ptrIN3per8GrewOnceEEENS_9allocatorIS4_EEE21__push_back_slow_pathIS4_EEvOT_
// family 0x100f910 _ZNSt3__16vectorINS_10shared_ptrIN3per9GrewTwiceEEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// family 0x0e09b30 _ZNSt3__16vectorINS_10shared_ptrIN3per9GrewTwiceEEENS_9allocatorIS4_EEE21__push_back_slow_pathIS4_EEvOT_
