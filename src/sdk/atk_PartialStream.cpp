// nn::atk::detail::PartialStream: a part of another file stream.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Stream.h"
namespace nn { namespace atk { namespace detail { namespace fnd {
// 0x11169b0 _ZN2nn3atk6detail3fnd13PartialStream4SeekElNS2_6Stream10SeekOriginE
FndResult PartialStream::Seek(s64 offset, SeekOrigin origin) {
    s64 p; const s64 n = size;
    switch (origin) {
    case SeekOrigin_Begin: p = begin + offset; break;
    case SeekOrigin_Current: p = stream->GetCurrentPosition() + offset; break;
    case SeekOrigin_End: p = n - offset + begin; break;
    default: return FndResult{ FndResult::NotSupported };
    }
    const s64 end = begin + n; if (p < begin) p = begin; else if (p > end) p = end;
    return stream->Seek(p, origin);
}
} } } }
