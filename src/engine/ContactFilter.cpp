// build: lto
// Calls the function somebody has set for contacts. Names are ours.
#include <cstdint>
#include <functional>

#define USED __attribute__((used))

namespace engine {
class ContactFilter {
public:
    virtual ~ContactFilter();
    void call(int kind, void* first, void* second, uint32_t flags);
    char _8[8];
    std::function<void(int, void*, void*, uint32_t)> mFunction;     // +0x10
};
// 0x10c5790 _ZNKSt3__18functionIFviPvS1_jEEclEiS1_S1_j
// 0x10c5780, matched with the family's files:
USED void ContactFilter::call(int kind, void* first, void* second, uint32_t flags) {
    if (mFunction) mFunction(kind, first, second, flags);
}
USED void callAgain(std::function<void(int, void*, void*, uint32_t)>& f) { f(1, nullptr, nullptr, 0); }
}  // namespace engine
