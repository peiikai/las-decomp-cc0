// More forms of an object made on first use, for lifted functions. Single<N> and single() are in the head that tools/lift.py writes, in front of this.
#pragma once

// the same with a plain std::unique_ptr: the old one is destroyed and its memory given back
template<int N> inline void renew(Single<N>*& p, Single<N>* made, void* end) { Single<N>* old = p; p = made; if (old) { ((void (*)(void*))end)(old); ::operator delete(old); } }
template<int N> inline Single<N>* sole(Single<N>*& p, void* make, void* end) { if (!p) renew<N>(p, new Single<N>(make), end); return p; }
// the same at a place of its own: every copy had its own counts in the game, and in 0x2a6960 they were others than at all other places of the object of 6432 bytes
template<int N> inline void renewThere(Single<N>*& p, Single<N>* made, void* end) { Single<N>* old = p; p = made; if (old) { ((void (*)(void*))end)(old); ::operator delete(old); } }
template<int N> inline Single<N>* soleThere(Single<N>*& p, void* make, void* end) { if (!p) renewThere<N>(p, new Single<N>(make), end); return p; }
// the same with a plain pointer
template<int N, int K> inline Single<N>* fresh(Single<N>*& p) { if (!p) { Single<N>* made = (Single<N>*)::operator new(N); __builtin_memset(made, 0, K); p = made; } return p; }          // its constructor only clears K bytes
template<int N> inline Single<N>* lone(Single<N>*& p, void* make) { if (!p) p = new Single<N>(make); return p; }
