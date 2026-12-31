// nn::atk::detail::driver: the ten built-in biquad filters.
#pragma once
#include "sdk/atk_MultiVoice.h"
namespace nn { namespace atk { namespace detail { namespace driver {
// The filters of the sound hardware's table: a value from 0 to 1 picks a row of coefficients. All names are ours, after the order of the public library's filter types.
extern const BiquadFilterCoefficients LowPassTable[112], HighPassTable[97], BandPass512Table[122], BandPass1024Table[93], BandPass2048Table[93], LowPassCompatibleTable[112], HighPassCompatibleTable[97], BandPass512CompatibleTable[122], BandPass1024CompatibleTable[93], BandPass2048CompatibleTable[93];
struct BiquadFilterTable { static void Get(BiquadFilterCoefficients* out, const BiquadFilterCoefficients* table, int last, float position) { int index = static_cast<int>(position); index = index < 0 ? 0 : index; index = index < last ? index : last; *out = table[index]; } };
class BiquadFilterLowPass : public BiquadFilterCallback { public: virtual ~BiquadFilterLowPass() {} virtual void GetCoefficients(BiquadFilterCoefficients* out, int type, float value) const; };
class BiquadFilterHighPass : public BiquadFilterCallback { public: virtual ~BiquadFilterHighPass() {} virtual void GetCoefficients(BiquadFilterCoefficients* out, int type, float value) const; };
class BiquadFilterBandPass512 : public BiquadFilterCallback { public: virtual ~BiquadFilterBandPass512() {} virtual void GetCoefficients(BiquadFilterCoefficients* out, int type, float value) const; };
class BiquadFilterBandPass1024 : public BiquadFilterCallback { public: virtual ~BiquadFilterBandPass1024() {} virtual void GetCoefficients(BiquadFilterCoefficients* out, int type, float value) const; };
class BiquadFilterBandPass2048 : public BiquadFilterCallback { public: virtual ~BiquadFilterBandPass2048() {} virtual void GetCoefficients(BiquadFilterCoefficients* out, int type, float value) const; };
class BiquadFilterLowPassCompatible : public BiquadFilterCallback { public: virtual ~BiquadFilterLowPassCompatible() {} virtual void GetCoefficients(BiquadFilterCoefficients* out, int type, float value) const; };
class BiquadFilterHighPassCompatible : public BiquadFilterCallback { public: virtual ~BiquadFilterHighPassCompatible() {} virtual void GetCoefficients(BiquadFilterCoefficients* out, int type, float value) const; };
class BiquadFilterBandPass512Compatible : public BiquadFilterCallback { public: virtual ~BiquadFilterBandPass512Compatible() {} virtual void GetCoefficients(BiquadFilterCoefficients* out, int type, float value) const; };
class BiquadFilterBandPass1024Compatible : public BiquadFilterCallback { public: virtual ~BiquadFilterBandPass1024Compatible() {} virtual void GetCoefficients(BiquadFilterCoefficients* out, int type, float value) const; };
class BiquadFilterBandPass2048Compatible : public BiquadFilterCallback { public: virtual ~BiquadFilterBandPass2048Compatible() {} virtual void GetCoefficients(BiquadFilterCoefficients* out, int type, float value) const; };
} } } }
