// A local shared pointer whose owner is let go of at the end of the block, for lifted functions. Owner is in the head that tools/lift.py writes, in front of this.
#pragma once
struct Holds {
    Owner* mOwner;
    ~Holds() { if (mOwner) mOwner->__release_shared(); }
};
#define HOLDS(owner) Holds holds{(Owner*)(owner)}
