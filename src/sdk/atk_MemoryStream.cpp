// nn::atk::detail::fnd::MemoryStream: a stream over memory. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Stream.h"
namespace nn { namespace atk { namespace detail { namespace fnd {
// 0x110a8e0 _ZN2nn3atk6detail3fnd12MemoryStreamC2EPKvm
MemoryStream::MemoryStream(const void* p, size_t n) : data(static_cast<const char*>(p)), size(n), position(0) {}
// 0x110a900 _ZN2nn3atk6detail3fnd12MemoryStream5CloseEv
void MemoryStream::Close() { data = nullptr; size = 0; position = 0; }
// 0x110a910 _ZN2nn3atk6detail3fnd12MemoryStream4ReadEPvmPNS2_9FndResultE
size_t MemoryStream::Read(void* buffer, size_t length, FndResult*) { const size_t rest = size - position; const size_t count = rest < length ? rest : length; memcpy(buffer, data + position, count); position += count; return count; }
// 0x110a970 _ZN2nn3atk6detail3fnd12MemoryStream4SeekElNS2_6Stream10SeekOriginE
FndResult MemoryStream::Seek(s64 offset, SeekOrigin origin) {
    switch (origin) { case SeekOrigin_Begin: position = offset; break; case SeekOrigin_Current: position += offset; break; case SeekOrigin_End: position = size - offset; break; default: return FndResult{ FndResult::NotSupported }; }
    return FndResult{ FndResult::Ok };
}
// 0x110a9e0 _ZN2nn3atk6detail3fnd12MemoryStreamD0Ev
// 0x110a9f0 _ZNK2nn3atk6detail3fnd12MemoryStream8IsOpenedEv
// 0x110aa00 _ZN2nn3atk6detail3fnd12MemoryStream5WriteEPKvmPNS2_9FndResultE
// 0x110aa10 _ZNK2nn3atk6detail3fnd12MemoryStream18GetCurrentPositionEv
// 0x110aa20 _ZNK2nn3atk6detail3fnd12MemoryStream7GetSizeEv
// 0x110aa30 _ZNK2nn3atk6detail3fnd12MemoryStream7CanReadEv
// 0x110aa40 _ZNK2nn3atk6detail3fnd12MemoryStream8CanWriteEv
// 0x110aa50 _ZNK2nn3atk6detail3fnd12MemoryStream7CanSeekEv
// 0x110aa60 _ZN2nn3atk6detail3fnd12MemoryStream4OpenEPKcNS2_10FileStream8OpenModeE
// 0x110aa70 _ZN2nn3atk6detail3fnd12MemoryStream5FlushEv
// 0x110aa80 _ZN2nn3atk6detail3fnd12MemoryStream11EnableCacheEPvm
// 0x110aa90 _ZN2nn3atk6detail3fnd12MemoryStream12DisableCacheEv
// 0x110aaa0 _ZNK2nn3atk6detail3fnd12MemoryStream14IsCacheEnabledEv
// 0x110aab0 _ZNK2nn3atk6detail3fnd12MemoryStream20GetIoBufferAlignmentEv
// 0x110aac0 _ZNK2nn3atk6detail3fnd12MemoryStream17CanSetFsAccessLogEv
// 0x110aad0 _ZN2nn3atk6detail3fnd12MemoryStream14SetFsAccessLogEPNS2_14AccessCallbackE
// 0x110aae0 _ZN2nn3atk6detail3fnd12MemoryStream16GetCachePositionEv
// 0x110aaf0 _ZN2nn3atk6detail3fnd12MemoryStream15GetCachedLengthEv
} } } }
