// build: lto
// The buffer a vector grows into, for elements of every size used. Only the size of the elements is known.
#include <vector>

namespace per {
template <int Size> struct Element { long _0[Size / 8]; Element(); Element(const Element&); Element(Element&&); };
template <> struct Element<12> { int _0[3]; Element(); Element(const Element&); Element(Element&&); };
template <int Size> __attribute__((used)) void append(std::vector<Element<Size>>& v, Element<Size>& e) {
    v.push_back(e);
    v.push_back(std::move(e));
}
template void append(std::vector<Element<24>>&, Element<24>&);
template void append(std::vector<Element<160>>&, Element<160>&);
template void append(std::vector<Element<12>>&, Element<12>&);
template void append(std::vector<Element<40>>&, Element<40>&);
template void append(std::vector<Element<136>>&, Element<136>&);
}
// family 0x0052420 _ZNSt3__114__split_bufferIN3per7ElementILi24EEERNS_9allocatorIS3_EEEC2EmmS6_
// family 0x00a8fd0 _ZNSt3__114__split_bufferIN3per7ElementILi160EEERNS_9allocatorIS3_EEEC2EmmS6_
// family 0x04dead0 _ZNSt3__114__split_bufferIN3per7ElementILi12EEERNS_9allocatorIS3_EEEC2EmmS6_
// family 0x08f25a0 _ZNSt3__114__split_bufferIN3per7ElementILi40EEERNS_9allocatorIS3_EEEC2EmmS6_
// family 0x102dfd0 _ZNSt3__114__split_bufferIN3per7ElementILi136EEERNS_9allocatorIS3_EEEC2EmmS6_
