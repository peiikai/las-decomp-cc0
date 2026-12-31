// Rows of the data sheets, found by a number (functions f0c1f0, f0dad0, e89ab0 and about forty more). All names are guesses.
#pragma once
#include <cstring>
#include "actor/std.h"
#include "ui/Later.h"
struct SheetData;
struct Row24 { int _0; int mKind; float mColour[3]; float mTime; };         // one row of the sheet at 0x1cb24e8
template <class T> struct RowRef {                                  // the row and what keeps it alive
    RowRef() : mRow(nullptr) {}
    RowRef(std::shared_ptr<SheetData> data, T* row) : mData(data), mRow(row) {}
    template <class U> RowRef(RowRef<U>&& from) : mData(std::move(from.mData)), mRow(static_cast<T*>(from.mRow)) {}
    std::shared_ptr<SheetData> mData;
    T* mRow;
};
struct Sheet {
    char _0[0x60];
    std::shared_ptr<SheetData> mData;                               // 0x60
    void* find(int key, size_t rowSize);                            // 0x0fa6200
    RowRef<void> row(int key, size_t rowSize) {
        void* row = find(key, rowSize);
        if (!row) return RowRef<void>();
        return RowRef<void>(mData, row);
    }
};
struct Flashes {                                                    // the sheet at 0x1cb24e8, loaded elsewhere
    std::shared_ptr<Sheet> mSheet;
    static Flashes* sInstance;
    static Flashes& instance() {
        if (!sInstance) sInstance = new Flashes;
        return *sInstance;
    }
    RowRef<Row24> row(int key) {
        Sheet* sheet = mSheet.get();
        if (!sheet) return RowRef<Row24>();
        return sheet->row(key, sizeof(Row24));
    }
};
struct FlashLayer;
LAYER_POINTER(FlashLayer)
struct FlashLayer : UiLayer {                                       // a colour over the whole picture (guess)
    enum { cKind = 0x22 };
    char _8[0x88 - 0x8];
    struct Black* mPicture;                                         // 0x88
    int mKind; float mTime; int _98; int mHow; bool mIsRunning; char _a1[0xc4 - 0xa1];
    float mColour[3];                                               // 0xc4
    void start();                                                   // 0x0e8b420
    void start(RowRef<Row24> row, int how) {
        mKind = row.mRow->mKind;
        memcpy(mColour, row.mRow->mColour, sizeof(mColour));
        mTime = row.mRow->mTime;
        mHow = how;
        start();
    }
};
MAKER void flash(const RowRef<Row24>& row, int how) {               // 0x0f8c020
    auto layer = lockLayer<FlashLayer>(Screens::instance(), FlashLayer::cKind);
    if (layer) {
        auto shown = layer.mLayer;
        shown->start(row, how);
    }
}
