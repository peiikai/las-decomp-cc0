// An actor plays one of its animations. The parameters of the templates are member offsets; what the actors are is not known.
// build: lto
#include "actor/Animated.h"
#define KEEP __attribute__((used))

namespace per {
// A number separates functions that are the same.
KEEP void play00(Animated<0x1300, 0x1390>* a) { a->play(0.1f); }
KEEP void play01(Animated<0x1690, 0x1740>* a) { a->play(0.1f); }
KEEP void play02(Animated<0x1690, 0x1720>* a) { a->play(0.033333f); }
KEEP void play03(Animated<0x1690, 0x1780>* a) { a->play(0.016667f); }
KEEP void play04(Animated<0x14d0, 0x1500>* a) { a->play(0.1f); }
KEEP void play05(Animated<0x14d0, 0x1520>* a) { a->play(0.1f); }
KEEP void play06(Animated<0x1410, 0x1010>* a) { a->play(0.1f); }
KEEP void play07(Animated<0x1438, 0xff0>* a) { a->play(0.1f); }
KEEP void play08(Animated<0x1438, 0x1000>* a) { a->play(0.1f); }
KEEP void play09(Animated<0x1438, 0x1010>* a) { a->play(0.1f); }
KEEP void play10(Animated<0x1438, 0x1020>* a) { a->play(0.1f); }
KEEP void play11(Animated<0x1228, 0x1298>* a) { a->play(0.1f); }
KEEP void play12(Animated<0x1348, 0x1388>* a) { a->play(0.066667f); }
KEEP void play13(Animated<0x1348, 0x1368>* a) { a->play(0.066667f); }
KEEP void play14(Animated<0x1540, 0x1610>* a) { a->play(0.1f); }
KEEP void play15(Animated<0x1540, 0x1630>* a) { a->play(0.1f); }
KEEP void play16(Animated<0x1410, 0x1030>* a) { a->play(0.0f); }
KEEP void play17(Animated<0x1000, 0x1070>* a) { a->play(0.0f); }
KEEP void play18(Animated<0x1250, 0x12f0>* a) { a->play(0.0f); }
KEEP void play19(Animated<0x1470, 0x1480>* a) { a->play(0.0f); }
KEEP void play20(Animated<0x3d8, 0x380>* a) { a->play(0.0f); }
KEEP void play21(Animated<0x3d8, 0x390>* a) { a->play(0.0f); }
KEEP void play22(Animated<0x528, 0x4a0>* a) { a->play(0.0f); }
KEEP void play23(Animated<0x528, 0x4b0>* a) { a->play(0.0f); }
KEEP void play24(Animated<0x528, 0x4c0>* a) { a->play(0.0f); }
KEEP void play25(Animated<0x528, 0x4d0>* a) { a->play(0.0f); }
KEEP void play26(Animated<0x528, 0x4e0>* a) { a->play(0.0f); }
KEEP void play27(Animated<0x2b8, 0x3e0>* a) { a->play(0.0f); }
KEEP void play28(Animated<0x2b8, 0x3f0>* a) { a->play(0.0f); }
KEEP void play29(Animated<0x2b8, 0x400>* a) { a->play(0.0f); }
KEEP void play30(Animated<0x438, 0x498>* a) { a->play(0.0f); }
KEEP void play31(Moody<0x12f0, 0x13a0, 0x1670>* a, unsigned char mood, float blendTime) { a->play(mood, blendTime); }
KEEP void play32(Moody<0x12b0, 0x13e0, 0x14d0>* a, unsigned char mood, float blendTime) { a->play(mood, blendTime); }
KEEP void play33(Moody<0x1320, 0x1430, 0x1514>* a, unsigned char mood, float blendTime) { a->play(mood, blendTime); }
KEEP void play34(Moody<0x1390, 0x13d0, 0x1490>* a, unsigned char mood, float blendTime) { a->play(mood, blendTime); }
KEEP void play35(Moody<0x1320, 0x1350, 0x1410>* a, unsigned char mood, float blendTime) { a->play(mood, blendTime); }
KEEP void play36(Moody<0x1210, 0x12d0, 0x1360>* a, unsigned char mood, float blendTime) { a->play(mood, blendTime); }
KEEP void play37(Moody<0x14b0, 0x1540, 0x1620>* a, unsigned char mood, float blendTime) { a->play(mood, blendTime); }
KEEP void play38(Moody<0x3c0, 0x410, 0x470>* a, unsigned char mood) { a->play(mood, 0.0f); }
KEEP void play39(Moody<0x420, 0x490, 0x4a0>* a, unsigned char mood) { a->play(mood, 0.0f); }
KEEP void play40(Moody<0x3b0, 0x3f0, 0x420>* a, unsigned char mood) { a->play(mood, 0.0f); }
KEEP void play41(Moody<0x3b0, 0x3f0, 0x410>* a, unsigned char mood) { a->play(mood, 0.0f); }
KEEP void play42(Moody<0x3b0, 0x3f0, 0x470>* a, unsigned char mood) { a->play(mood, 0.0f); }
KEEP void play43(Moody<0x380, 0x3d8, 0x3c0>* a, unsigned char mood) { a->play(mood, 0.0f); }
}

// family 0x01b5510 _ZN3per6play00EPNS_8AnimatedILi4864ELi5008EEE
// family 0x0218750 _ZN3per6play01EPNS_8AnimatedILi5776ELi5952EEE
// family 0x021a530 _ZN3per6play02EPNS_8AnimatedILi5776ELi5920EEE
// family 0x021b1d0 _ZN3per6play03EPNS_8AnimatedILi5776ELi6016EEE
// family 0x0303c20 _ZN3per6play04EPNS_8AnimatedILi5328ELi5376EEE
// family 0x0303f50 _ZN3per6play05EPNS_8AnimatedILi5328ELi5408EEE
// family 0x0518030 _ZN3per6play06EPNS_8AnimatedILi5136ELi4112EEE
// family 0x057e190 _ZN3per6play07EPNS_8AnimatedILi5176ELi4080EEE
// family 0x057e330 _ZN3per6play08EPNS_8AnimatedILi5176ELi4096EEE
// family 0x057e4d0 _ZN3per6play09EPNS_8AnimatedILi5176ELi4112EEE
// family 0x057e670 _ZN3per6play10EPNS_8AnimatedILi5176ELi4128EEE
// family 0x0592c10 _ZN3per6play11EPNS_8AnimatedILi4648ELi4760EEE
// family 0x063f180 _ZN3per6play12EPNS_8AnimatedILi4936ELi5000EEE
// family 0x063f290 _ZN3per6play13EPNS_8AnimatedILi4936ELi4968EEE
// family 0x06aa710 _ZN3per6play14EPNS_8AnimatedILi5440ELi5648EEE
// family 0x06aa900 _ZN3per6play15EPNS_8AnimatedILi5440ELi5680EEE
// family 0x0517dc0 _ZN3per6play16EPNS_8AnimatedILi5136ELi4144EEE
// family 0x0657d90 _ZN3per6play17EPNS_8AnimatedILi4096ELi4208EEE
// family 0x0689390 _ZN3per6play18EPNS_8AnimatedILi4688ELi4848EEE
// family 0x07254f0 _ZN3per6play19EPNS_8AnimatedILi5232ELi5248EEE
// family 0x0acc670 _ZN3per6play20EPNS_8AnimatedILi984ELi896EEE
// family 0x0acc850 _ZN3per6play21EPNS_8AnimatedILi984ELi912EEE
// family 0x0ad4590 _ZN3per6play22EPNS_8AnimatedILi1320ELi1184EEE
// family 0x0ad46d0 _ZN3per6play23EPNS_8AnimatedILi1320ELi1200EEE
// family 0x0ad47e0 _ZN3per6play24EPNS_8AnimatedILi1320ELi1216EEE
// family 0x0ad4920 _ZN3per6play25EPNS_8AnimatedILi1320ELi1232EEE
// family 0x0ad4c30 _ZN3per6play26EPNS_8AnimatedILi1320ELi1248EEE
// family 0x0b3fd90 _ZN3per6play27EPNS_8AnimatedILi696ELi992EEE
// family 0x0b3fec0 _ZN3per6play28EPNS_8AnimatedILi696ELi1008EEE
// family 0x0b40000 _ZN3per6play29EPNS_8AnimatedILi696ELi1024EEE
// family 0x0c0eba0 _ZN3per6play30EPNS_8AnimatedILi1080ELi1176EEE
// family 0x0186140 _ZN3per6play31EPNS_5MoodyILi4848ELi5024ELi5744EEEhf
// family 0x01da9b0 _ZN3per6play32EPNS_5MoodyILi4784ELi5088ELi5328EEEhf
// family 0x0277fa0 _ZN3per6play33EPNS_5MoodyILi4896ELi5168ELi5396EEEhf
// family 0x036d450 _ZN3per6play34EPNS_5MoodyILi5008ELi5072ELi5264EEEhf
// family 0x0426d00 _ZN3per6play35EPNS_5MoodyILi4896ELi4944ELi5136EEEhf
// family 0x06e2010 _ZN3per6play36EPNS_5MoodyILi4624ELi4816ELi4960EEEhf
// family 0x0793380 _ZN3per6play37EPNS_5MoodyILi5296ELi5440ELi5664EEEhf
// family 0x0a84c20 _ZN3per6play38EPNS_5MoodyILi960ELi1040ELi1136EEEh
// family 0x0ac0df0 _ZN3per6play39EPNS_5MoodyILi1056ELi1168ELi1184EEEh
// family 0x0b0c3a0 _ZN3per6play40EPNS_5MoodyILi944ELi1008ELi1056EEEh
// family 0x0b137c0 _ZN3per6play41EPNS_5MoodyILi944ELi1008ELi1040EEEh
// family 0x0bb5a90 _ZN3per6play42EPNS_5MoodyILi944ELi1008ELi1136EEEh
// family 0x0cb7d40 _ZN3per6play43EPNS_5MoodyILi896ELi984ELi960EEEh
