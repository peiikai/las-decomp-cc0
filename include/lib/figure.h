#pragma once
// The figure of a person that is put together from the parts a row of the data sheet names ("NpcChefBear"). The constructor is in lib/figure.cpp.
// All names are guesses; offsets from the game.
#include "lib/behavior.h"
#include <memory>
#include <unordered_map>
#include <vector>

namespace per {
struct SheetData; struct FigureRow;
template <class T> struct RowRef {                               // the row and what keeps it alive, as in ui/Rows.h
    RowRef() : mRow(nullptr) {}
    RowRef(std::shared_ptr<SheetData> data, T* row) : mData(data), mRow(row) {}
    template <class U> RowRef(RowRef<U>&& from) : mData(std::move(from.mData)), mRow(static_cast<T*>(from.mRow)) {}
    std::shared_ptr<SheetData> mData;
    T* mRow;
};
struct Sheet {
    void* find(const NameRef& key, unsigned rowSize);                       // 0xfa6440
    RowRef<void> row(const NameRef& key, unsigned rowSize) {
        void* row = find(key, rowSize);
        if (!row) return RowRef<void>();
        return RowRef<void>(mData, row);
    }
    char _0[0x60];
    std::shared_ptr<SheetData> mData;                            // 0x60
};
struct Figures {                                                 // the sheet at 0x1cb8360, loaded elsewhere
    static Figures& instance() {
        if (!sInstance) sInstance = new Figures;
        return *sInstance;
    }
    RowRef<FigureRow> row(const NameRef& key) { return mSheet->row(key, 0x220); }
    std::shared_ptr<Sheet> mSheet;
    std::shared_ptr<void> m10;
    static Figures* sInstance;                                   // 0x1cb8360
};

struct Named : BaseObject {                                      // an object that knows its kind, as Object in lib/actor.h
    virtual void v11(); virtual void v12();
    virtual bool isKindOf(const Type& type) const;               // 0x68
};
struct Host : Named {};                                          // type object 0x1cab3e8
struct Looks;
template <int N> struct Hook;                                    // the parts it holds; only how often they are let go is known
struct Joint { long _0; std::shared_ptr<Hook<30>> hook; long _18; };
struct Slot { long _0; std::shared_ptr<Hook<31>> hook; };
struct Link { long _0[2]; std::shared_ptr<Hook<32>> hook; };
struct Pace {                                                    // vtable 0x1b51a70
    Pace() {}
    virtual ~Pace() {}
    alignas(16) float mValue[4];                                 // not set
};

struct Portrait : Behavior {                                       // vtable 0x1bdc570, size 0x2e0
    Portrait(const Place& place, const NameRef& name, const std::shared_ptr<Looks>& looks);          // 0x943e90
    ~Portrait() override;                                          // 0x944b50
    std::shared_ptr<Host> mHost;                                 // 0x58: the parent, if it is one
    std::shared_ptr<Looks> mLooks;                               // 0x68
    RowRef<FigureRow> mRow;                                      // 0x78
    int mKind = 0;                                               // 0x90
    long m98[6] = {};
    std::shared_ptr<Hook<0>> mc8;
    std::shared_ptr<Hook<1>> md8;
    std::shared_ptr<Hook<2>> me8;
    std::shared_ptr<Hook<3>> mf8;
    std::shared_ptr<Hook<4>> m108;
    std::shared_ptr<Hook<5>> m118;
    std::shared_ptr<Hook<6>> m128;
    std::shared_ptr<Hook<7>> m138;
    std::shared_ptr<Hook<8>> m148;
    std::shared_ptr<Hook<9>> m158;
    std::shared_ptr<Hook<10>> m168;
    std::shared_ptr<Hook<11>> m178;
    std::shared_ptr<Hook<12>> m188;
    std::shared_ptr<Hook<13>> m198;
    std::shared_ptr<Hook<14>> m1a8;
    std::shared_ptr<Hook<15>> m1b8;
    std::shared_ptr<Hook<16>> m1c8;
    std::shared_ptr<Hook<17>> m1d8;
    std::shared_ptr<Hook<18>> m1e8;
    std::shared_ptr<Hook<19>> m1f8;
    std::shared_ptr<Hook<20>> m208;
    std::unordered_map<int, Slot> mSlots;                        // 0x218
    std::unordered_map<std::shared_ptr<Hook<33>>, Link> mLinks;  // 0x240
    std::shared_ptr<Hook<21>> m268;
    long m278 = 0;
    std::shared_ptr<Hook<22>> m280;
    std::vector<Joint> mJoints;                                  // 0x290
    bool m2a8 = false, m2a9 = false;
    int m2ac = 0;
    Pace mPace;                                                  // 0x2b0
    int m2d0 = 0;
    bool m2d4 = false;
};
}
