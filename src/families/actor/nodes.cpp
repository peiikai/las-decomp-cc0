// build: lto ../lib/types.cpp
// Things in a tree that pass on whether they are active. The owner of a tree counts who is walking through it (visited.cpp).
// Names are guesses.
#include "engine/CallList.h"
#define USED __attribute__((used))

struct TreeEntry;
struct TreeOwner {                                                       // the owner of a tree
    void left();
    char _0[0x90]; int mVisits;
};

struct TreeNode {
    enum : unsigned { cParentActive = 2, cNeeded = 0x17, cOff = 0x40000000 };
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void entered(); virtual void leftAlone(); virtual void changed();      // +0x40, +0x48, +0x50
    static bool active(unsigned flags) { return (flags & (cOff | cNeeded)) == cNeeded; }
    void setParentActive(bool on) {
        bool was = active(mFlags);
        if (on) mFlags |= cParentActive; else mFlags &= ~cParentActive;
        if (was != active(mFlags)) changed();
    }
    void tell() { if (active(mFlags)) entered(); else leftAlone(); }
    int count() const { return (int)mKids.size(); }
    std::shared_ptr<TreeNode> kid(int i) const { return mKids[i]; }
    void passOn();
    void set(bool on);
    void setHere(bool on);                                           // 0xfabb30
    char _8[0x38]; unsigned mFlags; int _44; std::weak_ptr<TreeOwner> mOwner; char _58[0x10]; std::vector<std::shared_ptr<TreeNode>> mKids;
};
// family 0x0fb5990 _ZN8TreeNode6passOnEv
USED void TreeNode::passOn() {
    size_t n = count(); auto owner = mOwner.lock(); tell();
    if (owner) {
        ++owner->mVisits; engine::ScopeExit atEnd([&owner] { owner->left(); });
        for (size_t i = 0; i < n; ++i) kid(i)->setParentActive(active(mFlags));
    }
}
// family 0x0fb5ce0 _ZN8TreeNode3setEb
USED void TreeNode::set(bool on) {
    if (mFlags & cOff) return;
    auto owner = mOwner.lock();
    if (owner) {
        size_t n = count(); ++owner->mVisits; engine::ScopeExit atEnd([&owner] { owner->left(); });
        for (size_t i = 0; i < n; ++i) kid(i)->set(on);
    }
    setHere(on);
}

// The top of a tree: has one thing below it and is the owner itself.
struct TreeRoot : TreeNode {
    void passOnAll();
    void left(); bool passOn(TreeEntry& e);
    void each(const std::function<bool(TreeEntry&)>& visit);             // 0xfa8f20
};
struct TreeRootFields { char _0[0x80]; TreeNode* mTop; char _88[8]; int mVisits; };
// family 0x0fa7bc0 _ZN8TreeRoot9passOnAllEv
USED void TreeRoot::passOnAll() {
    auto& f = *reinterpret_cast<TreeRootFields*>(this);
    ++f.mVisits; engine::ScopeExit atEnd([this] { left(); });
    tell(); if (f.mTop) f.mTop->setParentActive(active(mFlags));
    each([this](TreeEntry& e) { return passOn(e); });
}
