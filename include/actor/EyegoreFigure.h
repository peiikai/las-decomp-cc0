// What the two files of the boss "Eyegore" share: families/mid/bosses/eyegore_figure.cpp and the part of it. Names are guesses.
#pragma once
#include "actor/ModelParts.h"

namespace per { namespace eyegore {
struct Settings {                                                   // made on first use, see Global in families/actor/enemy_switch.cpp
    Settings(); ~Settings();                                        // 0x0cdf1c0, 0x0cdf010
    static std::unique_ptr<Settings> sInstance;                     // 0x1cb9fb8
    static Settings& instance() { if (!sInstance) sInstance.reset(new Settings); return *sInstance; }
    char _0[0x15e0]; bool m_15e0; char _15e1[0x1920 - 0x15e1];
};
struct Asked : Object {};                                           // guess: the class that the alive test asks for
struct Figured : Asked {};                                         // guess: the class that is shown
#define V(n) virtual void v##n();
struct Shown { V(0)V(1)V(2)V(3)V(4)V(5)V(6)V(7)V(8)V(9)V(10)V(11)V(12)V(13)V(14)V(15)V(16)V(17)V(18)V(19)V(20)V(21)V(22)V(23)V(24)V(25)V(26)V(27)V(28)V(29)
    virtual void show(bool on); };                                  // 0xf0
#undef V
void showWhenSet(const std::shared_ptr<Figured>& model);              // inlined when the files are linked
}}
