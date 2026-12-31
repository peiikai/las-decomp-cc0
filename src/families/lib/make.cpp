// build: lto
// std::make_shared for objects that keep a weak pointer to themselves (0x318c0), once for each object size in the game.
#include <memory>

#define KEEP __attribute__((used))

namespace per {
struct Setup;
// The base of all objects: std::enable_shared_from_this gives the weak pointer at 0x8 that lib/actor.h writes as a plain member.
struct Based : std::enable_shared_from_this<Based> { virtual int v0() const; virtual ~Based(); };
template <int SIZE> struct alignas(16) Sized : Based { Sized(const Setup& s); ~Sized() override; char _18[SIZE - 0x18]; };
template <int SIZE> KEEP void makeSized(std::shared_ptr<Based>& p, const Setup& s) { p = std::make_shared<Sized<SIZE>>(s); p = std::make_shared<Sized<SIZE>>(s); }
#define MADE(size) template void makeSized<size>(std::shared_ptr<Based>&, const Setup&);
MADE(0x90) MADE(0xa0) MADE(0xc0) MADE(0xd0) MADE(0x2d0) MADE(0x2e0) MADE(0x2f0) MADE(0x310) MADE(0x320) MADE(0x330)
MADE(0x340) MADE(0x390) MADE(0x3a0) MADE(0x3b0) MADE(0x3c0) MADE(0x3d0) MADE(0x3e0) MADE(0x3f0) MADE(0x400) MADE(0x410)
MADE(0x420) MADE(0x430) MADE(0x440) MADE(0x460) MADE(0x470) MADE(0x480) MADE(0x490) MADE(0x4a0) MADE(0x4b0) MADE(0x4e0)
MADE(0x4f0) MADE(0x500) MADE(0x520) MADE(0x530) MADE(0x540) MADE(0x550) MADE(0x570) MADE(0x580) MADE(0x590) MADE(0x5c0)
MADE(0x5d0) MADE(0x5e0) MADE(0x5f0) MADE(0x650) MADE(0x660) MADE(0x670) MADE(0x700) MADE(0x7c0) MADE(0x860) MADE(0xa30)
MADE(0x1160) MADE(0x1200) MADE(0x1370) MADE(0x13c0) MADE(0x13d0) MADE(0x1400) MADE(0x1410) MADE(0x1420) MADE(0x1430) MADE(0x1440)
MADE(0x1460) MADE(0x1480) MADE(0x14a0) MADE(0x14c0) MADE(0x14d0) MADE(0x14f0) MADE(0x1500) MADE(0x1510) MADE(0x1530) MADE(0x1540)
MADE(0x1550) MADE(0x1560) MADE(0x1570) MADE(0x1580) MADE(0x15a0) MADE(0x15e0) MADE(0x1640) MADE(0x1650) MADE(0x1660) MADE(0x1670)
MADE(0x1680) MADE(0x1690) MADE(0x16a0) MADE(0x16c0) MADE(0x16e0) MADE(0x1710) MADE(0x1740) MADE(0x17a0) MADE(0x17c0) MADE(0x17e0)
MADE(0x1800) MADE(0x1830) MADE(0x1850) MADE(0x18e0) MADE(0x1900) MADE(0x1910) MADE(0x1960) MADE(0x19a0) MADE(0x19c0) MADE(0x1b90)
MADE(0x1c70) MADE(0x1ca0) MADE(0x1eb0) MADE(0x1f90) MADE(0x2820) MADE(0x2cc0) MADE(0x2d70) MADE(0x40c0)
// Two sizes without a member that needs 16 byte alignment.
template <int SIZE> struct SizedLight : Based { SizedLight(const Setup& s); ~SizedLight() override; char _18[SIZE - 0x18]; };
template <int SIZE> KEEP void makeLight(std::shared_ptr<Based>& p, const Setup& s) { p = std::make_shared<SizedLight<SIZE>>(s); p = std::make_shared<SizedLight<SIZE>>(s); }
template void makeLight<0x90>(std::shared_ptr<Based>&, const Setup&); template void makeLight<0xa0>(std::shared_ptr<Based>&, const Setup&);

// Copies what the object is told about its place and its settings, then makes it (0x31060).
struct Text { const char* mData; size_t mLength; Text(const Text& o) : mData(o.mData), mLength(o.mLength) {} };
struct World;
struct Place { Text mName; bool mFlag; std::shared_ptr<World> mWorld; };
struct Settings { char _0[0x1c0]; Settings(const Settings&) noexcept; ~Settings(); };                                  // 0x31100
struct PlacedSetup { Place mPlace; alignas(16) Settings mSettings; ~PlacedSetup(); };                           // 0x319f0
template <int N> struct Placed : Based { Placed(const PlacedSetup& s); ~Placed() override; char _18[0x2d8]; };
template <int N> std::shared_ptr<Placed<N>> makePlaced(const Settings& settings, const Place& place) {
    PlacedSetup setup{place, settings};
    return std::make_shared<Placed<N>>(setup);
}
template <int N> KEEP void useMakePlaced(std::shared_ptr<Placed<N>>& p, const Settings& s, const Place& q) { p = makePlaced<N>(s, q); p = makePlaced<N>(s, q); p = std::make_shared<Placed<N>>((PlacedSetup&)s); }
template void useMakePlaced<1>(std::shared_ptr<Placed<1>>&, const Settings&, const Place&);
}


// Matched against the game (one address of each family):
// family 0x0031060 _ZN3per10makePlacedILi1EEENSt3__110shared_ptrINS_6PlacedIXT_EEEEERKNS_8SettingsERKNS_5PlaceE
// family 0x0980980 _ZNSt3__110shared_ptrIN3per5SizedILi1024EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x005e100 _ZNSt3__110shared_ptrIN3per5SizedILi1040EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0a98020 _ZNSt3__110shared_ptrIN3per5SizedILi960EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0a7aa30 _ZNSt3__110shared_ptrIN3per5SizedILi1136EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x09b5380 _ZNSt3__110shared_ptrIN3per5SizedILi1184EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0af3a40 _ZNSt3__110shared_ptrIN3per5SizedILi1264EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0a63d80 _ZNSt3__110shared_ptrIN3per5SizedILi1056EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0a60ba0 _ZNSt3__110shared_ptrIN3per5SizedILi1072EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0a82e70 _ZNSt3__110shared_ptrIN3per5SizedILi1248EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0a6f1a0 _ZNSt3__110shared_ptrIN3per5SizedILi1152EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x004f660 _ZNSt3__110shared_ptrIN3per5SizedILi1200EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x046e700 _ZNSt3__110shared_ptrIN3per5SizedILi5424EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x01ba4d0 _ZNSt3__110shared_ptrIN3per5SizedILi5472EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0263e70 _ZNSt3__110shared_ptrIN3per5SizedILi6112EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0097120 _ZNSt3__110shared_ptrIN3per10SizedLightILi144EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x00318c0 _ZNSt3__110shared_ptrIN3per5SizedILi752EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0038040 _ZNSt3__110shared_ptrIN3per5SizedILi800EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0a5e3e0 _ZNSt3__110shared_ptrIN3per5SizedILi816EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0bab1c0 _ZNSt3__110shared_ptrIN3per5SizedILi976EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0aa27b0 _ZNSt3__110shared_ptrIN3per5SizedILi1088EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0d7e650 _ZNSt3__110shared_ptrIN3per5SizedILi1312EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x00c4db0 _ZNSt3__110shared_ptrIN3per5SizedILi1328EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0c589a0 _ZNSt3__110shared_ptrIN3per5SizedILi1408EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0b07b00 _ZNSt3__110shared_ptrIN3per5SizedILi1424EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0b902d0 _ZNSt3__110shared_ptrIN3per5SizedILi1488EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0994020 _ZNSt3__110shared_ptrIN3per5SizedILi1520EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0228690 _ZNSt3__110shared_ptrIN3per5SizedILi5072EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x039ec40 _ZNSt3__110shared_ptrIN3per5SizedILi5136EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x041f2b0 _ZNSt3__110shared_ptrIN3per5SizedILi5152EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x02b76a0 _ZNSt3__110shared_ptrIN3per5SizedILi5168EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0357280 _ZNSt3__110shared_ptrIN3per5SizedILi5280EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x01e9020 _ZNSt3__110shared_ptrIN3per5SizedILi5312EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x03d1210 _ZNSt3__110shared_ptrIN3per5SizedILi5360EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x01c6f00 _ZNSt3__110shared_ptrIN3per5SizedILi5440EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x05cd980 _ZNSt3__110shared_ptrIN3per5SizedILi5488EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0478cb0 _ZNSt3__110shared_ptrIN3per5SizedILi5536EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0159270 _ZNSt3__110shared_ptrIN3per5SizedILi5696EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x02fac70 _ZNSt3__110shared_ptrIN3per5SizedILi5824EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0617c40 _ZNSt3__110shared_ptrIN3per5SizedILi5856EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0187fc0 _ZNSt3__110shared_ptrIN3per5SizedILi5952EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0279990 _ZNSt3__110shared_ptrIN3per5SizedILi6048EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0381a90 _ZNSt3__110shared_ptrIN3per5SizedILi6192EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x01f43d0 _ZNSt3__110shared_ptrIN3per5SizedILi6592EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x00961c0 _ZNSt3__110shared_ptrIN3per10SizedLightILi160EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0e1fa70 _ZNSt3__110shared_ptrIN3per5SizedILi720EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0c55750 _ZNSt3__110shared_ptrIN3per5SizedILi736EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0c94c60 _ZNSt3__110shared_ptrIN3per5SizedILi784EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0c51030 _ZNSt3__110shared_ptrIN3per5SizedILi832EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x013f8a0 _ZNSt3__110shared_ptrIN3per5SizedILi912EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0d01560 _ZNSt3__110shared_ptrIN3per5SizedILi928EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0bfb150 _ZNSt3__110shared_ptrIN3per5SizedILi944EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0c3f1f0 _ZNSt3__110shared_ptrIN3per5SizedILi992EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0c15e60 _ZNSt3__110shared_ptrIN3per5SizedILi1008EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0c18c30 _ZNSt3__110shared_ptrIN3per5SizedILi1120EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0d89480 _ZNSt3__110shared_ptrIN3per5SizedILi1168EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0c37370 _ZNSt3__110shared_ptrIN3per5SizedILi1280EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0bd16b0 _ZNSt3__110shared_ptrIN3per5SizedILi1344EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0b34bf0 _ZNSt3__110shared_ptrIN3per5SizedILi1360EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0ad1fc0 _ZNSt3__110shared_ptrIN3per5SizedILi1392EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0ab4cc0 _ZNSt3__110shared_ptrIN3per5SizedILi1472EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0b23960 _ZNSt3__110shared_ptrIN3per5SizedILi1504EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0ab93c0 _ZNSt3__110shared_ptrIN3per5SizedILi1616EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0a86f50 _ZNSt3__110shared_ptrIN3per5SizedILi1632EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0bb6510 _ZNSt3__110shared_ptrIN3per5SizedILi1648EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0ad5990 _ZNSt3__110shared_ptrIN3per5SizedILi1792EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0b7cc30 _ZNSt3__110shared_ptrIN3per5SizedILi1984EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0cd1900 _ZNSt3__110shared_ptrIN3per5SizedILi2144EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0b574d0 _ZNSt3__110shared_ptrIN3per5SizedILi2608EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x036f580 _ZNSt3__110shared_ptrIN3per5SizedILi4448EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x02573d0 _ZNSt3__110shared_ptrIN3per5SizedILi4608EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x058bb80 _ZNSt3__110shared_ptrIN3per5SizedILi4976EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x01b0c90 _ZNSt3__110shared_ptrIN3per5SizedILi5056EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0650460 _ZNSt3__110shared_ptrIN3per5SizedILi5120EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0565ba0 _ZNSt3__110shared_ptrIN3per5SizedILi5184EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x01dccf0 _ZNSt3__110shared_ptrIN3per5SizedILi5216EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0636e60 _ZNSt3__110shared_ptrIN3per5SizedILi5248EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0463770 _ZNSt3__110shared_ptrIN3per5SizedILi5328EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x056f8f0 _ZNSt3__110shared_ptrIN3per5SizedILi5376EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x062cfb0 _ZNSt3__110shared_ptrIN3per5SizedILi5392EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x04e3440 _ZNSt3__110shared_ptrIN3per5SizedILi5456EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0707d50 _ZNSt3__110shared_ptrIN3per5SizedILi5504EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0699370 _ZNSt3__110shared_ptrIN3per5SizedILi5600EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x055b520 _ZNSt3__110shared_ptrIN3per5SizedILi5712EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x05fb3f0 _ZNSt3__110shared_ptrIN3per5SizedILi5728EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x06c31d0 _ZNSt3__110shared_ptrIN3per5SizedILi5744EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0643c40 _ZNSt3__110shared_ptrIN3per5SizedILi5760EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x06a42b0 _ZNSt3__110shared_ptrIN3per5SizedILi5776EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x03307c0 _ZNSt3__110shared_ptrIN3per5SizedILi5792EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0cefc10 _ZNSt3__110shared_ptrIN3per5SizedILi5904EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x04cc130 _ZNSt3__110shared_ptrIN3per5SizedILi6080EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x03dd8d0 _ZNSt3__110shared_ptrIN3per5SizedILi6144EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x060bfc0 _ZNSt3__110shared_ptrIN3per5SizedILi6224EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x075c2e0 _ZNSt3__110shared_ptrIN3per5SizedILi6368EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0714e00 _ZNSt3__110shared_ptrIN3per5SizedILi6400EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x03b7f20 _ZNSt3__110shared_ptrIN3per5SizedILi6416EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x020d440 _ZNSt3__110shared_ptrIN3per5SizedILi6496EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x02ca300 _ZNSt3__110shared_ptrIN3per5SizedILi6560EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x07292d0 _ZNSt3__110shared_ptrIN3per5SizedILi7056EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x05d87a0 _ZNSt3__110shared_ptrIN3per5SizedILi7280EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x068cf00 _ZNSt3__110shared_ptrIN3per5SizedILi7328EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x05bf0c0 _ZNSt3__110shared_ptrIN3per5SizedILi7856EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x083daf0 _ZNSt3__110shared_ptrIN3per5SizedILi8080EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x0b72c00 _ZNSt3__110shared_ptrIN3per5SizedILi10272EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x03f5a50 _ZNSt3__110shared_ptrIN3per5SizedILi11456EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
// family 0x02943a0 _ZNSt3__110shared_ptrIN3per5SizedILi11632EEEE11make_sharedIJRKNS1_5SetupEEEES4_DpOT_
