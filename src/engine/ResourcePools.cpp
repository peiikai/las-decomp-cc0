// build: lto
// The object that all things of two kinds come from and go back to. Names are ours.
#include <cstddef>
#include <memory>

#define USED __attribute__((used))

namespace engine {
struct FirstKind;
struct SecondKind;
class ResourcePools {
public:
    ResourcePools() noexcept;                 // 0x10cffa0
    static ResourcePools& get();
    static void destroy(ResourcePools* pools);      // 0x10d0000
    void remove(FirstKind* object);     // 0x10d0da0
    void remove(SecondKind* object);    // 0x10d0930
    char _0[0x1e0];
};
std::unique_ptr<ResourcePools, void (*)(ResourcePools*)> gResourcePools(nullptr, nullptr);        // 0x1ccf6e8
inline ResourcePools& ResourcePools::get() {
    if (!gResourcePools) gResourcePools = std::unique_ptr<ResourcePools, void (*)(ResourcePools*)>(new ResourcePools, &ResourcePools::destroy);
    return *gResourcePools;
}
template <class T> struct PoolDelete {
    void operator()(T* object) const { ResourcePools::get().remove(object); }
};
// 0x10d1810 _ZNSt3__120__shared_ptr_pointerIPN6engine9FirstKindENS1_10PoolDeleteIS2_EENS_9allocatorIS2_EEE16__on_zero_sharedEv
// 0x10d6660 _ZNSt3__120__shared_ptr_pointerIPN6engine10SecondKindENS1_10PoolDeleteIS2_EENS_9allocatorIS2_EEE16__on_zero_sharedEv
USED void keepFirst(std::shared_ptr<FirstKind>* place, FirstKind* object) { new (place) std::shared_ptr<FirstKind>(object, PoolDelete<FirstKind>()); }
USED void keepSecond(std::shared_ptr<SecondKind>* place, SecondKind* object) { new (place) std::shared_ptr<SecondKind>(object, PoolDelete<SecondKind>()); }
}  // namespace engine
