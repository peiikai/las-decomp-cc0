// The component that 0x104d610 constructs (guess: a skeleton model that moves). Names are guesses.
#pragma once
#include "actor/Part.h"

namespace per {
struct Setup;
struct Source { std::shared_ptr<Setup> mObject; void* mMore; };
template <int N> struct alignas(16) Component : PartOf<N> {
    Component(const NodeArg<ParentOf<N>>& arg);                         // 0x0fb5670
    virtual ~Component();
    char _88[0x148 - 0x88];
};
// Three objects of the physics library, each with its result behind it.
struct SweepBase { SweepBase() noexcept; char _0[0x28]; };                       // 0x1146450
struct OverlapBase { OverlapBase() noexcept; char _0[0x1c]; };                   // 0x11466b0
struct RayBase { RayBase() noexcept; char _0[0x30]; };                           // 0x1146240
struct Sweep : SweepBase { void* mResult[10] = {}; bool mFound = false; };
struct Overlap : OverlapBase { float mResult[16] = {}; bool mFound = false; };
struct Ray : RayBase { float mResult[16] = {}; bool mFound = false; };
// The weak pointer is const only so that its run counts are not those of all others.
template <int N> struct Mover : Component<N> {                          // vtable 0x1c4a050
    Mover(const NodeArg<ParentOf<N>>& arg, Source source, std::weak_ptr<const Object> owner) : Component<N>(arg), mOwner(owner), mSource(source) {}
    ~Mover();
    // 0x0fa9780 as in EntryOf; const here for the same reason (models.cpp has other counts for the pointer).
    __attribute__((noinline)) static bool isChildOf(const Node* parent, std::shared_ptr<const BeforeOf<N>> o) {
        return o && static_cast<const Node*>(static_cast<const Object*>(o.get()))->mParent.lock().get() == sharedFrom<Node>(parent->weak_from()).get();
    }
    std::weak_ptr<Object> m_148;                                        // 0x148
    std::weak_ptr<const Object> mOwner;                                 // 0x158
    Source mSource;                                                     // 0x168
    char _180[0x18];
    Sweep mSweep;                                                       // 0x198
    Overlap mOverlap;                                                   // 0x218
    Ray mRay;                                                           // 0x278
    bool m_2ec = true;
    int m_2f0 = 0, m_2f4 = 0x401;
    bool m_2f8 = false;
};
}
