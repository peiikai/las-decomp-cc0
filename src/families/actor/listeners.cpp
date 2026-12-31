// build: lto
// How a list of functions grows when that does happen in the game (elsewhere it never did).
#include <functional>
#include <vector>
#define KEEP __attribute__((used))

namespace per {
struct Heard { int id; };                        // everything in one function
struct Said { int id; };                         // the parts are functions of their own (0xd3550)
struct Noted { int id; }; struct Minded { int id; }; struct Heeded { int id; };       // the same, with other counts (0x12a770, 0x832120, 0xd28f40)
KEEP void append(std::vector<std::function<void(Heard&)>>& v, const std::function<void(Heard&)>& f) { v.push_back(f); }
KEEP void appendTwo(std::vector<std::function<void(Heard&)>>& v, const std::function<void(Heard&)>* f) { v.push_back(f[0]); v.push_back(f[1]); }
KEEP void append(std::vector<std::function<void(Said&)>>& v, const std::function<void(Said&)>& f) { v.push_back(f); }
KEEP void append(std::vector<std::function<void(Noted&)>>& v, const std::function<void(Noted&)>& f) { v.push_back(f); }
KEEP void append(std::vector<std::function<void(Minded&)>>& v, const std::function<void(Minded&)>& f) { v.push_back(f); }
KEEP void append(std::vector<std::function<void(Heeded&)>>& v, const std::function<void(Heeded&)>& f) { v.push_back(f); }
}
// family 0x0833f00 _ZNSt3__16vectorINS_8functionIFvRN3per5HeardEEEENS_9allocatorIS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
// family 0x00d3550 _ZNSt3__16vectorINS_8functionIFvRN3per4SaidEEEENS_9allocatorIS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
// family 0x00d3700 _ZNSt3__114__split_bufferINS_8functionIFvRN3per4SaidEEEERNS_9allocatorIS6_EEEC2EmmS9_
// family 0x00d37d0 _ZNSt3__16vectorINS_8functionIFvRN3per4SaidEEEENS_9allocatorIS6_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS6_RS8_EE
// family 0x00d3870 _ZNSt3__114__split_bufferINS_8functionIFvRN3per4SaidEEEERNS_9allocatorIS6_EEED2Ev
// family 0x08340e0 _ZNSt3__18functionIFvRN3per5HeardEEEC2EOS5_
// family 0x012a770 _ZNSt3__16vectorINS_8functionIFvRN3per5NotedEEEENS_9allocatorIS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
// family 0x012a920 _ZNSt3__114__split_bufferINS_8functionIFvRN3per5NotedEEEERNS_9allocatorIS6_EEEC2EmmS9_
// family 0x012a9f0 _ZNSt3__16vectorINS_8functionIFvRN3per5NotedEEEENS_9allocatorIS6_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS6_RS8_EE
// family 0x0832120 _ZNSt3__16vectorINS_8functionIFvRN3per6MindedEEEENS_9allocatorIS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
// family 0x08322d0 _ZNSt3__114__split_bufferINS_8functionIFvRN3per6MindedEEEERNS_9allocatorIS6_EEEC2EmmS9_
// family 0x0d28f40 _ZNSt3__16vectorINS_8functionIFvRN3per6HeededEEEENS_9allocatorIS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
// family 0x0d290f0 _ZNSt3__114__split_bufferINS_8functionIFvRN3per6HeededEEEERNS_9allocatorIS6_EEEC2EmmS9_
// family 0x0d291c0 _ZNSt3__16vectorINS_8functionIFvRN3per6HeededEEEENS_9allocatorIS6_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS6_RS8_EE
// family 0x0d29260 _ZNSt3__114__split_bufferINS_8functionIFvRN3per6HeededEEEERNS_9allocatorIS6_EEED2Ev
// family 0x0832460 _ZNSt3__114__split_bufferINS_8functionIFvRN3per6MindedEEEERNS_9allocatorIS6_EEED2Ev
// family 0x08323a0 _ZNSt3__16vectorINS_8functionIFvRN3per6MindedEEEENS_9allocatorIS6_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS6_RS8_EE
// family 0x012aa90 _ZNSt3__114__split_bufferINS_8functionIFvRN3per5NotedEEEERNS_9allocatorIS6_EEED2Ev
