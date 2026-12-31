// nn::atk::detail: tells the program about a problem, when it has asked for that. The names are ours.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveSoundPlayer.h"
namespace nn { namespace atk { namespace detail {
extern void (*g_ReportCallback)(size_t code, const ReportArgument* argument);
// 0x10e7470 _ZN2nn3atk6detail6ReportEiPKNS1_14ReportArgumentE
void Report(int code, const ReportArgument* argument) { if (g_ReportCallback != nullptr) { g_ReportCallback(static_cast<u32>(code), argument); } }
} } }
