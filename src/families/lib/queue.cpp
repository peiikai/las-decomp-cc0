// build: lto
// A list of calls to make later: each entry is a function that owns one object and is moved into the list. Names are guesses.
#include <deque>
#include <functional>
#include <memory>

#define KEEP __attribute__((used))

namespace per {
template <int N> struct Task { void run(); };
template <int N> KEEP void later(std::deque<std::function<void()>>& calls, std::shared_ptr<Task<N>> task) {
    auto call = [task = std::move(task)]() { task->run(); };
    calls.emplace_back(std::move(call));
}
template void later<0>(std::deque<std::function<void()>>&, std::shared_ptr<Task<0>>);
template void later<1>(std::deque<std::function<void()>>&, std::shared_ptr<Task<1>>);
}

// Matched against the game (one address of each family):
// family 0x00125d0 _ZNSt3__15dequeINS_8functionIFvvEEENS_9allocatorIS3_EEE12emplace_backIJZN3per5laterILi0EEEvRS6_NS_10shared_ptrINS8_4TaskIXT_EEEEEEUlvE_EEEvDpOT_
