// Lists of weak pointers
#include <memory>
#include <vector>
#define USED __attribute__((used))
struct Weak {};                                                     // stands for the class pointed to
USED void drop(std::vector<std::weak_ptr<Weak>>* p) { p->~vector(); }
// family 0x0e12570 _Z4dropPNSt3__16vectorINS_8weak_ptrI4WeakEENS_9allocatorIS3_EEEE
