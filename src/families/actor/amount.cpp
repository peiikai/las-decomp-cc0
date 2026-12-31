// Event actions that change the number of something the player has, by their parameter "amount". Names are guesses.
// 0x84 is a 16-bit number that stays between 0 and a maximum; in mode 1 (0x120; guess: a harder game) twice as much is taken away.
#include <cstddef>


struct Text { const char* data; size_t length; Text(const char* s) : data(s), length(__builtin_strlen(s)) {} };
struct Params { const void* mData; ~Params() {} };                   // the parameters of an event action, read by name
struct Saved { char _0[0x84]; short mAmount; char _86[0x9a]; unsigned char mMode; };

int getInt(const Params& p, const Text& name);                       // 0x109f860
struct Belongings {
    short most() const;                                              // 0xdf8260
    void set(short n) { short m = most(); mSaved->mAmount = n < 0 ? 0 : m < n ? m : n; }
    void add(int n) { set(mSaved->mAmount + n); }
    void take(int n) { int lost = mSaved->mMode == 1 ? n * 2 : n; set(mSaved->mAmount - lost); }
    Saved* mSaved;
};
extern Belongings gBelongings;                                       // 0x1cc1368

// family 0x0d6be70 _Z9addAmountRK6Params
void addAmount(const Params& p) { int n = getInt(Params(p), "amount"); gBelongings.add(n); }
// family 0x0d7c870 _Z10takeAmountPvRK6Params
void takeAmount(void*, const Params& p) { int n = getInt(Params(p), "amount"); gBelongings.take(n); }
