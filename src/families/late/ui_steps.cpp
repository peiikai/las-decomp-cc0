// build: lto
// Objects that do nothing in a frame but go on with their step machine.
#include "actor/std.h"
#include "ui/Steps.h"
namespace ui {
// ID: only tells the owners apart.
template <int ID, int OFFSET, int N> struct Stepper {
    __attribute__((used)) void update() { mSteps.update(); }
    char _0[OFFSET];
    Steps<Stepper, N> mSteps;
};
template struct Stepper<0xe0b380, 0x10, 4>;
template struct Stepper<0xea0760, 0x80, 5>;
template struct Stepper<0xeb6010, 0xf0, 8>;
template struct Stepper<0xf425e0, 0x90, 6>;
template struct Stepper<0xf438d0, 0x90, 5>;
template struct Stepper<0xf51710, 0x90, 4>;
template struct Stepper<0xf52790, 0x90, 4>;
template struct Stepper<0xf83720, 0xf0, 6>;
template struct Stepper<0xf85240, 0x80, 4>;
template struct Stepper<0xf85d30, 0x80, 6>;
template struct Stepper<0xf87d70, 0x80, 6>;
}
// family 0x0e0b380 _ZN2ui7StepperILi14726016ELi16ELi4EE6updateEv
// family 0x0ea0760 _ZN2ui7StepperILi15337312ELi128ELi5EE6updateEv
// family 0x0eb6010 _ZN2ui7StepperILi15425552ELi240ELi8EE6updateEv
// family 0x0f425e0 _ZN2ui7StepperILi16000480ELi144ELi6EE6updateEv
// family 0x0f438d0 _ZN2ui7StepperILi16005328ELi144ELi5EE6updateEv
// family 0x0f51710 _ZN2ui7StepperILi16062224ELi144ELi4EE6updateEv
// family 0x0f52790 _ZN2ui7StepperILi16066448ELi144ELi4EE6updateEv
// family 0x0f83720 _ZN2ui7StepperILi16267040ELi240ELi6EE6updateEv
// family 0x0f85240 _ZN2ui7StepperILi16273984ELi128ELi4EE6updateEv
// family 0x0f85d30 _ZN2ui7StepperILi16276784ELi128ELi6EE6updateEv
// family 0x0f87d70 _ZN2ui7StepperILi16285040ELi128ELi6EE6updateEv
