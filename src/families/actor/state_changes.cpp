// build: lto
// The table state machine (state_table.cpp) in actors whose states are member functions, hardly ever objects.
#include "actor/StateTable.h"

namespace per {
template <int N> struct Switcher { char _0[8]; };                // was in some state before nearly every change
template <int N> struct Starter { char _0[8]; };                 // mostly set once, from no state at all
template void TableMachine<Switcher<11>, 11>::change(unsigned char);
template void TableMachine<Switcher<18>, 18>::change(unsigned char);
template void TableMachine<Switcher<15>, 15>::change(unsigned char);
template void TableMachine<Switcher<17>, 17>::change(unsigned char);
template void TableMachine<Switcher<7>, 7>::change(unsigned char);
template void TableMachine<Starter<15>, 15>::change(unsigned char);
template void TableMachine<Starter<18>, 18>::change(unsigned char);
template void TableMachine<Starter<5>, 5>::change(unsigned char);
template void TableMachine<Starter<3>, 3>::change(unsigned char);
template <int N> struct Mixed { char _0[8]; };                   // leaves an object, enters by member function
template void TableMachine<Mixed<5>, 5>::change(unsigned char);
template void TableMachine<Mixed<12>, 12>::change(unsigned char);
template void TableMachine<Mixed<14>, 14>::change(unsigned char);
template void TableMachine<Mixed<3>, 3>::change(unsigned char);
template <int N> struct Follower { char _0[8]; };                      // from member function to object, sometimes
template void TableMachine<Follower<16>, 16>::change(unsigned char);
template void TableMachine<Follower<18>, 18>::change(unsigned char);
template void TableMachine<Follower<15>, 15>::change(unsigned char);
template void TableMachine<Follower<20>, 20>::change(unsigned char);
template <int N> struct Listener { char _0[8]; };                      // the same, hardly ever listened to
template void TableMachine<Listener<16>, 16>::change(unsigned char);
template void TableMachine<Listener<20>, 20>::change(unsigned char);
template void TableMachine<Listener<17>, 17>::change(unsigned char);
template <int N> struct Beginner { char _0[8]; };                      // as Starter, but listened to less often than an object is entered
template void TableMachine<Beginner<19>, 19>::change(unsigned char);
template void TableMachine<Beginner<12>, 12>::change(unsigned char);
template void TableMachine<Beginner<7>, 7>::change(unsigned char);
template void TableMachine<Beginner<6>, 6>::change(unsigned char);
template <int N> struct Idler { char _0[8]; };                         // states that do nothing when they begin
template void TableMachine<Idler<4>, 4>::change(unsigned char);
template void TableMachine<Idler<2>, 2>::change(unsigned char);
template void TableMachine<Idler<3>, 3>::change(unsigned char);
template <int N> struct Leaver { char _0[8]; };                         // leaves states of both kinds
template void TableMachine<Leaver<2>, 2>::change(unsigned char);
template void TableMachine<Leaver<5>, 5>::change(unsigned char);
template void TableMachine<Leaver<8>, 8>::change(unsigned char);
template <int N> struct Seldom { char _0[8]; };     // states that seldom have anything to do
template void TableMachine<Seldom<14>, 14>::change(unsigned char);
template void TableMachine<Seldom<3>, 3>::change(unsigned char);
template void TableMachine<Seldom<5>, 5>::change(unsigned char);
template <int N> struct Lasting { char _0[8]; };     // states that mostly have an end of their own
template void TableMachine<Lasting<20>, 20>::change(unsigned char);
template void TableMachine<Lasting<17>, 17>::change(unsigned char);
template void TableMachine<Lasting<3>, 3>::change(unsigned char);
template <int N> struct Doer { char _0[8]; };             // states that mostly do something themselves
template void TableMachine<Doer<11>, 11>::change(unsigned char);
template void TableMachine<Doer<39>, 39>::change(unsigned char);
template void TableMachine<Doer<17>, 17>::change(unsigned char);
template <int N> struct Plain { char _0[8]; };            // nearly always a plain member function
template void TableMachine<Plain<4>, 4>::change(unsigned char);
template void TableMachine<Plain<3>, 3>::change(unsigned char);
}
// family 0x01d6f00 _ZN3per12TableMachineINS_8SwitcherILi11EEELi11EE6changeEh
// family 0x0350850 _ZN3per12TableMachineINS_8SwitcherILi18EEELi18EE6changeEh
// family 0x0517190 _ZN3per12TableMachineINS_8SwitcherILi15EEELi15EE6changeEh
// family 0x05a2f90 _ZN3per12TableMachineINS_8SwitcherILi17EEELi17EE6changeEh
// family 0x0a8b960 _ZN3per12TableMachineINS_8SwitcherILi7EEELi7EE6changeEh
// family 0x049bd40 _ZN3per12TableMachineINS_7StarterILi15EEELi15EE6changeEh
// family 0x0554a20 _ZN3per12TableMachineINS_7StarterILi18EEELi18EE6changeEh
// family 0x05b7d90 _ZN3per12TableMachineINS_7StarterILi5EEELi5EE6changeEh
// family 0x0ab0620 _ZN3per12TableMachineINS_7StarterILi3EEELi3EE6changeEh
// family 0x008ab00 _ZN3per12TableMachineINS_5MixedILi5EEELi5EE6changeEh
// family 0x01826d0 _ZN3per12TableMachineINS_5MixedILi12EEELi12EE6changeEh
// family 0x09e5610 _ZN3per12TableMachineINS_5MixedILi14EEELi14EE6changeEh
// family 0x0cbc200 _ZN3per12TableMachineINS_5MixedILi3EEELi3EE6changeEh
// family 0x0238810 _ZN3per12TableMachineINS_8FollowerILi16EEELi16EE6changeEh
// family 0x03ac2f0 _ZN3per12TableMachineINS_8FollowerILi18EEELi18EE6changeEh
// family 0x05b7f10 _ZN3per12TableMachineINS_8FollowerILi15EEELi15EE6changeEh
// family 0x078f580 _ZN3per12TableMachineINS_8FollowerILi20EEELi20EE6changeEh
// family 0x0244350 _ZN3per12TableMachineINS_8ListenerILi16EEELi16EE6changeEh
// family 0x0975d30 _ZN3per12TableMachineINS_8ListenerILi20EEELi20EE6changeEh
// family 0x09ad820 _ZN3per12TableMachineINS_8ListenerILi17EEELi17EE6changeEh
// family 0x01aa730 _ZN3per12TableMachineINS_8BeginnerILi19EEELi19EE6changeEh
// family 0x06f6820 _ZN3per12TableMachineINS_8BeginnerILi12EEELi12EE6changeEh
// family 0x0b270e0 _ZN3per12TableMachineINS_8BeginnerILi7EEELi7EE6changeEh
// family 0x0f83820 _ZN3per12TableMachineINS_8BeginnerILi6EEELi6EE6changeEh
// family 0x07c3440 _ZN3per12TableMachineINS_5IdlerILi4EEELi4EE6changeEh
// family 0x0b05420 _ZN3per12TableMachineINS_5IdlerILi2EEELi2EE6changeEh
// family 0x0b11440 _ZN3per12TableMachineINS_5IdlerILi3EEELi3EE6changeEh
// family 0x00a8140 _ZN3per12TableMachineINS_6LeaverILi2EEELi2EE6changeEh
// family 0x07d07d0 _ZN3per12TableMachineINS_6LeaverILi5EEELi5EE6changeEh
// family 0x0eb6180 _ZN3per12TableMachineINS_6LeaverILi8EEELi8EE6changeEh
// family 0x0724350 _ZN3per12TableMachineINS_6SeldomILi14EEELi14EE6changeEh
// family 0x0bdab30 _ZN3per12TableMachineINS_6SeldomILi3EEELi3EE6changeEh
// family 0x0ea0820 _ZN3per12TableMachineINS_6SeldomILi5EEELi5EE6changeEh
// family 0x079c2d0 _ZN3per12TableMachineINS_7LastingILi20EEELi20EE6changeEh
// family 0x07b25c0 _ZN3per12TableMachineINS_7LastingILi17EEELi17EE6changeEh
// family 0x0db9ff0 _ZN3per12TableMachineINS_7LastingILi3EEELi3EE6changeEh
// family 0x07f3380 _ZN3per12TableMachineINS_4DoerILi11EEELi11EE6changeEh
// family 0x0e60c60 _ZN3per12TableMachineINS_4DoerILi39EEELi39EE6changeEh
// family 0x0e942a0 _ZN3per12TableMachineINS_4DoerILi17EEELi17EE6changeEh
// family 0x0ba0770 _ZN3per12TableMachineINS_5PlainILi4EEELi4EE6changeEh
// family 0x0cb0000 _ZN3per12TableMachineINS_5PlainILi3EEELi3EE6changeEh
