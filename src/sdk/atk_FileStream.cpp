// nn::atk::detail::fnd::FileStreamImpl: a file, with a cache if the program gives a buffer for it. The names follow the public library, the members are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Stream.h"
namespace nn { namespace atk { namespace detail { namespace fnd {
// 0x1115fa0 _ZN2nn3atk6detail3fnd14FileStreamImpl4SeekElNS2_6Stream10SeekOriginE
FndResult FileStreamImpl::Seek(s64 offset, SeekOrigin origin) { if (IsCacheEnabled()) return cache.Seek(offset, origin); return SeekDirect(offset, origin); }
// 0x11160f0 _ZN2nn3atk6detail3fnd14FileStreamImplC2Ev
FileStreamImpl::FileStreamImpl() : handle(), isOpened(false), fileSize(InvalidPosition), position(0), log(nullptr) { direct.owner = this; }
namespace {
inline int GetFsMode(FileStream::OpenMode mode) {
    switch (mode) { case FileStream::OpenMode_Read: return 1; case FileStream::OpenMode_Write: return 2; case FileStream::OpenMode_ReadWrite: return 3; case FileStream::OpenMode_WriteAppend: return 6; default: return 1; }
}
inline FndResult ToFndResult(Result result) {
    if (result.IsSuccess()) return FndResult{ FndResult::Ok };
    if (result.GetModule() == 2) {
        if ((result.value & 0x3ffe00) == 1 << 9) return FndResult{ FndResult::NotFound };
        const int description = result.GetDescription(); if (description >= 4000 && description < 5000) return FndResult{ FndResult::NoSpace };
        if ((result.value & 0x3ffe00) == 7 << 9) return FndResult{ FndResult::Locked };
    }
    return FndResult{ FndResult::IoError };
}
}
// 0x1116150 _ZN2nn3atk6detail3fnd14FileStreamImpl4OpenEPKcNS2_10FileStream8OpenModeE
FndResult FileStreamImpl::Open(const char* path, OpenMode mode) { position = 0; isOpened = true; const int m = GetFsMode(mode); return ToFndResult(fs::OpenFile(&handle, path, m)); }
// 0x1116520 _ZNK2nn3atk6detail3fnd14FileStreamImpl18GetCurrentPositionEv
size_t FileStreamImpl::GetCurrentPosition() const { return IsCacheEnabled() ? cache.GetCurrentPosition() : position; }
// 0x11165b0 _ZN2nn3atk6detail3fnd14FileStreamImpl16GetCachePositionEv
size_t FileStreamImpl::GetCachePosition() { if (IsCacheEnabled()) return cache.GetCachePosition(); return 0; }
// 0x11165f0 _ZN2nn3atk6detail3fnd14FileStreamImpl15GetCachedLengthEv
size_t FileStreamImpl::GetCachedLength() { if (IsCacheEnabled()) return cache.GetCachedLength(); return 0; }
} } } }
