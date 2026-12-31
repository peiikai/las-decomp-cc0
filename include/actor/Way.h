#pragma once
// The way a thing moves: an interface, and the one that stands still, used when nothing else is given. It lives as long as the game, so the
// shared pointer to it has a deleter that does nothing. Names are guesses.
#include <memory>
struct Keeps { template <class T> void operator()(T*) const {} };

struct Way {
    virtual ~Way(); virtual Way* next(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
};
struct Still : virtual Way { ~Still(); Way* next(); void v3(); void v4(); void v5(); void v6(); void v7(); void v8(); void v9(); };
extern Still gStill;          // 0x1cc6e40
inline std::shared_ptr<Still> still() { return std::shared_ptr<Still>(&gStill, Keeps()); }

struct WayGoal { const void* mPlace; void* mEnd; };
struct WayRoute;
struct WayStep { char _0[0x80]; WayRoute* mWay; char _88[0x482]; bool mIsUsed; };
template <int At> struct WayMover { char _0[At]; char mPlace[16]; void* mEnd; float mTime; };
void wayTo(std::shared_ptr<Way>* out, WayRoute* route, const WayGoal& to, float time);          // 0x00f3c40
void wayOf(std::shared_ptr<Way>* out, WayStep* s, const WayGoal& to, float time);          // 0x00f3bb0
