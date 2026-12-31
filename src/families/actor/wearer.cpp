// build: lto
#include <cstddef>
#include <memory>
#include <vector>
#define USED __attribute__((used, noinline))
#define NOESCAPE __attribute__((noescape))
#define MAKER __attribute__((noinline))
namespace per {
struct Resource;
enum Sort : unsigned char { cNoSort = 0xff }; enum Number : int { cNoNumber = -1 };      // guesses: own types, their lists have other run counts than those of plain numbers
struct Row { int mId, mItem, mEntry; };                             // goods picked for a side: an entry of an item
struct Entry {                                                      // something an item puts on its wearer
    bool isMet() const;                                             // 0x00573e0: whether all conditions hold
    int mNumber; int _4; const void* mConditions; unsigned mCount; int _14; int mKind; int mSlot;
};
struct ItemRow { char _0[0x78]; const Entry* mEntries; unsigned mCount; char _84[8]; bool mIsHidden; };
template <class T> struct RefTo {                                   // a row of a table and what keeps it loaded
    RefTo() : mRow(nullptr) {}
    RefTo(const RefTo& other) : mResource(other.mResource), mRow(other.mRow) {}
    RefTo(RefTo&& other) noexcept : mResource(std::move(other.mResource)), mRow(other.mRow) { other.mRow = nullptr; }
    const T* operator->() const { return mRow; }
    explicit operator bool() const { return mRow != nullptr; }
    std::shared_ptr<Resource> mResource; const T* mRow;
};
typedef RefTo<Row> RowRef; typedef RefTo<ItemRow> ItemRef;
struct Sheet { char _0[0x28]; int mCount; };
struct Reader { char _0[0x70]; const Sheet* mSheet; int count() const { return mSheet->mCount; } };
void itemInto(NOESCAPE ItemRef* out, const Reader* reader, int index) noexcept;
void goodsInto(NOESCAPE RowRef* out, const Reader* reader, int index);
struct Items {
    MAKER ItemRef row(int index) const noexcept { ItemRef made; itemInto(&made, mReader, index); return made; }       // 0x0148410
    const Reader* mReader; void* _8;
};
struct Goods {
    MAKER RowRef row(int index) const { RowRef made; goodsInto(&made, mReader, index); return made; }                 // 0x01485e0
    const Reader* mReader; void* _8;
};
bool hasItem(int item, int count, int number) noexcept;             // 0x0148b10
struct ItemTables {
    static ItemTables* instance() { if (!sInstance) sInstance = new ItemTables(); return sInstance; }
    Items mItems; void* _10[2]; Goods mGoods[2];                    // 0x20: one for each side
    static ItemTables* sInstance;                                   // 0x1cacf28
};
// Guess: the first goods of a side the player does not have yet and may see.
// family 0x0054ac0 _ZN3per5rowOfEi
MAKER RowRef rowOf(int side) {
    int count = ItemTables::instance()->mGoods[side].mReader->count();
    for (int i = 0; i < count; ++i) {
        const RowRef goods = ItemTables::instance()->mGoods[side].row(i);
        ItemRef item = ItemTables::instance()->mItems.row(goods->mItem);
        const Entry& entry = item->mEntries[goods->mEntry];
        if (hasItem(goods->mItem, 1, entry.mNumber)) continue;
        if (entry.isMet()) return goods;
        return {};
    }
    return {};
}
struct Slot { void* _0; };
// Guess: somebody who wears the goods picked for two sides; every slot takes a sort (0xff: none) and a number.
struct Wearer {
    void pick(std::vector<Sort>& sorts, std::vector<Number>& numbers, int kind, const std::vector<RowRef>& rows) const;   // 0x0054e50
    void setSecond(int slot, unsigned char sort, int number);       // 0x00551f0
    void setFirst(int slot, unsigned char sort, int number);        // 0x0055860
    void setUp();
    char _0[0x100];
    std::vector<Slot> mFirst;                                       // 0x100
    std::vector<Slot> mSecond;                                      // 0x118
};
// family 0x0054e50 _ZNK3per6Wearer4pickERNSt3__16vectorINS_4SortENS1_9allocatorIS3_EEEERNS2_INS_6NumberENS4_IS8_EEEEiRKNS2_INS_5RefToINS_3RowEEENS4_ISE_EEEE
MAKER void Wearer::pick(std::vector<Sort>& sorts, std::vector<Number>& numbers, int kind, const std::vector<RowRef>& rows) const {
    sorts.clear();
    numbers.clear();
    const Number none = cNoNumber;
    for (size_t i = 0; mSecond.size() > i; ++i) {
        sorts.push_back(cNoSort);
        numbers.push_back(none);
    }
    for (const RowRef& row : rows) {
        if (!row) continue;
        ItemRef item = ItemTables::instance()->mItems.row(row->mItem);
        const Entry& entry = item->mEntries[row->mEntry];
        if (entry.mKind != kind || sorts[entry.mSlot] != cNoSort) continue;
        sorts[entry.mSlot] = Sort(row->mItem);
        numbers[entry.mSlot] = Number(entry.mNumber);
    }
    int count = ItemTables::instance()->mItems.mReader->count();
    for (int i = 0; i < count; ++i) {
        ItemRef item = ItemTables::instance()->mItems.row(i);
        if (item->mIsHidden) continue;
        for (size_t j = 0; j < item->mCount; ++j) {
            const Entry& entry = item->mEntries[j];
            if (entry.mKind == kind && sorts[entry.mSlot] == cNoSort && entry.isMet()) {
                sorts[entry.mSlot] = Sort(i);
                numbers[entry.mSlot] = Number(entry.mNumber);
            }
        }
    }
}
// family 0x0053f30 _ZN3per6Wearer5setUpEv
USED void Wearer::setUp() {
    std::vector<RowRef> rows;
    for (int side = 0; side < 2; ++side) rows.push_back(rowOf(side));
    std::vector<Sort> sorts;
    std::vector<Number> numbers;
    pick(sorts, numbers, 1, rows);
    std::vector<Sort> firstSorts;
    std::vector<Number> firstNumbers;
    pick(firstSorts, firstNumbers, 2, rows);
    for (size_t i = 0; mSecond.size() > i; ++i) if (sorts[i] != cNoSort) setSecond(i, sorts[i], numbers[i]);
    for (size_t i = 0; mFirst.size() > i; ++i) if (firstSorts[i] != cNoSort) setFirst(i, firstSorts[i], firstNumbers[i]);
}
USED void otherUses(std::vector<RowRef>& v, int s, const ItemTables* r, ItemRef* item, RowRef* goods, std::vector<Sort>& sorts, std::vector<Number>& numbers, int index) {
    v.reserve(s);
    new (item) ItemRef(r->mItems.row(s)); new (goods) RowRef(r->mGoods[1].row(s)); sorts.push_back(Sort(s)); numbers.push_back((const Number&)s); sorts.push_back(Sort(1)); numbers.push_back((const Number&)index); 
    v.push_back(rowOf(s)); std::vector<RowRef> other; other.push_back(rowOf(s + 1)); v.swap(other); }
}
// family 0x0054d70 _ZNSt3__16vectorIN3per5RefToINS1_3RowEEENS_9allocatorIS4_EEE21__push_back_slow_pathIS4_EEvOT_
// family 0x0057570 _ZNSt3__16vectorIN3per5RefToINS1_3RowEEENS_9allocatorIS4_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS4_RS6_EE
