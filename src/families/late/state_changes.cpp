// build: lto
#include "actor/StateTable.h"
namespace per {
template <int N> struct Visitor { char _0[8]; }; // states that are functions and rarely leave anything to do
template void TableMachine<Visitor<3>, 3>::change(unsigned char);
template void TableMachine<Visitor<4>, 4>::change(unsigned char);
template void TableMachine<Visitor<39>, 39>::change(unsigned char);
template void TableMachine<Visitor<17>, 17>::change(unsigned char);
template void TableMachine<Visitor<5>, 5>::change(unsigned char);
template void TableMachine<Visitor<8>, 8>::change(unsigned char);
template void TableMachine<Visitor<6>, 6>::change(unsigned char);
template void TableMachine<Visitor<15>, 15>::change(unsigned char);
}
// family 0xdb9ff0 _ZN3per12TableMachineINS_7VisitorILi3EEELi3EE6changeEh
// family 0xe099b0 _ZN3per12TableMachineINS_7VisitorILi4EEELi4EE6changeEh
// family 0xe60c60 _ZN3per12TableMachineINS_7VisitorILi39EEELi39EE6changeEh
// family 0xe942a0 _ZN3per12TableMachineINS_7VisitorILi17EEELi17EE6changeEh
// family 0xea0820 _ZN3per12TableMachineINS_7VisitorILi5EEELi5EE6changeEh
// family 0xeb6180 _ZN3per12TableMachineINS_7VisitorILi8EEELi8EE6changeEh
// family 0xee1bd0 _ZN3per12TableMachineINS_7VisitorILi6EEELi6EE6changeEh
// family 0xef1010 _ZN3per12TableMachineINS_7VisitorILi15EEELi15EE6changeEh
