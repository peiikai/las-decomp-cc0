// level: O3
// Sorts a list of things to draw by their priority, from 0 to 127. The list is the intrusive list of the system's
// utility library; the other names are guesses.
#include <algorithm>
#include <stddef.h>

namespace util {
struct ListNode {
    ListNode* mPrev;
    ListNode* mNext;
    ListNode() : mPrev(this), mNext(this) {}
    void linkPrev(ListNode* node) {              // puts the ring of node before this one
        ListNode* last = node->mPrev;
        node->mPrev = mPrev;
        last->mNext = this;
        mPrev->mNext = node;
        mPrev = last;
    }
    void unlink(ListNode* end) {                 // takes everything from here up to end out, as a ring of its own
        ListNode* last = end->mPrev;
        mPrev->mNext = end;
        end->mPrev = mPrev;
        last->mNext = this;
        mPrev = last;
    }
    void unlink() { unlink(mNext); }
};
struct List {
    ListNode mRoot;
    bool isEmpty() const { return mRoot.mNext == &mRoot; }
    int size() const { int n = 0; for (const ListNode* p = mRoot.mNext; p != &mRoot; p = p->mNext) n++; return n; }
    ListNode* front() { return mRoot.mNext; }
    void pushBack(ListNode* node) { mRoot.linkPrev(node); }
    void popFront() { mRoot.mNext->unlink(); }
};
}

namespace per {
struct Drawing {
    char _0[0x24];
    int mGroupPriority;                          // 0x24 or a multiple of 8 more: only the distances to mNode are known
    char _28[0x78];
    unsigned char mPriority;                     // 0xa0
    char _a1[0x117];
    util::ListNode mNode;                        // 0x1b8
};
struct Drawings {
    char _0[0x18];
    util::List mList;                            // 0x18
    void sort();
};
void Drawings::sort() {
    if (mList.size() < 2u) return;
    util::List lists[128];
    while (!mList.isEmpty()) {
        util::ListNode* node = mList.front();
        node->unlink();
        const Drawing* d = (const Drawing*)((const char*)node - offsetof(Drawing, mNode));
        lists[std::min(std::max(d->mPriority + d->mGroupPriority, 0), 127)].pushBack(node);
    }
    for (int i = 0; i < 128; i++) {
        while (!lists[i].isEmpty()) {
            util::ListNode* node = lists[i].front();
            node->unlink();
            mList.pushBack(node);
        }
    }
}
}
// family 0x10e7a30 _ZN3per8Drawings4sortEv
