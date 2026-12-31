// build: lto format_parse.cpp
// Writes a text with parameters into a stream, once for each list of argument types.
#include "lib/format.h"

#define KEEP __attribute__((used))

// Two calls each, so that the function stays one.
template <class... T> KEEP void writeTwice(Writer& out, const char* text, size_t length, const T&... values) {
    write(out, text, length, values...);
    write(out, text, length, values...);
}
template void writeTwice(Writer&, const char*, size_t, const unsigned long&);
template void writeTwice(Writer&, const char*, size_t, const TextView&, const LinkedText&);
template void writeTwice(Writer&, const char*, size_t, const NameText&, const unsigned long&);
template void writeTwice(Writer&, const char*, size_t, const unsigned char&);
template void writeTwice(Writer&, const char*, size_t, const ValueKind&);
template void writeTwice(Writer&, const char*, size_t, const Regions&);
template void writeTwice(Writer&, const char*, size_t, const char* const&);
template void writeTwice(Writer&, const char*, size_t, const long&);
template void writeTwice(Writer&, const char*, size_t, const TextView&, const unsigned long&);
template void writeTwice(Writer&, const char*, size_t, const LinkedText&, const unsigned short&);
template void writeTwice(Writer&, const char*, size_t, const TextView&, const int&);
template void writeTwice(Writer&, const char*, size_t, const unsigned&, const unsigned&);
template void writeTwice(Writer&, const char*, size_t, const char* const&, const char* const&);
template void writeTwice(Writer&, const char*, size_t, const unsigned long&, const unsigned long&);
template void writeTwice(Writer&, const char*, size_t, const LinkedText&, const unsigned short&, const int&);
template void writeTwice(Writer&, const char*, size_t, const unsigned&, const unsigned&, const unsigned&);
template void writeTwice(Writer&, const char*, size_t, const LongText&, const int&, const int&);
template void writeTwice(Writer&, const char*, size_t, const int&, const TextView&, const int&);

// Matched against the game, each list of types under its own name although several give the same code:
// family 0x04111d0 _Z5writeIJ8TextViewmEEvR6WriterPKcmDpRKT_
// family 0x090abb0 _Z5writeIJ9ValueKindEEvR6WriterPKcmDpRKT_
// family 0x0b49320 _Z5writeIJPKcEEvR6WriterS1_mDpRKT_
// family 0x0c698c0 _Z5writeIJlEEvR6WriterPKcmDpRKT_
// family 0x090c230 _Z5writeIJ10LinkedTexttEEvR6WriterPKcmDpRKT_
// family 0x0b05a30 _Z5writeIJ8TextViewiEEvR6WriterPKcmDpRKT_
// family 0x0cce800 _Z5writeIJjjEEvR6WriterPKcmDpRKT_
// family 0x0e43960 _Z5writeIJPKcS1_EEvR6WriterS1_mDpRKT_
// family 0x0ef6c90 _Z5writeIJmmEEvR6WriterPKcmDpRKT_
// family 0x090b830 _Z5writeIJ10LinkedTexttiEEvR6WriterPKcmDpRKT_
// family 0x0ccec50 _Z5writeIJjjjEEvR6WriterPKcmDpRKT_
// family 0x0d030e0 _Z5writeIJ8LongTextiiEEvR6WriterPKcmDpRKT_
// family 0x0ef81c0 _Z5writeIJi8TextViewiEEvR6WriterPKcmDpRKT_
// family 0x0411500 _Z13writeArgumentI8TextViewJmEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0c69be0 _Z13writeArgumentIlJEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0cceb30 _Z13writeArgumentIjJjEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0ef6fc0 _Z13writeArgumentImJmEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0b05d60 _Z13writeArgumentI8TextViewJiEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0ccef90 _Z13writeArgumentIjJjjEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0ef8500 _Z13writeArgumentIiJ8TextViewiEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0d03420 _Z13writeArgumentI8LongTextJiiEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0d034e0 _Z13writeArgumentIiJiEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x090bc30 _Z13writeArgumentItJiEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x090aed0 _Z13writeArgumentI9ValueKindJEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x09022a0 _Z13writeArgumentI7RegionsJEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0024540 _Z13writeArgumentR6WritermiPKcm
// family 0x08f27e0 _Z5writeIJ8NameTextmEEvR6WriterPKcmDpRKT_
// family 0x08f2b10 _Z13writeArgumentI8NameTextJmEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0f47c70 _Z5writeIJhEEvR6WriterPKcmDpRKT_
// family 0x0f47f90 _Z13writeArgumentIhJEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0b49640 _Z13writeArgumentIPKcJEEvR6WritermiS1_mRKT_DpRKT0_
// family 0x0e43c90 _Z13writeArgumentIPKcJS1_EEvR6WritermiS1_mRKT_DpRKT0_
// family 0x090c560 _Z13writeArgumentI10LinkedTextJtEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x090bb70 _Z13writeArgumentI10LinkedTextJtiEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0fc7200 _Z5writeIJ8TextView10LinkedTextEEvR6WriterPKcmDpRKT_
// family 0x0fc7530 _Z13writeArgumentI8TextViewJ10LinkedTextEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x0fc75e0 _Z13writeArgumentI10LinkedTextJEEvR6WritermiPKcmRKT_DpRKT0_
// family 0x090af60 _Z10writeValueRNSt3__113basic_ostreamIcNS_11char_traitsIcEEEE9ValueKindRK8TextView
// family 0x0902330 _Z10writeValueRNSt3__113basic_ostreamIcNS_11char_traitsIcEEEE7RegionsRK8TextView
