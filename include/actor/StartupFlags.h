// 44 bit sets that every source file including this header gets its own copy of. What the bits mean is not known yet.
#pragma once

struct Flags {
    Flags(unsigned value) : mValue(value) {}        // not constexpr: the game fills them in when it starts
    unsigned mValue;
};

static const Flags cFlags00(0xd727ffe0);
static const Flags cFlags01(0xd707bfc6);
static const Flags cFlags02(0xd1f73dc6);
static const Flags cFlags03(0xd1f73fc8);
static const Flags cFlags04(0x81f63cc8);
static const Flags cFlags05(0x91f737c8);
static const Flags cFlags06(0xd1773cc7);
static const Flags cFlags07(0xd7077dc1);
static const Flags cFlags08(0x00004001);
static const Flags cFlags09(0x87067881);
static const Flags cFlags10(0x00040001);
static const Flags cFlags11(0x00002001);
static const Flags cFlags12(0x00002803);
static const Flags cFlags13(0x81021081);
static const Flags cFlags14(0xd7077dc2);
static const Flags cFlags15(0xd5077dc1);
static const Flags cFlags16(0x0000080a);
static const Flags cFlags17(0x00000803);
static const Flags cFlags18(0xd7073fc4);
static const Flags cFlags19(0xd7073fc5);
static const Flags cFlags20(0x810338d1);
static const Flags cFlags21(0x85026092);
static const Flags cFlags22(0x00002012);
static const Flags cFlags23(0x800678cb);
static const Flags cFlags24(0x812608c9);
static const Flags cFlags25(0x81a608c9);
static const Flags cFlags26(0x87063893);
static const Flags cFlags27(0x818634d3);
static const Flags cFlags28(0x00043801);
static const Flags cFlags29(0x81024081);
static const Flags cFlags30(0x870200c2);
static const Flags cFlags31(0x014100cd);
static const Flags cFlags32(0x8706389a);
static const Flags cFlags33(0x810634da);
static const Flags cFlags34(0x0020301a);
static const Flags cFlags35(0x810200c8);
static const Flags cFlags36(0x810200c6);
static const Flags cFlags37(0x00020001);
static const Flags cFlags38(0x819200d7);
static const Flags cFlags39(0xc7024081);
static const Flags cFlags40(0x00000021);
static const Flags cFlags41(0x00000023);
static const Flags cFlags42(0x00000022);
static const Flags cFlags43(0x00000024);
