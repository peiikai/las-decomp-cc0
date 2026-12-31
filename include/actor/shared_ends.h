#pragma once
// Deleters of shared pointers: empty classes that end an object and give its memory back. Names are guesses.
namespace nn { namespace mem { struct StandardAllocator { void* Allocate(unsigned long size, unsigned long align); void Free(void* p); }; }}
extern nn::mem::StandardAllocator gUiHeap;          // 0x1ccf668
void release(void* p);          // 0x0fee220: gives memory back to the heap that was set up for it

// Ends the object and gives its memory back.
struct Ends { template <class T> void operator()(T* p) const { p->~T(); release(p); } };
struct EndsUi { template <class T> void operator()(T* p) const { p->~T(); gUiHeap.Free(p); } };
