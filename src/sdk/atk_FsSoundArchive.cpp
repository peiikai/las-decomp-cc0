// nn::atk::FsSoundArchive: a sound archive that stays in its file. The names follow older sound libraries of the same family.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_FsSoundArchive.h"
namespace nn { namespace atk {
using namespace detail;
namespace { template <class T> inline T Min(T a, T b) { return a < b ? a : b; } }
// 0x10dfde0 _ZN2nn3atk14FsSoundArchiveC2Ev
FsSoundArchive::FsSoundArchive() : isOpened(false), accessMode(FileAccessMode_Always), openCount(0) {}
// 0x10dfe40 _ZN2nn3atk14FsSoundArchiveD2Ev
// 0x10dff20 _ZN2nn3atk14FsSoundArchiveD0Ev
FsSoundArchive::~FsSoundArchive() { Close(); }
// 0x10dff50 _ZN2nn3atk14FsSoundArchive4OpenEPKc
bool FsSoundArchive::Open(const char* path) {
    if (stream.Open(path, fnd::FileStream::OpenMode_Read).IsFailed()) { return false; }
    openCount++; isOpened = true;
    {
        char area[512]; void* header = reinterpret_cast<void*>(util::AlignUp(reinterpret_cast<u64>(area), 256));
        const size_t length = stream.Read(header, 256, nullptr); if (length != 256) { return false; }
        fileReader.Initialize(header); Initialize(&fileReader);
    }
    FileAccessEnd();
    char root[FilePathMax]; root[0] = '\0'; const int length = static_cast<int>(strlen(path)); if (length >= FilePathMax) { return false; }
    for (int i = length - 1; i >= 0; i--) {
        if (path[i] == '\\' || path[i] == '/') { util::Strlcpy(root, path, Min(i + 1, static_cast<int>(FilePathMax))); root[i] = '\0'; break; }
    }
    SetExternalFileRoot(root); util::SNPrintf(filePath, sizeof(filePath), "%s", path); return true;
}
// 0x10dfee0 _ZN2nn3atk14FsSoundArchive5CloseEv
void FsSoundArchive::Close() { FileAccessBegin(); if (isOpened) { stream.Close(); isOpened = false; } Finalize(); }
// OPEN 0x10e0110 _ZNK2nn3atk14FsSoundArchive10OpenStreamEPvmmm: the game puts null into the result before the size test and has one end, ours has two
fnd::FileStream* FsSoundArchive::OpenStream(void* buffer, size_t size, size_t begin, size_t length) const {
    if (size < sizeof(fnd::PartialStream)) { return nullptr; }
    if (!isOpened) { return nullptr; }
    return new (buffer) fnd::PartialStream(&stream, begin, length);
}
// OPEN 0x10e0160 _ZNK2nn3atk14FsSoundArchive13OpenExtStreamEPvmPKcS2_m: the game puts null into the result before the size test and has one end, ours has two
fnd::FileStream* FsSoundArchive::OpenExtStream(void* buffer, size_t size, const char* path, void* cacheBuffer, size_t cacheSize) const {
    if (size < sizeof(fnd::FileStreamImpl)) { return nullptr; }
    if (!isOpened) { return nullptr; }
    fnd::FileStream* file = new (buffer) fnd::FileStreamImpl(); file->Open(path, fnd::FileStream::OpenMode_Read);
    if (!file->IsOpened()) { return nullptr; }
    if (cacheBuffer != nullptr && cacheSize > 0) { file->EnableCache(cacheBuffer, cacheSize); }
    return file;
}
// 0x10e0220 _ZNK2nn3atk14FsSoundArchive27GetRequiredStreamBufferSizeEv
size_t FsSoundArchive::GetRequiredStreamBufferSize() const { return 8; }
// 0x10e0230 _ZN2nn3atk14FsSoundArchive10LoadHeaderEPvm
bool FsSoundArchive::LoadHeader(void* buffer, size_t size) {
    const int offset = fileReader.header.GetInfoBlockOffset(); const size_t blockSize = fileReader.header.GetInfoBlockSize(); if (size < blockSize) { return false; }
    FileAccessBegin(); stream.Seek(offset, fnd::Stream::SeekOrigin_Begin); const size_t length = stream.Read(buffer, blockSize, nullptr); if (length != blockSize) { return false; }
    FileAccessEnd(); fileReader.SetInfoBlock(buffer); return true;
}
// 0x10e0300 _ZN2nn3atk14FsSoundArchive19LoadLabelStringDataEPvm
bool FsSoundArchive::LoadLabelStringData(void* buffer, size_t size) {
    const int offset = fileReader.header.GetStringBlockOffset(); const u32 blockSize = fileReader.header.GetStringBlockSize(); if (offset == static_cast<int>(-1)) { return false; } if (size < blockSize) { return false; }
    FileAccessBegin(); stream.Seek(offset, fnd::Stream::SeekOrigin_Begin); const size_t length = stream.Read(buffer, blockSize, nullptr); if (length != blockSize) { return false; }
    FileAccessEnd(); fileReader.SetStringBlock(buffer); return true;
}
// 0x10e03d0 _ZNK2nn3atk14FsSoundArchive15FileAccessBeginEv
void FsSoundArchive::FileAccessBegin() const {
    if (accessMode != FileAccessMode_InFunction) { return; }
    lock.Lock(); if (openCount == 0) { stream.Open(filePath, fnd::FileStream::OpenMode_Read); } openCount++; lock.Unlock();
}
// 0x10e0430 _ZNK2nn3atk14FsSoundArchive13FileAccessEndEv
void FsSoundArchive::FileAccessEnd() const {
    if (accessMode != FileAccessMode_InFunction) { return; }
    lock.Lock(); if (openCount == 1) { stream.Close(); } if (openCount != 0) { openCount--; } lock.Unlock();
}
// 0x10e0490 _ZNK2nn3atk14FsSoundArchive14GetFileAddressEj
const void* FsSoundArchive::GetFileAddress(FileId) const { return nullptr; }
} }
